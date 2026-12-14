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

#pragma once
#include <stack>
#include <algorithm>
#include <cstring>

#include "../CommonDef.h"

#include "gc/GarbageCollector.h"
#include "vm/Exception.h"
#include "vm/StackTrace.h"
#include "os/ThreadLocalValue.h"

#include "../metadata/TokenUtil.h"
#include "../metadata/MetadataIndex.h"
#include "../metadata/MetadataUtil.h"
#include "../metadata/MemberResolve.h"
#include "../RuntimeConfig.h"

#include "InterpreterDefs.h"
#include "MethodBridge.h"
#include "../utils/MemoryUtil.h"
#include "../utils/ExceptionUtil.h"
#include "../Il2CppCompatibleDef.h"

namespace hybridclr
{
namespace interp
{

struct FixedStackBuffer
{
    void* base = nullptr;
    int32_t size = 0;
    size_t allocatedBytes = 0;

    void Init(size_t elementSize, int32_t count);
    void Release();

    template <typename T>
    T* GetBase() const
    {
        return (T*)base;
    }
};

struct alignas(8) LocallocChunk
{
    LocallocChunk* prev;
    size_t capacity;
    size_t used;
};

class MachineState
{
  public:
    static MachineState& GetCurrentThreadMachineState()
    {
        MachineState* state = nullptr;
        s_machineState.GetValue((void**)&state);
        if (!state)
        {
            state = new MachineState();
            s_machineState.SetValue(state);
        }
        return *state;
    }

    static void FreeThreadLocalMachineState()
    {
        MachineState* state = nullptr;
        s_machineState.GetValue((void**)&state);
        if (state)
        {
            delete state;
            s_machineState.SetValue(nullptr);
        }
    }

    MachineState();
    ~MachineState();

    static std::pair<void*, size_t> GetGCRootData(void* root)
    {
        MachineState* machineState = (MachineState*)root;
        if (machineState->_stack.base && machineState->_stackTopIdx > 0)
        {
            return std::make_pair((void*)machineState->_stack.base, machineState->_stackTopIdx * sizeof(StackObject));
        }
        else
        {
            return std::make_pair(nullptr, 0);
        }
    }

    StackObject* AllocArgments(int32_t argCount)
    {
        return AllocStackSlot(argCount);
    }

    static std::pair<void*, size_t> GetExceptionFlowGCRootData(void* root)
    {
        FixedStackBuffer* buffer = (FixedStackBuffer*)root;
        // Inactive entries are cleared on pop or rewind.
        return std::make_pair(buffer->base, (size_t)buffer->size * sizeof(ExceptionFlowInfo));
    }

    StackObject* GetStackBasePtr() const
    {
        return _stack.GetBase<StackObject>();
    }

    int32_t GetStackTop() const
    {
        return _stackTopIdx;
    }

    StackObject* AllocStackSlot(int32_t slotNum)
    {
        if (!_stack.base)
        {
            InitEvalStack();
        }
        if (slotNum > _stack.size - _stackTopIdx)
        {
            utils::ExceptionUtil::RaiseStackOverflowException("AllocStackSlot");
        }
        StackObject* dataPtr = _stack.GetBase<StackObject>() + _stackTopIdx;
        _stackTopIdx += slotNum;
#if DEBUG
        std::memset(dataPtr, 0xEA, slotNum * sizeof(StackObject));
#endif
        return dataPtr;
    }

    void* AllocLocalloc(size_t size);

    LocallocFrameMark GetLocallocMark() const
    {
        LocallocFrameMark mark;
        mark.chunk = _locallocChunk;
        mark.usedInChunk = _locallocChunk ? _locallocChunk->used : 0;
        return mark;
    }

    void SetLocallocMark(LocallocFrameMark mark);

    void SetStackTop(int32_t oldTop)
    {
        _stackTopIdx = oldTop;
    }

    uint32_t GetFrameTopIdx() const
    {
        return _frameTopIdx;
    }

