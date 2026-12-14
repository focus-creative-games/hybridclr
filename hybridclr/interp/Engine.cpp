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

#include "Engine.h"

#include "codegen/il2cpp-codegen.h"

#include "Interpreter.h"
#include "InterpreterUtil.h"
#include "InterpMethodInfoPublish.h"
#include "../utils/MemoryUtil.h"
#include "../metadata/InterpreterImage.h"
#include "hybridclr/interp/MethodBridge.h"
#include "../profiler/Profiler.h"
#include "il2cpp-config.h"

#include "Baselib.h"
#include "Cpp/ReentrantLock.h"
#include "os/Mutex.h"

#include <vector>

namespace hybridclr
{
namespace interp
{

il2cpp::os::ThreadLocalValue MachineState::s_machineState;

MachineState::MachineState()
{
    _stackTopIdx = 0;
    _frameTopIdx = 0;
    _exceptionFlowTopIdx = 0;
    _frameExtraTopIdx = 0;
    _locallocChunk = nullptr;
}

MachineState::~MachineState()
{
    if (_stack.base)
    {
        il2cpp::gc::GarbageCollector::UnregisterDynamicRoot(this);
        _stack.Release();
    }
    _frames.Release();
    if (_exceptionFlows.base)
        il2cpp::gc::GarbageCollector::UnregisterDynamicRoot(&_exceptionFlows);
    _exceptionFlows.Release();
    _frameExtras.Release();
    ReleaseLocallocArena();
}

#if HYBRIDCLR_ENABLE_STRACKTRACE

#define PUSH_STACK_FRAME(method, rawIp)                        \
    do                                                         \
    {                                                          \
        Il2CppStackFrameInfo stackFrameInfo = {method, rawIp}; \
        il2cpp::vm::StackTrace::PushFrame(stackFrameInfo);     \
    } while (0)

#define POP_STACK_FRAME()                   \
    do                                      \
    {                                       \
        il2cpp::vm::StackTrace::PopFrame(); \
    } while (0)

#else
#define PUSH_STACK_FRAME(method, rawIp)
#define POP_STACK_FRAME()
#endif

void FixedStackBuffer::Init(size_t elementSize, int32_t count)
{
    IL2CPP_ASSERT(base == nullptr);
    if (static_cast<size_t>(count) > SIZE_MAX / elementSize)
        utils::ExceptionUtil::RaiseStackOverflowException("FixedStackBuffer::Init");

    const size_t bytes = static_cast<size_t>(count) * elementSize;
    base = HYBRIDCLR_MALLOC_ZERO(bytes);
    if (!base)
        utils::ExceptionUtil::RaiseStackOverflowException("FixedStackBuffer::Init");

    size = count;
    allocatedBytes = bytes;
    HYBRIDCLR_INTERNAL_PROFILER_RECORD_ALLOC(profiler::MemoryTag::MachineState, static_cast<int64_t>(bytes));
    HYBRIDCLR_INTERNAL_PROFILER_ADD_GAUGE(profiler::CounterId::MachineStateCount, 1);
}

void FixedStackBuffer::Release()
{
    if (!base)
        return;

    HYBRIDCLR_FREE(base);
    HYBRIDCLR_INTERNAL_PROFILER_RECORD_FREE(profiler::MemoryTag::MachineState, static_cast<int64_t>(allocatedBytes));
    HYBRIDCLR_INTERNAL_PROFILER_ADD_GAUGE(profiler::CounterId::MachineStateCount, -1);
    base = nullptr;
    size = 0;
    allocatedBytes = 0;
}

static constexpr size_t kLocallocMinChunkSize = 8 * 1024;

static uint8_t* LocallocChunkData(LocallocChunk* chunk)
{
    return (uint8_t*)(chunk + 1);
}

void MachineState::InitEvalStack()
{
    _stack.Init(sizeof(StackObject), (int32_t)RuntimeConfig::GetObjectStackInitialSize());
    _stackTopIdx = 0;
    il2cpp::gc::GarbageCollector::RegisterDynamicRoot(this, GetGCRootData);
}

void MachineState::InitFrames()
{
    _frames.Init(sizeof(InterpFrame), (int32_t)RuntimeConfig::GetFrameStackInitialSize());
    _frameTopIdx = 0;
}

void MachineState::InitExceptionFlows()
{
    _exceptionFlows.Init(sizeof(ExceptionFlowInfo), (int32_t)RuntimeConfig::GetExceptionFlowInitialSize());
    _exceptionFlowTopIdx = 0;
    il2cpp::gc::GarbageCollector::RegisterDynamicRoot(&_exceptionFlows, GetExceptionFlowGCRootData);
}

void MachineState::InitFrameExtras()
{
    // At most one extra per live frame that needs EH/localloc; reuse frame-stack sizing.
    _frameExtras.Init(sizeof(InterpFrameExtra), (int32_t)RuntimeConfig::GetFrameStackInitialSize());
    _frameExtraTopIdx = 0;
}

void* MachineState::AllocLocalloc(size_t size)
{
    IL2CPP_ASSERT(size % 8 == 0);
    IL2CPP_ASSERT(size > 0);

    IL2CPP_ASSERT(!_locallocChunk || _locallocChunk->used <= _locallocChunk->capacity);
    if (!_locallocChunk || size > _locallocChunk->capacity - _locallocChunk->used)
    {
        size_t capacity = (std::max)(size, kLocallocMinChunkSize);
        if (capacity > SIZE_MAX - sizeof(LocallocChunk))
        {
            utils::ExceptionUtil::RaiseStackOverflowException("AllocLocalloc: chunk size overflow");
        }
        const size_t chunkBytes = sizeof(LocallocChunk) + capacity;
        LocallocChunk* chunk = (LocallocChunk*)HYBRIDCLR_MALLOC(chunkBytes);
        if (!chunk)
        {
            utils::ExceptionUtil::RaiseStackOverflowException("AllocLocalloc");
        }
        HYBRIDCLR_INTERNAL_PROFILER_RECORD_ALLOC(profiler::MemoryTag::Localloc, (int64_t)chunkBytes);
        chunk->prev = _locallocChunk;
        chunk->capacity = capacity;
        chunk->used = 0;
        _locallocChunk = chunk;
    }

    void* data = LocallocChunkData(_locallocChunk) + _locallocChunk->used;
    _locallocChunk->used += size;
    return data;
}

void MachineState::SetLocallocMark(LocallocFrameMark mark)
{
    LocallocChunk* target = (LocallocChunk*)mark.chunk;
    while (_locallocChunk && _locallocChunk != target)
    {
        LocallocChunk* prev = _locallocChunk->prev;
        HYBRIDCLR_INTERNAL_PROFILER_RECORD_FREE(profiler::MemoryTag::Localloc,
                                               (int64_t)(sizeof(LocallocChunk) + _locallocChunk->capacity));
        HYBRIDCLR_FREE(_locallocChunk);
        _locallocChunk = prev;
    }
    IL2CPP_ASSERT(_locallocChunk == target);
    if (_locallocChunk)
    {
        IL2CPP_ASSERT(mark.usedInChunk <= _locallocChunk->capacity);
        _locallocChunk->used = mark.usedInChunk;
    }
    else
    {
        IL2CPP_ASSERT(mark.usedInChunk == 0);
    }
}

void MachineState::ReleaseLocallocArena()
{
    LocallocFrameMark emptyMark = {};
    SetLocallocMark(emptyMark);
}

InterpFrame* InterpFrameGroup::EnterFrameFromInterpreter(const MethodInfo* method, StackObject* argBase)
{
#if HYBRIDCLR_ENABLE_PROFILER
    il2cpp_codegen_profiler_method_enter(method);
#endif
    InterpMethodInfo* imi = FAST_REQUIRE_INTERP_METHOD_INFO(method);
    IL2CPP_ASSERT(imi->GetCodeLength() != 0);
    int32_t oldStackTop = _machineState.GetStackTop();
    StackObject* stackBasePtr;
    InterpFrame* newFrame = _machineState.PushFrame(imi->GetLocalStackObjectSize(), stackBasePtr);
    newFrame->method = method;
    newFrame->imi = imi;
    newFrame->stackBasePtr = argBase;
    newFrame->oldStackTop = oldStackTop;
    newFrame->ret = nullptr;
    newFrame->ip = nullptr;
    newFrame->extra = nullptr;
    PUSH_STACK_FRAME(method, (uintptr_t)newFrame);
    return newFrame;
}

InterpFrame* InterpFrameGroup::EnterFrameFromNative(const MethodInfo* method, StackObject* argBase)
{
#if HYBRIDCLR_ENABLE_PROFILER
    il2cpp_codegen_profiler_method_enter(method);
#endif
    InterpMethodInfo* imi = FAST_REQUIRE_INTERP_METHOD_INFO(method);
    int32_t oldStackTop = _machineState.GetStackTop();
    StackObject* stackBasePtr;
    InterpFrame* newFrame = _machineState.PushFrame(imi->GetMaxStackSize(), stackBasePtr);
    newFrame->method = method;
    newFrame->imi = imi;
    newFrame->stackBasePtr = stackBasePtr;
    newFrame->oldStackTop = oldStackTop;
    newFrame->ret = nullptr;
    newFrame->ip = nullptr;
    newFrame->extra = nullptr;

    // if not prepare arg stack. copy from args
    if (imi->GetArgCount() > 0)
    {
        IL2CPP_ASSERT(imi->GetArgCount() == metadata::MetadataUtil::GetActualArgumentNum(method));
        InterpreterUtil::CopyStackObject(stackBasePtr, argBase, imi->GetArgStackObjectSize());
    }
    PUSH_STACK_FRAME(method, (uintptr_t)newFrame);
    return newFrame;
}

InterpFrame* InterpFrameGroup::LeaveFrame()
{
    IL2CPP_ASSERT(_machineState.GetFrameTopIdx() > _frameBaseIdx);
    POP_STACK_FRAME();
    InterpFrame* frame = _machineState.GetTopFrameUnchecked();

#if HYBRIDCLR_ENABLE_PROFILER
    il2cpp_codegen_profiler_method_exit(frame->method);
#endif

    frame->imi = nullptr;

    InterpFrameExtra* extra = frame->extra;
    // Rare: exception flow and/or localloc were used in this frame.
    if (HYBRIDCLR_UNLIKELY(extra != nullptr))
    {
        if (extra->exFlowBase != nullptr)
        {
            _machineState.SetExceptionFlowTop(extra->exFlowBase);
        }
        if (extra->locallocSaved)
        {
            _machineState.SetLocallocMark(extra->oldLocallocMark);
        }
        _machineState.RewindFrameExtra(extra);
    }

    _machineState.PopFrame();
    _machineState.SetStackTop(frame->oldStackTop);
    if (_machineState.GetFrameTopIdx() > _frameBaseIdx)
    {
        IL2CPP_ASSERT(_machineState.GetTopFrameUnchecked() == frame - 1);
        return frame - 1;
    }
    else
    {
        return nullptr;
    }
}

static bool FrameNeedsSkipped(const Il2CppStackFrameInfo& frame)
{
    const MethodInfo* method = frame.method;
    const Il2CppClass* klass = method->klass;
    return (strcmp(klass->namespaze, "System.Diagnostics") == 0 && (strcmp(klass->name, "StackFrame") == 0 || strcmp(klass->name, "StackTrace") == 0)) ||
           (strcmp(klass->namespaze, "UnityEngine") == 0 && (strcmp(klass->name, "StackTraceUtility") == 0 || strcmp(klass->name, "Debug") == 0 ||
                                                             strcmp(klass->name, "Logger") == 0 || strcmp(klass->name, "DebugLogHandler") == 0));
}

static void SetupStackFrameInfo(const InterpFrame* frame, Il2CppStackFrameInfo& stackFrame)
{
    const MethodInfo* method = frame->method;
    const byte* actualIp = (const byte*)frame->ip;

    stackFrame.method = method;
    stackFrame.raw_ip = (uintptr_t)frame;

    if (!metadata::MetadataUtil::IsInterpreterMethod(method))
    {
        return;
    }

    metadata::InterpreterImage* interpImage = metadata::InterpreterImage::GetImage(method);
    if (!interpImage)
    {
        return;
    }

    metadata::PdbSymbolStore* pdbImage = interpImage->GetPDBImage();
    if (!pdbImage)
    {
        return;
    }
    pdbImage->SetupStackFrameInfo(method, frame->imi, actualIp, stackFrame);
}

void MachineState::AppendInterpreterFrames(il2cpp::vm::StackFrames& stackFrames)
{
    if (_frameTopIdx <= 0)
    {
        return;
    }
    size_t insertIndex = 0;
    for (; insertIndex < stackFrames.size(); insertIndex++)
    {
        if (FrameNeedsSkipped(stackFrames[insertIndex]))
        {
            break;
        }
    }
    stackFrames.insert(stackFrames.begin() + insertIndex, _frameTopIdx, Il2CppStackFrameInfo());
    InterpFrame* frameBase = _frames.GetBase<InterpFrame>();
    for (int32_t i = 0; i < _frameTopIdx; i++)
    {
        SetupStackFrameInfo(frameBase + i, stackFrames[insertIndex + i]);
    }
}

void MachineState::SetupFramesDebugInfo(il2cpp::vm::StackFrames& stackFrames)
{
    for (Il2CppStackFrameInfo& frame : stackFrames)
    {
        if (frame.method && MethodBridge::IsMethodPointerImplementedByInterp(frame.method))
        {
            metadata::InterpreterImage* interpImage = metadata::InterpreterImage::GetImage(frame.method);
            if (interpImage)
            {
                metadata::PdbSymbolStore* pdbImage = interpImage->GetPDBImage();
                if (pdbImage)
                {
                    const auto* interpFrame = reinterpret_cast<const InterpFrame*>(frame.raw_ip);
                    pdbImage->SetupStackFrameInfo(frame.method, interpFrame->imi, interpFrame->ip, frame);
                }
            }
        }
    }
}
} // namespace interp
} // namespace hybridclr
