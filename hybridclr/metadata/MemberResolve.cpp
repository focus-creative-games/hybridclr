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

#include "MemberResolve.h"

#include "il2cpp-api-types.h"
#include "il2cpp-blob.h"
#include "il2cpp-class-internals.h"
#include "il2cpp-metadata.h"
#include "metadata/GenericMethod.h"
#include "vm/GlobalMetadata.h"
#include "vm/GlobalMetadataFileInternals.h"
#include "vm/Type.h"
#include "vm/Class.h"
#include "vm/MetadataCache.h"
#include "metadata/Il2CppTypeCompare.h"
#include "metadata/GenericMetadata.h"

#include "../utils/ExceptionUtil.h"
#include "MetadataPool.h"
#include "MetadataUtil.h"
#include "MetadataIndex.h"
#include "../interop/MetadataCompat.h"

namespace hybridclr
{
namespace metadata
{

static bool IsSameOverrideType(const Il2CppType* t1, const Il2CppType* t2)
{
    if (t1->type != t2->type)
    {
        return false;
    }

    if (t1->byref != t2->byref)
    {
        return false;
    }

    switch (t1->type)
    {
    case IL2CPP_TYPE_VALUETYPE:
    case IL2CPP_TYPE_CLASS:
        return t1->data.typeHandle == t2->data.typeHandle;
    case IL2CPP_TYPE_PTR:
    case IL2CPP_TYPE_SZARRAY:
        return IsSameOverrideType(t1->data.type, t2->data.type);

    case IL2CPP_TYPE_ARRAY:
    {
        if (t1->data.array->rank != t2->data.array->rank)
        {
            return false;
        }
        return IsSameOverrideType(t1->data.array->etype, t2->data.array->etype);
    }
    case IL2CPP_TYPE_GENERICINST:
    {
        const Il2CppGenericInst* i1 = MetadataUtil::GetGenericClassInst(t1->data.generic_class);
        const Il2CppGenericInst* i2 = MetadataUtil::GetGenericClassInst(t2->data.generic_class);

        // this happens when maximum generic recursion is hit
        if (i1 == NULL || i2 == NULL)
        {
            return i1 == i2;
        }

        if (i1->type_argc != i2->type_argc)
            return false;

        if (!IsSameOverrideType(t1->data.generic_class->type, t2->data.generic_class->type))
            return false;

        for (uint32_t i = 0; i < i1->type_argc; ++i)
        {
            if (!IsSameOverrideType(i1->type_argv[i], i2->type_argv[i]))
            {
                return false;
            }
        }

        return true;
    }
    case IL2CPP_TYPE_VAR:
    {
        return t1->data.genericParameterHandle == t2->data.genericParameterHandle;
    }
    case IL2CPP_TYPE_MVAR:
    {
        HYBRIDCLR_DECODE_GENERIC_PARAMETER_FROM_HANDLE(gp1, t1->data.genericParameterHandle);
        HYBRIDCLR_DECODE_GENERIC_PARAMETER_FROM_HANDLE(gp2, t2->data.genericParameterHandle);
        return gp1.num == gp2.num;
    }
    default:
        return true;
    }
    utils::ExceptionUtil::RaiseExecutionEngineException("");
    return false;
}

static bool IsGenericMethodSameGenericParamCount(const Il2CppMethodDefinition& method1, const Il2CppMethodDefinition& method2)
{
    if (method1.genericContainerIndex == kGenericContainerIndexInvalid)
    {
        return method2.genericContainerIndex == kGenericContainerIndexInvalid;
    }
    else
    {
        if (method2.genericContainerIndex == kGenericContainerIndexInvalid)
        {
            return false;
        }
        else
        {
            HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_INDEX(genericContainer1, method1.genericContainerIndex);
            HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_INDEX(genericContainer2, method2.genericContainerIndex);
            return genericContainer1->type_argc == genericContainer2->type_argc;
        }
    }
}

bool MemberResolve::IsMatchSigType(const Il2CppType* dstType, const Il2CppType* sigType, const Il2CppType** klassInstArgv, const Il2CppType** methodInstArgv)
{
    if (dstType->byref != sigType->byref)
    {
        return false;
    }

    if (sigType->type == IL2CPP_TYPE_VAR)
    {
        sigType = klassInstArgv[sigType->data.__genericParameterIndex];
    }
    else if (sigType->type == IL2CPP_TYPE_MVAR)
    {
        sigType = methodInstArgv[sigType->data.__genericParameterIndex];
    }

    if (dstType->type != sigType->type)
    {
        return false;
    }
    switch (sigType->type)
    {
    case IL2CPP_TYPE_VALUETYPE:
    case IL2CPP_TYPE_CLASS:
        return dstType->data.typeHandle == sigType->data.typeHandle;
    case IL2CPP_TYPE_PTR:
    case IL2CPP_TYPE_SZARRAY:
        return IsMatchSigType(dstType->data.type, sigType->data.type, klassInstArgv, methodInstArgv);

    case IL2CPP_TYPE_ARRAY:
    {
        if (dstType->data.array->rank != sigType->data.array->rank)
        {
            return false;
        }
        return IsMatchSigType(dstType->data.array->etype, sigType->data.array->etype, klassInstArgv, methodInstArgv);
    }
    case IL2CPP_TYPE_GENERICINST:
    {
        const Il2CppGenericInst* i1 = MetadataUtil::GetGenericClassInst(dstType->data.generic_class);
        const Il2CppGenericInst* i2 = MetadataUtil::GetGenericClassInst(sigType->data.generic_class);

        // this happens when maximum generic recursion is hit
        if (i1 == NULL || i2 == NULL)
        {
            return i1 == i2;
        }

        if (i1->type_argc != i2->type_argc)
            return false;

        if (!IsMatchSigType(dstType->data.generic_class->type, sigType->data.generic_class->type, klassInstArgv, methodInstArgv))
            return false;

        for (uint32_t i = 0; i < i1->type_argc; ++i)
        {
            if (!IsMatchSigType(i1->type_argv[i], i2->type_argv[i], klassInstArgv, methodInstArgv))
            {
                return false;
            }
        }

        return true;
    }
    case IL2CPP_TYPE_VAR:
    {
        utils::ExceptionUtil::RaiseNotSupportedException("");
        break;
    }
    case IL2CPP_TYPE_MVAR:
    {
        utils::ExceptionUtil::RaiseNotSupportedException("");
        break;
    }
    default:
        return true;
    }
    utils::ExceptionUtil::RaiseExecutionEngineException("");
    return false;
}



bool MemberResolve::IsOverrideMethodIgnoreName(const Il2CppType* type1, const Il2CppMethodDefinition& methodDef1, const Il2CppType* type2,
                                               const Il2CppMethodDefinition& methodDef2)
{
    if (methodDef1.parameterCount != methodDef2.parameterCount)
    {
        return false;
    }
    if (!IsGenericMethodSameGenericParamCount(methodDef1, methodDef2))
    {
        return false;
    }

    const Il2CppType* returnType1 = MetadataUtil::TryInflateIfNeed(type1, il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(methodDef1.returnType));
    const Il2CppType* returnType2 = MetadataUtil::TryInflateIfNeed(type2, il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(methodDef2.returnType));

    if (!IsSameOverrideType(returnType1, returnType2))
    {
        return false;
    }

    for (uint32_t i = 0; i < methodDef1.parameterCount; i++)
    {
        HYBRIDCLR_DECODE_PARAM_DEFINITION_FROM_METHOD_AND_INDEX(srcParam, methodDef1, i);
        HYBRIDCLR_DECODE_PARAM_DEFINITION_FROM_METHOD_AND_INDEX(dstParam, methodDef2, i);

        const Il2CppType* paramType1 = MetadataUtil::TryInflateIfNeed(type1, il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(srcParam.typeIndex));
        const Il2CppType* paramType2 = MetadataUtil::TryInflateIfNeed(type2, il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(dstParam.typeIndex));

        if (!IsSameOverrideType(paramType1, paramType2))
        {
            return false;
        }
    }
    return true;
}

bool MemberResolve::IsOverrideMethod(const Il2CppType* type1, const Il2CppMethodDefinition& methodDef1, const Il2CppType* type2,
                                     const Il2CppMethodDefinition& methodDef2)
{
    const char* name1 = interop::Il2CppApi::GetCStringFromIndex(methodDef1.nameIndex);
    const char* name2 = interop::Il2CppApi::GetCStringFromIndex(methodDef2.nameIndex);
    if (std::strcmp(name1, name2))
    {
        return false;
    }
    return IsOverrideMethodIgnoreName(type1, methodDef1, type2, methodDef2);
}

bool MemberResolve::IsMatchSigType(const Il2CppType* dstType, const Il2CppType* sigType, Il2CppMetadataGenericContainerHandle klassGenericContainHandle,
                                   Il2CppMetadataGenericContainerHandle methodGenericContainHandle)
{
    if (dstType->type != sigType->type)
    {
        return false;
    }

    if (dstType->byref != sigType->byref)
    {
        return false;
    }

    switch (dstType->type)
    {
    case IL2CPP_TYPE_VALUETYPE:
    case IL2CPP_TYPE_CLASS:
        return dstType->data.typeHandle == sigType->data.typeHandle;
    case IL2CPP_TYPE_PTR:
    case IL2CPP_TYPE_SZARRAY:
        return IsMatchSigType(dstType->data.type, sigType->data.type, klassGenericContainHandle, methodGenericContainHandle);

    case IL2CPP_TYPE_ARRAY:
    {
        if (dstType->data.array->rank != sigType->data.array->rank)
        {
            return false;
        }
        return IsMatchSigType(dstType->data.array->etype, sigType->data.array->etype, klassGenericContainHandle, methodGenericContainHandle);
    }
    case IL2CPP_TYPE_GENERICINST:
    {
        const Il2CppGenericInst* i1 = MetadataUtil::GetGenericClassInst(dstType->data.generic_class);
        const Il2CppGenericInst* i2 = MetadataUtil::GetGenericClassInst(sigType->data.generic_class);

        // this happens when maximum generic recursion is hit
        if (i1 == NULL || i2 == NULL)
        {
            return i1 == i2;
        }

        if (i1->type_argc != i2->type_argc)
            return false;

        if (!IsMatchSigType(dstType->data.generic_class->type, sigType->data.generic_class->type, klassGenericContainHandle, methodGenericContainHandle))
            return false;

        for (uint32_t i = 0; i < i1->type_argc; ++i)
        {
            if (!IsMatchSigType(i1->type_argv[i], i2->type_argv[i], klassGenericContainHandle, methodGenericContainHandle))
            {
                return false;
            }
        }

        return true;
    }
    case IL2CPP_TYPE_VAR:
    {
        HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_HANDLE(klassGenericContain, klassGenericContainHandle);
        if ((int32_t)sigType->data.__genericParameterIndex >= klassGenericContain->type_argc)
        {
            return false;
        }
        Il2CppMetadataGenericParameterHandle sigGph =
            il2cpp::vm::GlobalMetadata::GetGenericParameterFromIndex(klassGenericContainHandle, sigType->data.__genericParameterIndex);
        return dstType->data.genericParameterHandle == sigGph;
    }
    case IL2CPP_TYPE_MVAR:
    {
        HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_HANDLE(methodGenericContain, methodGenericContainHandle);
        if ((int32_t)sigType->data.__genericParameterIndex >= methodGenericContain->type_argc)
        {
            return false;
        }
        Il2CppMetadataGenericParameterHandle sigGph =
            il2cpp::vm::GlobalMetadata::GetGenericParameterFromIndex(methodGenericContainHandle, sigType->data.__genericParameterIndex);
        return dstType->data.genericParameterHandle == sigGph;
    }
    default:
        return true;
    }
    utils::ExceptionUtil::RaiseExecutionEngineException("");
    return false;
}

bool MemberResolve::IsMatchMethodSig(const Il2CppMethodDefinition& methodDef, const MethodRefSig& resolveSig,
                                     Il2CppMetadataGenericContainerHandle klassGenericContainHandle)
{
    if (methodDef.parameterCount != (uint16_t)resolveSig.params.size())
    {
        return false;
    }
    Il2CppMetadataGenericContainerHandle methodGenericContainHandle = nullptr;
    // if generic param not match. return false
    if (methodDef.genericContainerIndex == kGenericContainerIndexInvalid)
    {
        if (resolveSig.genericParamCount)
        {
            return false;
        }
    }
    else
    {
        methodGenericContainHandle = interop::Il2CppApi::GetGenericContainerHandleFromIndex(methodDef.genericContainerIndex);
        HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_HANDLE(methodGenericContain, methodGenericContainHandle);
        if (resolveSig.genericParamCount != methodGenericContain->type_argc)
        {
            return false;
        }
    }

    const Il2CppType* returnType1 = resolveSig.returnType;
    const Il2CppType* returnType2 = il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(methodDef.returnType);
    if (!IsMatchSigType(returnType2, returnType1, klassGenericContainHandle, methodGenericContainHandle))
    {
        return false;
    }
    for (uint32_t i = 0; i < methodDef.parameterCount; i++)
    {
        const Il2CppType* paramType1 = resolveSig.params[i];
        HYBRIDCLR_DECODE_PARAM_DEFINITION_FROM_METHOD_AND_INDEX(dstParam, methodDef, i);
        const Il2CppType* paramType2 = il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(dstParam.typeIndex);
        if (!IsMatchSigType(paramType2, paramType1, klassGenericContainHandle, methodGenericContainHandle))
        {
            return false;
        }
    }
    return true;
}

bool MemberResolve::IsMatchMethodSig(const MethodInfo* methodDef, const MethodRefSig& resolveSig,
                                     Il2CppMetadataGenericContainerHandle klassGenericContainHandle)
{
    if ((size_t)methodDef->parameters_count != resolveSig.params.size())
    {
        return false;
    }
    Il2CppMetadataGenericContainerHandle methodGenericContainHandle = MetadataUtil::GetGenericContainer(methodDef);
    if (methodGenericContainHandle)
    {
        HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_HANDLE(methodGenericContain, methodGenericContainHandle);
        if (methodGenericContain->type_argc != resolveSig.genericParamCount)
        {
            return false;
        }
    }
    else
    {
        if (resolveSig.genericParamCount)
        {
            return false;
        }
    }
    const Il2CppType* returnType1 = resolveSig.returnType;
    const Il2CppType* returnType2 = methodDef->return_type;
    if (!IsMatchSigType(returnType2, returnType1, klassGenericContainHandle, methodGenericContainHandle))
    {
        return false;
    }
    for (uint32_t i = 0; i < methodDef->parameters_count; i++)
    {
        const Il2CppType* paramType1 = resolveSig.params[i];
        const Il2CppType* paramType2 = methodDef->parameters[i];
        if (!IsMatchSigType(paramType2, paramType1, klassGenericContainHandle, methodGenericContainHandle))
        {
            return false;
        }
    }
    return true;
}

bool MemberResolve::IsMatchMethodSig(const MethodInfo* methodDef, const MethodRefSig& resolveSig, const Il2CppType** klassInstArgv,
                                     const Il2CppType** methodInstArgv)
{
    if ((size_t)methodDef->parameters_count != resolveSig.params.size())
    {
        return false;
    }
    Il2CppMetadataGenericContainerHandle methodGenericContainHandle = MetadataUtil::GetGenericContainer(methodDef);
    if (methodGenericContainHandle)
    {
        HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_HANDLE(methodGenericContain, methodGenericContainHandle);
        if (methodGenericContain->type_argc != resolveSig.genericParamCount)
        {
            return false;
        }
    }
    else
    {
        if (resolveSig.genericParamCount)
        {
            return false;
        }
    }
    const Il2CppType* returnType1 = resolveSig.returnType;
    const Il2CppType* returnType2 = methodDef->return_type;
    if (!IsMatchSigType(returnType2, returnType1, klassInstArgv, methodInstArgv))
    {
        return false;
    }
    for (uint32_t i = 0; i < methodDef->parameters_count; i++)
    {
        const Il2CppType* paramType1 = resolveSig.params[i];
        const Il2CppType* paramType2 = methodDef->parameters[i];
        if (!IsMatchSigType(paramType2, paramType1, klassInstArgv, methodInstArgv))
        {
            return false;
        }
    }
    return true;
}

Il2CppMetadataMethodDefinitionHandle MemberResolve::ResolveMethodDefinition(const Il2CppType* type, const char* resolveMethodName,
                                                                            const MethodRefSig& resolveSig)
{
    Il2CppMetadataTypeHandle typeHandle = MetadataUtil::GetUnderlyingTypeHandle(type);
    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
    Il2CppMetadataGenericContainerHandle klassGenericContainHandle = MetadataUtil::GetGenericContainerFromIl2CppType(type);
    const char* typeName = interop::Il2CppApi::GetCStringFromIndex(typeDef->nameIndex);
    for (uint32_t i = 0; i < typeDef->method_count; i++)
    {
        MethodIndex encodedMethodIndex = typeDef->methodStart + i;
        Il2CppMetadataMethodDefinitionHandle methodHandle = interop::Il2CppApi::GetMethodHandleFromIndex(encodedMethodIndex);
        HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef, methodHandle);
        const char* methodName = interop::Il2CppApi::GetCStringFromIndex(methodDef->nameIndex);
        if (std::strcmp(resolveMethodName, methodName) == 0 && IsMatchMethodSig(*methodDef, resolveSig, klassGenericContainHandle))
        {
            return methodHandle;
        }
    }
    utils::ExceptionUtil::RaiseMethodNotFindException(type, resolveMethodName);
    return nullptr;
}

const MethodInfo* MemberResolve::GetMethodInfoFromMethodDef(const Il2CppType* type, Il2CppMetadataMethodDefinitionHandle methodHandle)
{
    switch (type->type)
    {
    case IL2CPP_TYPE_GENERICINST:
    {
        const MethodInfo* baseMethod = il2cpp::vm::GlobalMetadata::GetMethodInfoFromMethodHandle(methodHandle);
        return il2cpp::metadata::GenericMethod::GetMethod(baseMethod, MetadataUtil::GetGenericClassInst(type->data.generic_class), nullptr);
    }
    // case IL2CPP_TYPE_SZARRAY:
    // case IL2CPP_TYPE_ARRAY:
    // case IL2CPP_TYPE_PTR:
    // {
    //     Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
    //     il2cpp::vm::Class::SetupMethods(klass);
    //     void* iter = nullptr;
    //     for (const MethodInfo* cur = nullptr; (cur = il2cpp::vm::Class::GetMethods(klass, &iter)) != nullptr;)
    //     {
    //         if (!cur->is_inflated)
    //         {
    //             if (cur->methodMetadataHandle == methodHandle)
    //             {
    //                 return cur;
    //             }
    //         }
    //         else
    //         {
    //             if (cur->genericMethod->methodDefinition->methodMetadataHandle == methodHandle)
    //             {
    //                 return cur;
    //             }
    //         }
    //     }
    //     break;
    // }
    default:
    {
        return il2cpp::vm::GlobalMetadata::GetMethodInfoFromMethodHandle(methodHandle);
    }
    }
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef, methodHandle);
    utils::ExceptionUtil::RaiseMethodNotFindException(type, interop::Il2CppApi::GetCStringFromIndex(methodDef->nameIndex));
    return nullptr;
}

