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
#include "vm/GlobalMetadata.h"
#include "vm/Class.h"
#include "metadata/Il2CppTypeCompare.h"

#include "../CommonDef.h"
#include "MetadataDef.h"
#include "MetadataUtil.h"
#include "../interop/Il2CppApi.h"

namespace hybridclr
{
namespace metadata
{

class Image;

class MemberResolve
{
  public:

    static bool IsOverrideMethod(const Il2CppType* type1, const Il2CppMethodDefinition& method1, const Il2CppType* type2,
                                 const Il2CppMethodDefinition& method2);
    static bool IsOverrideMethodIgnoreName(const Il2CppType* type1, const Il2CppMethodDefinition& methodDef1, const Il2CppType* type2,
                                           const Il2CppMethodDefinition& methodDef2);

    static Il2CppMetadataMethodDefinitionHandle ResolveMethodDefinition(const Il2CppType* type, const char* resolveMethodName, const MethodRefSig& resolveSig);

    static const MethodInfo* GetMethodInfoFromMethodDef(const Il2CppType* type, Il2CppMetadataMethodDefinitionHandle methodHandle);

    static bool ResolveField(const Il2CppType* type, const char* resolveFieldName, const Il2CppType* resolveFieldType,
                             TypeFieldIndex& retFieldIndex);

    static void ResolveFieldThrow(const Il2CppType* type, const char* resolveFieldName, const Il2CppType* resolveFieldType,
                                  TypeFieldIndex& retFieldIndex);

    static bool IsMatchSigType(const Il2CppType* dstType, const Il2CppType* sigType, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                               Il2CppMetadataGenericContainerHandle methodGenericContainer);
    static bool IsMatchSigType(const Il2CppType* dstType, const Il2CppType* sigType, const Il2CppType** klassInstArgv, const Il2CppType** methodInstArgv);

    static bool IsMatchMethodSig(const Il2CppMethodDefinition& methodDef, const MethodRefSig& resolveSig,
                                 Il2CppMetadataGenericContainerHandle klassGenericContainer);
    static bool IsMatchMethodSig(const MethodInfo* methodDef, const MethodRefSig& resolveSig, Il2CppMetadataGenericContainerHandle klassGenericContainer);
    static bool IsMatchMethodSig(const MethodInfo* methodDef, const MethodRefSig& resolveSig, const Il2CppType** klassInstArgv,
                                 const Il2CppType** methodInstArgv);
};

} // namespace metadata
} // namespace hybridclr
