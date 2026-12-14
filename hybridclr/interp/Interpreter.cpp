// Copyright 2026 Code Philosophy
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

// LL IR interpreter. Opcode bodies live in generated OpcodeHandle.inc (gen_ll_interpreter.py).

#include "Interpreter.h"

#include <cmath>
#include <memory>
#include <new>
#include <algorithm>

#include "hybridclr/interp/Engine.h"
#include "il2cpp-api-types.h"
#include "il2cpp-config.h"
#include "vm/Object.h"
#include "vm/Class.h"
#include "vm/ClassInlines.h"
#include "vm/Array.h"
#include "vm/String.h"
#include "vm/Image.h"
#include "vm/Exception.h"
#include "vm/Thread.h"
#include "vm/Runtime.h"
#include "vm/Reflection.h"
#include "vm/MetadataLock.h"
#include "metadata/GenericMetadata.h"
#include "gc/WriteBarrier.h"
#include "vm-utils/icalls/mscorlib/System.Threading/Interlocked.h"

#include "IROpcodeDefs.h"
#include "MethodBridge.h"
#include "IntrinsicDefs.h"
#include "InterpreterUtil.h"
#include "transform/IRTransformer.h"
#include "../profiler/Profiler.h"
#include "InterpMethodInfoPublish.h"

#include "os/Atomic.h"

#include "../RuntimeConfig.h"
#include "../utils/MemoryUtil.h"
#include "../utils/ExceptionUtil.h"
#include "../interop/Il2CppApi.h"
#include "../interop/HybridClrApi.h"
#include "InterpreterHelperInternal.h"

using namespace hybridclr::metadata;

