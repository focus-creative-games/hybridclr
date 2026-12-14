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
#include "CommonDef.h"
#include "utils/AtomicUtil.h"

namespace hybridclr
{

enum class RuntimeOptionId
{
    InterpreterObjectStackSizeMain = 1,
    InterpreterObjectStackSizeWorker = 2,
    InterpreterObjectStackMax = 3,
    InterpreterFrameStackSizeMain = 4,
    InterpreterFrameStackSizeWorker = 5,
    InterpreterFrameStackMax = 6,
    InterpreterExceptionFlowSizeMain = 7,
    InterpreterExceptionFlowSizeWorker = 8,
    InterpreterExceptionFlowMax = 9,
};

class RuntimeConfig
{
  public:

    // Dynamic get/set (C# RuntimeApi bridge). Prefer typed Get* below at C++ call sites.
    static int32_t GetRuntimeOption(RuntimeOptionId optionId);
    static void SetRuntimeOption(RuntimeOptionId optionId, int32_t value);

    // Each option is independently readable while another thread updates it.
    static int32_t GetInterpreterObjectStackSizeMain()
    {
        return utils::AtomicUtil::LoadRelaxed(&s_objectStackSizeMain);
    }

    static int32_t GetInterpreterObjectStackSizeWorker()
    {
        return utils::AtomicUtil::LoadRelaxed(&s_objectStackSizeWorker);
    }

    static int32_t GetInterpreterObjectStackMax()
    {
        return utils::AtomicUtil::LoadRelaxed(&s_objectStackMax);
    }

    static int32_t GetInterpreterFrameStackSizeMain()
    {
        return utils::AtomicUtil::LoadRelaxed(&s_frameStackSizeMain);
    }

    static int32_t GetInterpreterFrameStackSizeWorker()
    {
        return utils::AtomicUtil::LoadRelaxed(&s_frameStackSizeWorker);
    }

    static int32_t GetInterpreterFrameStackMax()
    {
        return utils::AtomicUtil::LoadRelaxed(&s_frameStackMax);
    }

    static int32_t GetInterpreterExceptionFlowSizeMain()
    {
        return utils::AtomicUtil::LoadRelaxed(&s_exceptionFlowSizeMain);
    }

    static int32_t GetInterpreterExceptionFlowSizeWorker()
    {
        return utils::AtomicUtil::LoadRelaxed(&s_exceptionFlowSizeWorker);
    }

    static int32_t GetInterpreterExceptionFlowMax()
    {
        return utils::AtomicUtil::LoadRelaxed(&s_exceptionFlowMax);
    }

    static bool IsCurrentThreadMain();

    // Fixed capacity for the current thread.
    static uint32_t GetObjectStackInitialSize();
    static uint32_t GetFrameStackInitialSize();
    static uint32_t GetExceptionFlowInitialSize();

  private:
    static int32_t* GetOptionStorage(RuntimeOptionId optionId);
    static void ValidateOptionValue(RuntimeOptionId optionId, int32_t value);

    static int32_t s_objectStackSizeMain;
    static int32_t s_objectStackSizeWorker;
    static int32_t s_objectStackMax;
    static int32_t s_frameStackSizeMain;
    static int32_t s_frameStackSizeWorker;
    static int32_t s_frameStackMax;
    static int32_t s_exceptionFlowSizeMain;
    static int32_t s_exceptionFlowSizeWorker;
    static int32_t s_exceptionFlowMax;

};

} // namespace hybridclr
