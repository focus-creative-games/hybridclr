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

#include "RuntimeConfig.h"
#include "utils/AtomicUtil.h"


#include "vm/Exception.h"
#include "vm/Thread.h"

namespace hybridclr
{

int32_t RuntimeConfig::s_objectStackSizeMain = 128 * 1024;
int32_t RuntimeConfig::s_objectStackSizeWorker = 128 * 1024;
int32_t RuntimeConfig::s_objectStackMax = 128 * 1024;
int32_t RuntimeConfig::s_frameStackSizeMain = 2 * 1024;
int32_t RuntimeConfig::s_frameStackSizeWorker = 2 * 1024;
int32_t RuntimeConfig::s_frameStackMax = 2 * 1024;
int32_t RuntimeConfig::s_exceptionFlowSizeMain = 512;
int32_t RuntimeConfig::s_exceptionFlowSizeWorker = 512;
int32_t RuntimeConfig::s_exceptionFlowMax = 512;

int32_t* RuntimeConfig::GetOptionStorage(RuntimeOptionId optionId)
{
    switch (optionId)
    {
    case RuntimeOptionId::InterpreterObjectStackSizeMain:
        return &s_objectStackSizeMain;
    case RuntimeOptionId::InterpreterObjectStackSizeWorker:
        return &s_objectStackSizeWorker;
    case RuntimeOptionId::InterpreterObjectStackMax:
        return &s_objectStackMax;
    case RuntimeOptionId::InterpreterFrameStackSizeMain:
        return &s_frameStackSizeMain;
    case RuntimeOptionId::InterpreterFrameStackSizeWorker:
        return &s_frameStackSizeWorker;
    case RuntimeOptionId::InterpreterFrameStackMax:
        return &s_frameStackMax;
    case RuntimeOptionId::InterpreterExceptionFlowSizeMain:
        return &s_exceptionFlowSizeMain;
    case RuntimeOptionId::InterpreterExceptionFlowSizeWorker:
        return &s_exceptionFlowSizeWorker;
    case RuntimeOptionId::InterpreterExceptionFlowMax:
        return &s_exceptionFlowMax;
    default:
        return nullptr;
    }
}

void RuntimeConfig::ValidateOptionValue(RuntimeOptionId optionId, int32_t value)
{
    if (value <= 0)
    {
        TEMP_FORMAT(optionIdStr, "%d", (int)optionId);
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentException(optionIdStr, "runtime option value must be > 0"));
    }

    switch (optionId)
    {
    case RuntimeOptionId::InterpreterObjectStackSizeMain:
    case RuntimeOptionId::InterpreterObjectStackSizeWorker:
        if (value > GetInterpreterObjectStackMax())
        {
            TEMP_FORMAT(optionIdStr, "%d", (int)optionId);
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentException(optionIdStr, "initial size must be <= max"));
        }
        break;
    case RuntimeOptionId::InterpreterFrameStackSizeMain:
    case RuntimeOptionId::InterpreterFrameStackSizeWorker:
        if (value > GetInterpreterFrameStackMax())
        {
            TEMP_FORMAT(optionIdStr, "%d", (int)optionId);
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentException(optionIdStr, "initial size must be <= max"));
        }
        break;
    case RuntimeOptionId::InterpreterExceptionFlowSizeMain:
    case RuntimeOptionId::InterpreterExceptionFlowSizeWorker:
        if (value > GetInterpreterExceptionFlowMax())
        {
            TEMP_FORMAT(optionIdStr, "%d", (int)optionId);
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentException(optionIdStr, "initial size must be <= max"));
        }
        break;
    case RuntimeOptionId::InterpreterObjectStackMax:
        if (value < GetInterpreterObjectStackSizeMain() || value < GetInterpreterObjectStackSizeWorker())
        {
            TEMP_FORMAT(optionIdStr, "%d", (int)optionId);
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentException(optionIdStr, "max must be >= main and worker initial sizes"));
        }
        break;
    case RuntimeOptionId::InterpreterFrameStackMax:
        if (value < GetInterpreterFrameStackSizeMain() || value < GetInterpreterFrameStackSizeWorker())
        {
            TEMP_FORMAT(optionIdStr, "%d", (int)optionId);
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentException(optionIdStr, "max must be >= main and worker initial sizes"));
        }
        break;
    case RuntimeOptionId::InterpreterExceptionFlowMax:
        if (value < GetInterpreterExceptionFlowSizeMain() || value < GetInterpreterExceptionFlowSizeWorker())
        {
            TEMP_FORMAT(optionIdStr, "%d", (int)optionId);
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentException(optionIdStr, "max must be >= main and worker initial sizes"));
        }
        break;
    default:
        break;
    }
}

bool RuntimeConfig::IsCurrentThreadMain()
{
    Il2CppThread* main = il2cpp::vm::Thread::Main();
    Il2CppThread* current = il2cpp::vm::Thread::Current();
    return main != nullptr && current == main;
}

int32_t RuntimeConfig::GetRuntimeOption(RuntimeOptionId optionId)
{
    int32_t* storage = GetOptionStorage(optionId);
    if (!storage)
    {
        TEMP_FORMAT(optionIdStr, "%d", (int)optionId);
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentException(optionIdStr, "invalid runtime option id"));
        return 0;
    }
    return utils::AtomicUtil::LoadRelaxed(storage);
}

void RuntimeConfig::SetRuntimeOption(RuntimeOptionId optionId, int32_t value)
{
    int32_t* storage = GetOptionStorage(optionId);
    if (!storage)
    {
        TEMP_FORMAT(optionIdStr, "%d", (int)optionId);
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentException(optionIdStr, "invalid runtime option id"));
        return;
    }
    ValidateOptionValue(optionId, value);
    utils::AtomicUtil::StoreRelaxed(storage, value);
}

uint32_t RuntimeConfig::GetObjectStackInitialSize()
{
    return (uint32_t)(IsCurrentThreadMain() ? GetInterpreterObjectStackSizeMain() : GetInterpreterObjectStackSizeWorker());
}

uint32_t RuntimeConfig::GetFrameStackInitialSize()
{
    return (uint32_t)(IsCurrentThreadMain() ? GetInterpreterFrameStackSizeMain() : GetInterpreterFrameStackSizeWorker());
}

uint32_t RuntimeConfig::GetExceptionFlowInitialSize()
{
    return (uint32_t)(IsCurrentThreadMain() ? GetInterpreterExceptionFlowSizeMain() : GetInterpreterExceptionFlowSizeWorker());
}

} // namespace hybridclr