namespace hybridclr
{
namespace interp
{

namespace
{
// A new exception may be handled inside the filter before reaching this boundary.
ExceptionFlowInfo* FindActiveFilterFlow(InterpFrame* frame)
{
    InterpFrameExtra* extra = frame->extra;
    for (int32_t i = extra->exFlowCount - 2; i >= 0; --i)
    {
        ExceptionFlowInfo* flow = extra->exFlowBase + i;
        if (flow->exFlowType == ExceptionFlowType::Filter)
            return flow;
    }
    return nullptr;
}

} // namespace

InterpMethodInfo* Interpreter::EnsureInterpMethodInfo(const MethodInfo* methodInfo)
{
    InterpMethodInfo* imi = InterpMethodInfoPublish::Load(methodInfo);
    if (imi)
        return imi;
    il2cpp::os::FastAutoLock lock(&il2cpp::vm::g_MetadataLock);
    imi = InterpMethodInfoPublish::Load(methodInfo);
    if (imi)
        return imi;

    IL2CPP_ASSERT(MethodBridge::HasInterpreterILBody(methodInfo));

    il2cpp::vm::Class::Init(methodInfo->klass);
    imi = IRTransformer::Transform(methodInfo);
    InterpMethodInfoPublish::Publish(methodInfo, imi);
    profiler::Profiler::NoteImiPublished();
    return imi;
}

#define LOCAL_ALLOC(size) interpFrameGroup.AllocLoc(size, imi->GetInitLocals())
#define GET_OBJECT_INTERFACE_METHOD(obj, intfKlass, slot) (MethodInfo*)nullptr
#define MEMORY_BARRIER() InterpreterHelperInternal::FullMemoryBarrier()
#define SAVE_CUR_FRAME(nextIp) \
    {                          \
        frame->ip = nextIp;    \
    }
#define LOAD_PREV_FRAME()                      \
    {                                          \
        imi = frame->imi;                      \
        IL2CPP_ASSERT(imi);                    \
        ip = frame->ip;                        \
        ipBase = imi->GetCodes(); \
        localVarBase = frame->stackBasePtr;    \
    }
#define PREPARE_NEW_FRAME_FROM_NATIVE(newMethodInfo, argBasePtr, retPtr)                \
    {                                                                                   \
        InterpreterHelperInternal::InitClassCCtorWithoutUpdateIp(newMethodInfo->klass); \
        frame = interpFrameGroup.EnterFrameFromNative(newMethodInfo, argBasePtr);       \
        frame->ret = retPtr;                                                            \
        imi = frame->imi;                                                               \
        ip = ipBase = imi->GetCodes();                                                  \
        frame->ip = ip;                                                                 \
        localVarBase = frame->stackBasePtr;                                             \
    }
#define PREPARE_NEW_FRAME_FROM_INTERPRETER(newMethodInfo, argBasePtr, retPtr)           \
    {                                                                                   \
        InterpreterHelperInternal::InitClassCCtorWithoutUpdateIp(newMethodInfo->klass); \
        frame = interpFrameGroup.EnterFrameFromInterpreter(newMethodInfo, argBasePtr);  \
        frame->ret = retPtr;                                                            \
        imi = frame->imi;                                                               \
        ip = ipBase = imi->GetCodeStart();                                              \
        frame->ip = ip;                                                                 \
        localVarBase = frame->stackBasePtr;                                             \
    }
#define LEAVE_FRAME()                          \
    {                                          \
        frame = interpFrameGroup.LeaveFrame(); \
        if (frame)                             \
        {                                      \
            LOAD_PREV_FRAME();                 \
        }                                      \
        else                                   \
        {                                      \
            goto ExitEvalLoop;                 \
        }                                      \
    }
#define SET_RET_AND_LEAVE_FRAME(nativeSize, interpSize)                                          \
    {                                                                                            \
        void* _curRet = frame->ret;                                                              \
        frame = interpFrameGroup.LeaveFrame();                                                   \
        if (frame)                                                                               \
        {                                                                                        \
            InterpreterHelperInternal::Copy##interpSize(_curRet, (void*)(localVarBase + __ret)); \
            LOAD_PREV_FRAME();                                                                   \
        }                                                                                        \
        else                                                                                     \
        {                                                                                        \
            InterpreterHelperInternal::Copy##nativeSize(_curRet, (void*)(localVarBase + __ret)); \
            goto ExitEvalLoop;                                                                   \
        }                                                                                        \
    }
#define CALL_INTERP_VOID(nextIp, methodInfo, argBasePtr)                     \
    {                                                                        \
        SAVE_CUR_FRAME(nextIp)                                               \
        PREPARE_NEW_FRAME_FROM_INTERPRETER(methodInfo, argBasePtr, nullptr); \
    }
#define CALL_INTERP_RET(nextIp, methodInfo, argBasePtr, retPtr)             \
    {                                                                       \
        SAVE_CUR_FRAME(nextIp)                                              \
        PREPARE_NEW_FRAME_FROM_INTERPRETER(methodInfo, argBasePtr, retPtr); \
    }
#define PREPARE_EXCEPTION(_ex_, _firstHanlderIndex_) \
    InterpreterHelperInternal::PushExceptionFlowInfo(frame, machine, {ExceptionFlowType::Exception, (int32_t)(ip - ipBase), _ex_, _firstHanlderIndex_, 0});
#define PREPARE_EXCEPTION_AT(_ex_, _firstHanlderIndex_, ipOffset) \
    InterpreterHelperInternal::PushExceptionFlowInfo(frame, machine, {ExceptionFlowType::Exception, (int32_t)(ipOffset), _ex_, _firstHanlderIndex_, 0});
#define FIND_NEXT_EX_HANDLER_OR_UNWIND()                                                                                                            \
    while (true)                                                                                                                                    \
    {                                                                                                                                               \
        ExceptionFlowInfo* efi = frame->GetCurExFlow();                                                                                             \
        IL2CPP_ASSERT(efi && (efi->exFlowType == ExceptionFlowType::Exception || efi->exFlowType == ExceptionFlowType::Unwind));                    \
        IL2CPP_ASSERT(efi->ex);                                                                                                                     \
        ExceptionFlowInfo* filterFlow = FindActiveFilterFlow(frame);                                                                               \
        const InterpExceptionClause* filterClause = filterFlow ? &imi->GetExClauses()[filterFlow->nextExClauseIndex - 1] : nullptr;                 \
        const bool unwinding = efi->exFlowType == ExceptionFlowType::Unwind;                                                                        \
        uint32_t exClauseNum = imi->GetExClauseCount();                                                                                                  \
        for (; efi->nextExClauseIndex < exClauseNum;)                                                                                               \
        {                                                                                                                                           \
            for (ExceptionFlowInfo * prevExFlow; (prevExFlow = frame->GetPrevExFlow()) && efi->nextExClauseIndex >= prevExFlow->nextExClauseIndex;) \
            {                                                                                                                                       \
                const InterpExceptionClause* prevIec = &imi->GetExClauses()[prevExFlow->nextExClauseIndex - 1];                                          \
                if (prevExFlow->exFlowType == ExceptionFlowType::Filter)                                                                            \
                    break;                                                                                                                         \
                if (!(prevIec->handlerBeginOffset <= efi->throwOffset && efi->throwOffset < prevIec->handlerEndOffset))                             \
                {                                                                                                                                   \
                    InterpreterHelperInternal::PopPrevExceptionFlowInfo(frame, &efi);                                                               \
                }                                                                                                                                   \
                else                                                                                                                                \
                {                                                                                                                                   \
                    break;                                                                                                                          \
                }                                                                                                                                   \
            }                                                                                                                                       \
            const InterpExceptionClause* iec = &imi->GetExClauses()[efi->nextExClauseIndex++];                                                           \
            if (unwinding && efi->nextExClauseIndex - 1 == efi->handlerIndex)                                                                       \
            {                                                                                                                                       \
                ip = ipBase + iec->handlerBeginOffset;                                                                                              \
                localVarBase[imi->GetEvalStackBaseOffset()].obj = efi->ex;                                                                          \
                efi->exFlowType = ExceptionFlowType::Catch;                                                                                         \
                goto LoopStart;                                                                                                                     \
            }                                                                                                                                       \
            /* Do not let an exception escape the active filter into an enclosing handler. */                                                      \
            if (filterClause && !(filterClause->filterBeginOffset <= iec->tryBeginOffset                                                            \
                && iec->tryEndOffset <= filterClause->handlerBeginOffset))                                                                         \
                continue;                                                                                                                          \
            if (iec->tryBeginOffset <= efi->throwOffset && efi->throwOffset < iec->tryEndOffset)                                                    \
            {                                                                                                                                       \
                switch (iec->flags)                                                                                                                 \
                {                                                                                                                                   \
                case CorILExceptionClauseType::Exception:                                                                                           \
                {                                                                                                                                   \
                    if (!unwinding && InterpreterHelperInternal::IsAssignableFrom(iec->exKlass, efi->ex->klass))                                    \
                    {                                                                                                                               \
                        efi->handlerIndex = efi->nextExClauseIndex - 1;                                                                             \
                        efi->nextExClauseIndex = 0;                                                                                                 \
                        efi->exFlowType = ExceptionFlowType::Unwind;                                                                                \
                    }                                                                                                                               \
                    break;                                                                                                                          \
                }                                                                                                                                   \
                case CorILExceptionClauseType::Filter:                                                                                              \
                {                                                                                                                                   \
                    if (unwinding)                                                                                                                  \
                        break;                                                                                                                      \
                    efi->exFlowType = ExceptionFlowType::Filter;                                                                                     \
                    ip = ipBase + iec->filterBeginOffset;                                                                                           \
                    StackObject* exObj = localVarBase + imi->GetEvalStackBaseOffset();                                                                   \
                    exObj->obj = efi->ex;                                                                                                           \
                    goto LoopStart;                                                                                                                 \
                }                                                                                                                                   \
                case CorILExceptionClauseType::Finally:                                                                                             \
                {                                                                                                                                   \
                    if (!unwinding)                                                                                                                 \
                        break;                                                                                                                      \
                    ip = ipBase + iec->handlerBeginOffset;                                                                                          \
                    goto LoopStart;                                                                                                                 \
                }                                                                                                                                   \
                case CorILExceptionClauseType::Fault:                                                                                               \
                {                                                                                                                                   \
                    if (!unwinding)                                                                                                                 \
                        break;                                                                                                                      \
                    ip = ipBase + iec->handlerBeginOffset;                                                                                          \
                    goto LoopStart;                                                                                                                 \
                }                                                                                                                                   \
                default:                                                                                                                            \
                {                                                                                                                                   \
                    InterpreterHelperInternal::RaiseExecutionEngineException(frame, ip, "");                                                        \
                }                                                                                                                                   \
                }                                                                                                                                   \
            }                                                                                                                                       \
            if (!unwinding && efi->exFlowType == ExceptionFlowType::Unwind)                                                                         \
                break;                                                                                                                              \
        }                                                                                                                                           \
        if (!unwinding)                                                                                                                             \
        {                                                                                                                                           \
            /* Search this frame before running its finally/fault handlers. */                                                                      \
            if (efi->exFlowType == ExceptionFlowType::Exception)                                                                                    \
            {                                                                                                                                       \
                efi->handlerIndex = UINT32_MAX;                                                                                                     \
                efi->nextExClauseIndex = 0;                                                                                                         \
                efi->exFlowType = ExceptionFlowType::Unwind;                                                                                        \
            }                                                                                                                                       \
            continue;                                                                                                                               \
        }                                                                                                                                           \
        if (filterFlow)                                                                                                                             \
        {                                                                                                                                           \
            /* An unhandled filter exception is equivalent to endfilter(false). */                                                                  \
            while (frame->GetCurExFlow() != filterFlow)                                                                                              \
                InterpreterHelperInternal::PopCurExceptionFlowInfo(frame);                                                                          \
            filterFlow->exFlowType = ExceptionFlowType::Exception;                                                                                   \
            continue;                                                                                                                               \
        }                                                                                                                                           \
        Il2CppException* pendingException = efi->ex;                                                                                                \
        frame = interpFrameGroup.LeaveFrame();                                                                                                      \
        if (frame)                                                                                                                                  \
        {                                                                                                                                           \
            LOAD_PREV_FRAME();                                                                                                                      \
            PREPARE_EXCEPTION_AT(pendingException, 0, (int32_t)(ip - ipBase - 1 /* ip have move to next instruction when callinterp */));           \
        }                                                                                                                                           \
        else                                                                                                                                        \
        {                                                                                                                                           \
            lastUnwindException = pendingException;                                                                                                 \
            goto UnWindFail;                                                                                                                        \
        }                                                                                                                                           \
    }
#define THROW_EX(_ex_, _firstHandlerIndex_)                                                              \
    {                                                                                                    \
        Il2CppException* ex = _ex_;                                                                      \
        InterpreterHelperInternal::PrepareExceptionForThrow(ex, const_cast<MethodInfo*>(frame->method)); \
        InterpreterHelperInternal::CHECK_NOT_NULL_THROW(frame, ip, ex);                                  \
        PREPARE_EXCEPTION(ex, _firstHandlerIndex_);                                                      \
        FIND_NEXT_EX_HANDLER_OR_UNWIND();                                                                \
    }
#define RETHROW_EX()                                                                                      \
    {                                                                                                     \
        ExceptionFlowInfo* curExFlow = frame->GetCurExFlow();                                             \
        IL2CPP_ASSERT(curExFlow->exFlowType == ExceptionFlowType::Catch);                                 \
        InterpreterHelperInternal::RaiseException(curExFlow->ex, const_cast<MethodInfo*>(frame->method)); \
    }
#define CONTINUE_NEXT_FINALLY()                                                                      \
    {                                                                                                \
        ExceptionFlowInfo* efi = frame->GetCurExFlow();                                              \
        IL2CPP_ASSERT(efi && efi->exFlowType == ExceptionFlowType::Leave);                           \
        uint32_t exClauseNum = imi->GetExClauseCount();                                                   \
        for (; efi->nextExClauseIndex < exClauseNum;)                                                \
        {                                                                                            \
            const InterpExceptionClause* iec = &imi->GetExClauses()[efi->nextExClauseIndex++];            \
            if (iec->tryBeginOffset <= efi->throwOffset && efi->throwOffset < iec->tryEndOffset)     \
            {                                                                                        \
                if (iec->tryBeginOffset <= efi->leaveTarget && efi->leaveTarget < iec->tryEndOffset) \
                {                                                                                    \
                    break;                                                                           \
                }                                                                                    \
                switch (iec->flags)                                                                  \
                {                                                                                    \
                case CorILExceptionClauseType::Finally:                                              \
                {                                                                                    \
                    ip = ipBase + iec->handlerBeginOffset;                                           \
                    goto LoopStart;                                                                  \
                }                                                                                    \
                case CorILExceptionClauseType::Exception:                                            \
                case CorILExceptionClauseType::Filter:                                               \
                case CorILExceptionClauseType::Fault:                                                \
                {                                                                                    \
                    break;                                                                           \
                }                                                                                    \
                default:                                                                             \
                {                                                                                    \
                    InterpreterHelperInternal::RaiseExecutionEngineException(frame, ip, "");         \
                }                                                                                    \
                }                                                                                    \
            }                                                                                        \
        }                                                                                            \
        ip = ipBase + efi->leaveTarget;                                                              \
        InterpreterHelperInternal::PopCurExceptionFlowInfo(frame);                                   \
    }
#define POP_PREV_CATCH_HANDLERS(leaveTarget)                                                                                               \
    {                                                                                                                                      \
        for (ExceptionFlowInfo * prevExFlow; (prevExFlow = frame->GetPrevExFlow()) && prevExFlow->exFlowType == ExceptionFlowType::Catch;) \
        {                                                                                                                                  \
            const InterpExceptionClause* prevIec = &imi->GetExClauses()[prevExFlow->nextExClauseIndex - 1];                                     \
            if (!(prevIec->handlerBeginOffset <= leaveTarget && leaveTarget < prevIec->handlerEndOffset))                                  \
            {                                                                                                                              \
                InterpreterHelperInternal::PopPrevExceptionFlowInfo(frame, nullptr);                                                       \
            }                                                                                                                              \
            else                                                                                                                           \
            {                                                                                                                              \
                break;                                                                                                                     \
            }                                                                                                                              \
        }                                                                                                                                  \
    }
#define LEAVE_EX(target, firstHandlerIndex)                                                                                        \
    {                                                                                                                              \
        InterpreterHelperInternal::PushExceptionFlowInfo(                                                                          \
            frame, machine, {ExceptionFlowType::Leave, (int32_t)(ip - ipBase), nullptr, (uint32_t)firstHandlerIndex + 1, target}); \
        const InterpExceptionClause* iec = &imi->GetExClauses()[firstHandlerIndex];                                                     \
        POP_PREV_CATCH_HANDLERS(target);                                                                                           \
        ip = ipBase + iec->handlerBeginOffset;                                                                                     \
    }
#define POP_CUR_CATCH_HANDLERS(leaveTarget)                                                                                               \
    {                                                                                                                                     \
        for (ExceptionFlowInfo * prevExFlow; (prevExFlow = frame->GetCurExFlow()) && prevExFlow->exFlowType == ExceptionFlowType::Catch;) \
        {                                                                                                                                 \
            const InterpExceptionClause* prevIec = &imi->GetExClauses()[prevExFlow->nextExClauseIndex - 1];                                    \
            if (!(prevIec->handlerBeginOffset <= leaveTarget && leaveTarget < prevIec->handlerEndOffset))                                 \
            {                                                                                                                             \
                InterpreterHelperInternal::PopCurExceptionFlowInfo(frame);                                                                \
            }                                                                                                                             \
            else                                                                                                                          \
            {                                                                                                                             \
                break;                                                                                                                    \
            }                                                                                                                             \
        }                                                                                                                                 \
    }
#define LEAVE_EX_DIRECTLY(target)       \
    {                                   \
        POP_CUR_CATCH_HANDLERS(target); \
        ip = ipBase + target;           \
    }
#define ENDFILTER_EX(value)                                                   \
    {                                                                         \
        ExceptionFlowInfo* curExFlow = frame->GetCurExFlow();                 \
        IL2CPP_ASSERT(curExFlow->exFlowType == ExceptionFlowType::Filter); \
        if (!(value))                                                         \
        {                                                                     \
            curExFlow->exFlowType = ExceptionFlowType::Exception;             \
            FIND_NEXT_EX_HANDLER_OR_UNWIND();                                 \
        }                                                                     \
        else                                                                  \
        {                                                                     \
            curExFlow->handlerIndex = curExFlow->nextExClauseIndex - 1;     \
            curExFlow->nextExClauseIndex = 0;                               \
            curExFlow->exFlowType = ExceptionFlowType::Unwind;              \
            FIND_NEXT_EX_HANDLER_OR_UNWIND();                               \
        }                                                                     \
    }
#define ENDFINALLY_EX()                                            \
    {                                                              \
        ExceptionFlowInfo* curExFlow = frame->GetCurExFlow();      \
        if (curExFlow->exFlowType == ExceptionFlowType::Unwind)   \
        {                                                          \
            FIND_NEXT_EX_HANDLER_OR_UNWIND();                      \
        }                                                          \
        else                                                       \
        {                                                          \
            CONTINUE_NEXT_FINALLY();                               \
        }                                                          \
    }

// Each standard instruction starts with a 16-bit opcode.
#define DECODE_OPCODE() ReadInstructionOpcode(ip)

void Interpreter::Execute(const MethodInfo* methodInfo, StackObject* args, void* ret)
{
    MachineState& machine = MachineState::GetCurrentThreadMachineState();
    InterpFrameGroup interpFrameGroup(machine);

    const InterpMethodInfo* imi;
    InterpFrame* frame;
    StackObject* localVarBase;
    InstructionWord* ipBase;
    InstructionWord* ip;

    Il2CppException* lastUnwindException;
    StackObject* tempRet = nullptr;

    PREPARE_NEW_FRAME_FROM_NATIVE(methodInfo, args, ret);

LoopStart:
    try
    {
        for (;;)
        {
            switch (static_cast<ir::OpcodeEnum>(DECODE_OPCODE()))
            {
#include "OpcodeHandle.inc"
            default:
                InterpreterHelperInternal::RaiseExecutionEngineException(frame, ip, "unknown LL opcode");
                break;
            }
        }
    ExitEvalLoop:;
    }
    catch (Il2CppExceptionWrapper ex)
    {
        PREPARE_EXCEPTION(ex.ex, 0);
        FIND_NEXT_EX_HANDLER_OR_UNWIND();
    }
    return;
UnWindFail:
    IL2CPP_ASSERT(lastUnwindException);
    IL2CPP_ASSERT(interpFrameGroup.GetFrameCount() == 0);
    il2cpp::vm::Exception::Raise(lastUnwindException);
}

} // namespace interp
} // namespace hybridclr
