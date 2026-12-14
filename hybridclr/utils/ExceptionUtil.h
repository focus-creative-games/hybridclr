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
#include "../CommonDef.h"
#include "StringUtil.h"
#include "vm/Exception.h"
#include "../interop/Il2CppApi.h"

namespace hybridclr
{
namespace utils
{

class ExceptionUtil
{
  public:
    static void LogPanic(const char* errMsg);

    static Il2CppException* GetStackOverflowException(const char* msg)
    {
        return interop::Il2CppApi::GetStackOverflowException(msg);
    }

    static Il2CppException* GetBadImageFormatException(const char* msg)
    {
        return interop::Il2CppApi::GetBadImageFormatException(msg);
    }

    static Il2CppException* GetMissingFieldException(const char* msg)
    {
        return interop::Il2CppApi::GetMissingFieldException(msg);
    }

    static void Raise(Il2CppException* ex)
    {
        il2cpp::vm::Exception::Raise(ex);
    }

    static void RaiseStackOverflowException(const char* msg)
    {
        il2cpp::vm::Exception::Raise(interop::Il2CppApi::GetStackOverflowException(msg));
    }

    static void RaiseBadImageFormatException(const char* msg)
    {
        il2cpp::vm::Exception::Raise(interop::Il2CppApi::GetBadImageFormatException(msg));
    }

    static void RaiseMissingFieldException(const char* msg)
    {
        il2cpp::vm::Exception::Raise(interop::Il2CppApi::GetMissingFieldException(msg));
    }

    static void RaiseMissingFieldException(const Il2CppType* type, const char* fieldName)
    {
        if (!type)
        {
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetTypeLoadException("type not exists"));
        }
        std::string stdFullName = StringUtil::GetKlassCStringFullName(type);
        TEMP_FORMAT(errMsg, "field %s::%s not exists", stdFullName.c_str(), fieldName);
        il2cpp::vm::Exception::Raise(interop::Il2CppApi::GetMissingFieldException(errMsg));
    }

    static void RaiseNotSupportedException(const char* msg)
    {
        TEMP_FORMAT(errMsg, "hybridclr doesn't support %s", msg);
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetNotSupportedException(errMsg));
    }

    static void RaiseExecutionEngineException(const char* msg)
    {
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException(msg));
    }

    static void RaiseMethodNotFindException(const Il2CppType* type, const char* methodName)
    {
        if (!type)
        {
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetTypeLoadException("type not exists"));
        }

        std::string fullName = StringUtil::GetKlassCStringFullName(type);
        TEMP_FORMAT(errMsg, "MethodNotFind %s::%s", fullName.c_str(), methodName);
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetMissingMethodException(errMsg));
    }

    static void RaiseAOTGenericMethodNotInstantiatedException(const MethodInfo* method)
    {
        std::string methodName = StringUtil::GetMethodNameWithSignature(method);
        TEMP_FORMAT(errMsg, "AOT generic method not instantiated in aot. assembly:%s, method:%s", method->klass->image->name, methodName.c_str());
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetMissingMethodException(errMsg));
    }

    static void RaiseGetIndexOutOfRangeException()
    {
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetIndexOutOfRangeException());
    }

    static void RaiseGetInvalidOperationException(const char* msg)
    {
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetInvalidOperationException(msg));
    }

    static void RaiseArgumentNullException(const char* msg)
    {
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentNullException(msg));
    }
};

} // namespace utils
} // namespace hybridclr
