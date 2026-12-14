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
#include "Il2CppApi.h"
#include "vm/GlobalMetadataFileInternals.h"

namespace hybridclr
{
namespace interop
{
class MetadataCompat
{
  public:
    static const Il2CppTypeDefinition* GetInterpreterTypeDefinitionFromTypeHandle(Il2CppMetadataTypeHandle handle)
    {
        return (const Il2CppTypeDefinition*)handle;
    }

    static const Il2CppMethodDefinition* GetInterpreterMethodDefinitionFromMethodHandle(Il2CppMetadataMethodDefinitionHandle handle)
    {
        return (const Il2CppMethodDefinition*)handle;
    }
};

#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
#define HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(_methodDef, _methodHandle)            \
    const Il2CppMethodDefinition* _methodDef;                                                \
    Il2CppMethodDefinition _methodDef##_tmp;                                                 \
    if (!metadata::MetadataUtil::IsInterpreterMethodHandle(_methodHandle))                                \
    {                                                                                        \
        _methodDef##_tmp = interop::Il2CppApi::GetMethodDefinitionFromHandle(_methodHandle); \
        _methodDef = &_methodDef##_tmp;                                                      \
    }                                                                                        \
    else                                                                                     \
    {                                                                                        \
        _methodDef = (const Il2CppMethodDefinition*)(_methodHandle);                         \
    }
#define HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(_typeDef, _typeHandle)                \
    const Il2CppTypeDefinition* _typeDef;                                                  \
    Il2CppTypeDefinition _typeDef##_tmp;                                                   \
    if (!metadata::MetadataUtil::IsInterpreterTypeHandle(_typeHandle))                                  \
    {                                                                                      \
        _typeDef##_tmp = interop::Il2CppApi::GetTypeDefinitionFromTypeHandle(_typeHandle); \
        _typeDef = &_typeDef##_tmp;                                                        \
    }                                                                                      \
    else                                                                                   \
    {                                                                                      \
        _typeDef = (const Il2CppTypeDefinition*)(_typeHandle);                             \
    }
#define HYBRIDCLR_DECODE_PARAM_DEFINITION_FROM_METHOD_AND_INDEX(_paramDef, _methodDef, _index) \
    const Il2CppParameterDefinition _paramDef = interop::Il2CppApi::GetParameterDefinitionFromIndex(_methodDef, _index);
#define HYBRIDCLR_DECODE_FIELD_DEFINITION_FROM_HANDLE(_fieldDef, _fieldIndex) \
    const Il2CppFieldDefinition _fieldDef = interop::Il2CppApi::GetFieldDefinitionFromIndex(_fieldIndex);

#define HYBRIDCLR_DECODE_GENERIC_PARAMETER_FROM_HANDLE(_genericParameter, _handle) \
    const Il2CppGenericParameter _genericParameter = interop::Il2CppApi::GetGenericParameterFromHandle(_handle);
#else // !HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
#define HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(_methodDef, _methodHandle) \
    const Il2CppMethodDefinition* _methodDef = (const Il2CppMethodDefinition*)(_methodHandle);
#define HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(_typeDef, _typeHandle) const Il2CppTypeDefinition* _typeDef = (const Il2CppTypeDefinition*)(_typeHandle);
#define HYBRIDCLR_DECODE_PARAM_DEFINITION_FROM_METHOD_AND_INDEX(_paramDef, _methodDef, _index) \
    const Il2CppParameterDefinition& _paramDef = hybridclr::interop::Il2CppApi::GetParameterDefinitionFromIndex(_methodDef, _index);
#define HYBRIDCLR_DECODE_FIELD_DEFINITION_FROM_HANDLE(_fieldDef, _fieldIndex) \
    const Il2CppFieldDefinition& _fieldDef = hybridclr::interop::Il2CppApi::GetFieldDefinitionFromIndex(_fieldIndex);
#define HYBRIDCLR_DECODE_GENERIC_PARAMETER_FROM_HANDLE(_genericParameter, _handle) \
    const Il2CppGenericParameter& _genericParameter = *(const Il2CppGenericParameter*)(_handle);
#endif // HYBRIDCLR_UNITY_6000_3_X_OR_NEWER

#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
#define HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_HANDLE(_genericContainer, _handle)  \
    const Il2CppGenericContainer _genericContainer##_storage = ::hybridclr::interop::Il2CppApi::GetGenericContainerFromHandle(_handle); \
     const Il2CppGenericContainer* _genericContainer = &_genericContainer##_storage;
#define HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_INDEX(_genericContainer, _index)  \
    const Il2CppGenericContainer _genericContainer##_storage = ::hybridclr::interop::Il2CppApi::GetGenericContainerFromIndex(_index); \
     const Il2CppGenericContainer* _genericContainer = &_genericContainer##_storage;
#else
#define HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_HANDLE(_genericContainer, _handle) \
    const Il2CppGenericContainer* _genericContainer = (const Il2CppGenericContainer*)(_handle);
#define HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_INDEX(_genericContainer, _index) \
    const Il2CppGenericContainer* _genericContainer = (const Il2CppGenericContainer*)(interop::Il2CppApi::GetGenericContainerHandleFromIndex(_index));
#endif
} // namespace interop
} // namespace hybridclr