    InterpFrame* PushFrame(int32_t stackSlotCount, StackObject*& stackBase)
    {
        if (!_frames.base)
        {
            InitFrames();
        }
        if (_frameTopIdx >= _frames.size)
        {
            utils::ExceptionUtil::RaiseStackOverflowException("AllocFrame");
        }
        // Check frame capacity before advancing the eval stack. AllocStackSlot
        // can also fail, so publish the frame only after both checks succeed.
        stackBase = AllocStackSlot(stackSlotCount);
        return _frames.GetBase<InterpFrame>() + _frameTopIdx++;
    }

    void PopFrame()
    {
        IL2CPP_ASSERT(_frameTopIdx > 0);
        --_frameTopIdx;
    }

    void PopFrameN(int32_t count)
    {
        IL2CPP_ASSERT(count > 0 && _frameTopIdx >= count);
        _frameTopIdx -= count;
    }

    InterpFrame* GetTopFrame() const
    {
        if (_frameTopIdx > 0)
        {
            return _frames.GetBase<InterpFrame>() + _frameTopIdx - 1;
        }
        else
        {
            return nullptr;
        }
    }

    InterpFrame* GetTopFrameUnchecked() const
    {
        return _frames.GetBase<InterpFrame>() + _frameTopIdx - 1;
    }

    ExceptionFlowInfo* AllocExceptionFlow(int32_t count)
    {
        if (!_exceptionFlows.base)
        {
            InitExceptionFlows();
        }
        if (count > _exceptionFlows.size - _exceptionFlowTopIdx)
        {
            utils::ExceptionUtil::RaiseExecutionEngineException("AllocExceptionFlowZero");
        }
        ExceptionFlowInfo* efi = _exceptionFlows.GetBase<ExceptionFlowInfo>() + _exceptionFlowTopIdx;
        _exceptionFlowTopIdx += count;
        return efi;
    }

    uint32_t GetExceptionFlowTopIdx() const
    {
        return _exceptionFlowTopIdx;
    }

    void SetExceptionFlowTopIdx(uint32_t exTopIdx)
    {
        IL2CPP_ASSERT(exTopIdx <= (uint32_t)_exceptionFlowTopIdx);
        if (exTopIdx < (uint32_t)_exceptionFlowTopIdx)
            std::memset(_exceptionFlows.GetBase<ExceptionFlowInfo>() + exTopIdx, 0,
                (_exceptionFlowTopIdx - exTopIdx) * sizeof(ExceptionFlowInfo));
        _exceptionFlowTopIdx = exTopIdx;
    }

    void SetExceptionFlowTop(ExceptionFlowInfo* top)
    {
        SetExceptionFlowTopIdx((uint32_t)(top - _exceptionFlows.GetBase<ExceptionFlowInfo>()));
    }

    InterpFrameExtra* AllocFrameExtra()
    {
        if (!_frameExtras.base)
        {
            InitFrameExtras();
        }
        if (_frameExtraTopIdx >= _frameExtras.size)
        {
            utils::ExceptionUtil::RaiseStackOverflowException("AllocFrameExtra");
        }
        InterpFrameExtra* extra = _frameExtras.GetBase<InterpFrameExtra>() + _frameExtraTopIdx++;
        std::memset(extra, 0, sizeof(InterpFrameExtra));
        return extra;
    }

    void RewindFrameExtra(InterpFrameExtra* extra)
    {
        IL2CPP_ASSERT(extra != nullptr && _frameExtras.base != nullptr);
        int32_t idx = (int32_t)(extra - _frameExtras.GetBase<InterpFrameExtra>());
        IL2CPP_ASSERT(idx >= 0 && idx < _frameExtraTopIdx);
        _frameExtraTopIdx = idx;
    }

    void PushExecutingImage(const Il2CppImage* image)
    {
        _executingImageStack.push(image);
    }

    void PopExecutingImage()
    {
        _executingImageStack.pop();
    }

    const Il2CppImage* GetTopExecutingImage() const
    {
        if (_executingImageStack.empty())
        {
            return nullptr;
        }
        else
        {
            return _executingImageStack.top();
        }
    }

