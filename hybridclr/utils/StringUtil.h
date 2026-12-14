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
#include <cstring>
#include <string>

#include "utils/StringView.h"
#include "../interop/Il2CppApi.h"

namespace hybridclr
{
namespace utils
{

class StringUtil
{
  public:
    static const char* GetAssemblyNameFromPath(const char* assPath);
    static const char* CopyString(const char* src);
    static const char* ConcatNewString(const char* s1, const char* s2);

    static il2cpp::utils::StringView<char> CStringToStringView(const char* str)
    {
        return il2cpp::utils::StringView<char>(str, std::strlen(str));
    }

    static std::string GetKlassCStringFullName(const Il2CppType* type)
    {
        return interop::Il2CppApi::GetKlassFullName2(type);
    }

    static void AppendTypeName(std::string& s, const Il2CppType* type)
    {
        s.append(GetKlassCStringFullName(type));
    }

    static std::string GetMethodNameWithSignature(const MethodInfo* method)
    {
        std::string name;
        AppendTypeName(name, method->return_type);
        name.append(" ");

        name.append(GetKlassCStringFullName(&method->klass->byval_arg));
        name.append("::");
        name.append(method->name);
        if (method->genericMethod && method->genericMethod->context.method_inst)
        {
            name.append("<");
            const Il2CppGenericInst* gi = method->genericMethod->context.method_inst;
            for (uint32_t i = 0; i < gi->type_argc; i++)
            {
                if (i > 0)
                {
                    name.append(",");
                }
                AppendTypeName(name, gi->type_argv[i]);
            }
            name.append(">");
        }
        name.append("(");
        for (uint8_t i = 0; i < method->parameters_count; i++)
        {
            if (i > 0)
            {
                name.append(",");
            }
            AppendTypeName(name, method->parameters[i]);
        }
        name.append(")");
        return name;
    }
};

} // namespace utils
} // namespace hybridclr