bool MemberResolve::ResolveField(const Il2CppType* type, const char* resolveFieldName, const Il2CppType* resolveFieldType, TypeFieldIndex& retFieldIndex)
{
    Il2CppMetadataTypeHandle typeHandle= MetadataUtil::GetUnderlyingTypeHandle(type);
    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
    Il2CppMetadataGenericContainerHandle klassGenericContainHandle = MetadataUtil::GetGenericContainerFromIl2CppType(type);
    // const Il2CppImage* image = interop::Il2CppApi::GetImageForTypeHandle(typeHandle);
    for (uint16_t i = 0; i < typeDef->field_count; i++)
    {
        FieldIndex fieldIndex = typeDef->fieldStart + i;
        HYBRIDCLR_DECODE_FIELD_DEFINITION_FROM_HANDLE(fieldDef, fieldIndex);
        const char* fieldName = interop::Il2CppApi::GetCStringFromIndex(fieldDef.nameIndex);
        const Il2CppType* fieldType = il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(fieldDef.typeIndex);
        if (std::strcmp(resolveFieldName, fieldName) == 0 && IsMatchSigType(fieldType, resolveFieldType, klassGenericContainHandle, nullptr))
        {
            retFieldIndex = i;
            return true;
        }
    }
    retFieldIndex = kFieldIndexInvalid;
    return false;
}

void MemberResolve::ResolveFieldThrow(const Il2CppType* type, const char* resolveFieldName, const Il2CppType* resolveFieldType, TypeFieldIndex& retFieldIndex)
{
    if (!ResolveField(type, resolveFieldName, resolveFieldType, retFieldIndex))
    {
        utils::ExceptionUtil::RaiseMissingFieldException(type, resolveFieldName);
    }
}


} // namespace metadata
} // namespace hybridclr