    void AppendInterpreterFrames(il2cpp::vm::StackFrames& stackFrames);
    void SetupFramesDebugInfo(il2cpp::vm::StackFrames& stackFrames);

  private:
    void InitEvalStack();
    void InitFrames();
    void InitExceptionFlows();
    void InitFrameExtras();
    void ReleaseLocallocArena();


    static il2cpp::os::ThreadLocalValue s_machineState;

    FixedStackBuffer _stack;
    int32_t _stackTopIdx;

    FixedStackBuffer _frames;
    int32_t _frameTopIdx;

    FixedStackBuffer _exceptionFlows;
    int32_t _exceptionFlowTopIdx;

    FixedStackBuffer _frameExtras;
    int32_t _frameExtraTopIdx;

    LocallocChunk* _locallocChunk;

    std::stack<const Il2CppImage*> _executingImageStack;
};

class InterpImageOfCurrentConstructingCustomAttributeScope
{
  public:
    InterpImageOfCurrentConstructingCustomAttributeScope(MachineState& state, const Il2CppImage* image) : _state(state)
    {
        _state.PushExecutingImage(image);
    }

    ~InterpImageOfCurrentConstructingCustomAttributeScope()
    {
        _state.PopExecutingImage();
    }

  private:
    MachineState& _state;
};

IL2CPP_FORCE_INLINE InterpFrameExtra* EnsureInterpFrameExtra(InterpFrame* frame, MachineState& machine)
{
    InterpFrameExtra* extra = frame->extra;
    if (HYBRIDCLR_UNLIKELY(extra == nullptr))
    {
        extra = machine.AllocFrameExtra();
        frame->extra = extra;
    }
    return extra;
}

class InterpFrameGroup
{
  public:
    InterpFrameGroup(MachineState& ms) : _machineState(ms), _stackBaseIdx(ms.GetStackTop()), _frameBaseIdx(ms.GetFrameTopIdx())
    {
    }

    void CleanUpFrames()
    {
        IL2CPP_ASSERT(_machineState.GetFrameTopIdx() >= _frameBaseIdx);
        uint32_t n = _machineState.GetFrameTopIdx() - _frameBaseIdx;
        if (n > 0)
        {
            for (uint32_t i = 0; i < n; i++)
            {
                LeaveFrame();
            }
        }
    }

    InterpFrame* EnterFrameFromInterpreter(const MethodInfo* method, StackObject* argBase);

    InterpFrame* EnterFrameFromNative(const MethodInfo* method, StackObject* argBase);

    InterpFrame* LeaveFrame();

    IL2CPP_FORCE_INLINE void* AllocLoc(uint64_t originSize, bool fillZero)
    {
        if (originSize == 0)
        {
            return nullptr;
        }
        // Validate the full unsigned input before narrowing or rounding up.
        if (originSize > (uint64_t)SIZE_MAX - 7)
        {
            utils::ExceptionUtil::RaiseStackOverflowException("AllocLoc: size exceeds native allocation range");
        }
        const size_t size = ((size_t)originSize + 7) & ~(size_t)7;
        if (size > SIZE_MAX - sizeof(LocallocChunk))
        {
            utils::ExceptionUtil::RaiseStackOverflowException("AllocLoc: chunk size overflow");
        }
        InterpFrame* frame = _machineState.GetTopFrame();
        IL2CPP_ASSERT(frame != nullptr);
        InterpFrameExtra* extra = EnsureInterpFrameExtra(frame, _machineState);
        if (!extra->locallocSaved)
        {
            extra->oldLocallocMark = _machineState.GetLocallocMark();
            extra->locallocSaved = 1;
        }
        void* data = _machineState.AllocLocalloc(size);
        if (fillZero)
        {
            std::memset(data, 0, size);
        }
        return data;
    }

    size_t GetFrameCount() const
    {
        return _machineState.GetFrameTopIdx() - _frameBaseIdx;
    }

  private:
    MachineState& _machineState;
    int32_t _stackBaseIdx;
    uint32_t _frameBaseIdx;
};
} // namespace interp
} // namespace hybridclr
