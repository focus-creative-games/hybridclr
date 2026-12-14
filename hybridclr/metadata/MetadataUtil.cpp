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

#include "MetadataUtil.h"

#include "il2cpp-api-types.h"
#include "vm/GlobalMetadata.h"

#include "../interop/Il2CppApi.h"
#include "../interop/MetadataCompat.h"
#include "../utils/ExceptionUtil.h"
#include "MetadataPool.h"
#include "AOTHomologousImage.h"
#include "vm/GlobalMetadataFileInternals.h"

namespace hybridclr
{
namespace metadata
{

bool MetadataUtil::IsInterpreterImage(const Il2CppImage* image)
{
    return image->isInterpreterImage;
}

bool MetadataUtil::IsInterpreterKlass(const Il2CppClass* klass)
{
    return klass->rank == 0 && IsInterpreterImage(klass->image);
}

bool MetadataUtil::IsInterpreterMethod(const MethodInfo* method)
{
    return IsInterpreterKlass(method->klass);
}

bool MetadataUtil::IsInterpreterTypeHandle(Il2CppMetadataTypeHandle handle)
{
#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
    return !interop::Il2CppApi::IsAOTMetadata(handle);
#else
    const Il2CppTypeDefinition* typeDefinition = (const Il2CppTypeDefinition*)handle;
    return MetadataIndex::IsInterpreterIndex(typeDefinition->byvalTypeIndex);
#endif
}

bool MetadataUtil::IsInterpreterMethodHandle(Il2CppMetadataMethodDefinitionHandle handle)
{
#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
    return !interop::Il2CppApi::IsAOTMetadata(handle);
#else
    const Il2CppMethodDefinition* methodDefinition = (const Il2CppMethodDefinition*)handle;
    return MetadataIndex::IsInterpreterIndex(methodDefinition->declaringType);
#endif
}

bool MetadataUtil::IsInterpreterGenericParameterHandle(Il2CppMetadataGenericParameterHandle handle)
{
#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
    return !interop::Il2CppApi::IsAOTMetadata((void*)handle);
#else
    const Il2CppGenericParameter* genericParameter = (const Il2CppGenericParameter*)handle;
    return metadata::MetadataIndex::IsInterpreterIndex(genericParameter->ownerIndex);
#endif
}

bool MetadataUtil::IsInterpreterCustomAttributeHandle(Il2CppMetadataCustomAttributeHandle handle)
{
#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
    return !interop::Il2CppApi::IsAOTMetadata((void*)handle);
#else
    const Il2CppCustomAttributeDataRange* customAttribute = (const Il2CppCustomAttributeDataRange*)handle;
    return metadata::MetadataIndex::IsInterpreterIndex(customAttribute->startOffset);
#endif
}

bool MetadataUtil::IsValueTypeIgnoreByRef(const Il2CppType* type)
{
    switch (type->type)
    {
    case IL2CPP_TYPE_BOOLEAN:
    case IL2CPP_TYPE_I1:
    case IL2CPP_TYPE_U1:
    case IL2CPP_TYPE_CHAR:
    case IL2CPP_TYPE_I2:
    case IL2CPP_TYPE_U2:
    case IL2CPP_TYPE_I4:
    case IL2CPP_TYPE_U4:
    case IL2CPP_TYPE_R4:
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
    case IL2CPP_TYPE_R8:
    case IL2CPP_TYPE_I:
    case IL2CPP_TYPE_U:
    case IL2CPP_TYPE_TYPEDBYREF:
    case IL2CPP_TYPE_VALUETYPE:
        return true;
    case IL2CPP_TYPE_GENERICINST:
        return type->data.generic_class->type->type == IL2CPP_TYPE_VALUETYPE;
    default:
        return false;
    }
}

int32_t MetadataUtil::GetTypeValueSize(const Il2CppType* type)
{
    if (type->byref)
    {
        return PTR_SIZE;
    }
    switch (type->type)
    {
    case IL2CPP_TYPE_BOOLEAN:
    case IL2CPP_TYPE_I1:
    case IL2CPP_TYPE_U1:
        return 1;
    case IL2CPP_TYPE_CHAR:
    case IL2CPP_TYPE_I2:
    case IL2CPP_TYPE_U2:
        return 2;
    case IL2CPP_TYPE_I4:
    case IL2CPP_TYPE_U4:
    case IL2CPP_TYPE_R4:
        return 4;
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
    case IL2CPP_TYPE_R8:
        return 8;
    case IL2CPP_TYPE_I:
    case IL2CPP_TYPE_U:
    case IL2CPP_TYPE_FNPTR:
    case IL2CPP_TYPE_PTR:
    case IL2CPP_TYPE_BYREF:
    case IL2CPP_TYPE_STRING:
    case IL2CPP_TYPE_ARRAY:
    case IL2CPP_TYPE_SZARRAY:
    case IL2CPP_TYPE_OBJECT:
        return PTR_SIZE;
    case IL2CPP_TYPE_TYPEDBYREF:
        return sizeof(Il2CppTypedRef);
    case IL2CPP_TYPE_CLASS:
    {
        IL2CPP_ASSERT(!MetadataUtil::IsClassValueType(il2cpp::vm::Class::FromIl2CppType(type)));
        return PTR_SIZE;
    }
    case IL2CPP_TYPE_VALUETYPE:
    {
        Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
        IL2CPP_ASSERT(MetadataUtil::IsClassValueType(klass));
        return il2cpp::vm::Class::GetValueSize(klass, nullptr);
    }
    case IL2CPP_TYPE_GENERICINST:
    {
        Il2CppGenericClass* genericClass = type->data.generic_class;
        if (genericClass->type->type == IL2CPP_TYPE_CLASS)
        {
            IL2CPP_ASSERT(!MetadataUtil::IsClassValueType(il2cpp::vm::Class::FromIl2CppType(type)));
            return PTR_SIZE;
        }
        else
        {
            Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
            IL2CPP_ASSERT(MetadataUtil::IsClassValueType(klass));
            return il2cpp::vm::Class::GetValueSize(klass, nullptr);
        }
    }
    default:
    {
        TEMP_FORMAT(errMsg, "GetTypeValueSize unknown type:%d", (int)type->type);
        utils::ExceptionUtil::RaiseExecutionEngineException(errMsg);
        return -1;
    }
    }
}

bool MetadataUtil::IsValueType(const Il2CppTypeDefinition& typeDef)
{
    return typeDef.bitfield & (1 << (interop::kBitIsValueType - 1));
}

bool MetadataUtil::IsEnumType(const Il2CppTypeDefinition& typeDef)
{
    return (typeDef.bitfield >> (interop::kBitIsEnum - 1)) & 0x1;
}

const Il2CppType* MetadataUtil::GetEnumElementIl2CppTypeFromTypeHandle(Il2CppMetadataTypeHandle typeHandle)
{
#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
    if (IsInterpreterTypeHandle(typeHandle))
    {
        const Il2CppTypeDefinition* typeDef = interop::MetadataCompat::GetInterpreterTypeDefinitionFromTypeHandle(typeHandle);
        IL2CPP_ASSERT(IsEnumType(typeDef));
        return il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(typeDef->parentIndex);
    }
    else
    {
        HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
        IL2CPP_ASSERT(MetadataUtil::IsEnumType(typeDef));
        return il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(typeDef->parentIndex);
    }
#else
    const Il2CppTypeDefinition* typeDef = (const Il2CppTypeDefinition*)typeHandle;
    return il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(typeDef->elementTypeIndex);
#endif
}

const Il2CppType* MetadataUtil::GetParentIl2CppTypeFromTypeHandle(Il2CppMetadataTypeHandle typeHandle)
{
#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
    if (IsInterpreterTypeHandle(typeHandle))
    {
        const Il2CppTypeDefinition* typeDef = interop::MetadataCompat::GetInterpreterTypeDefinitionFromTypeHandle(typeHandle);
        if (!IsEnumType(*typeDef))
        {
            return il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(typeDef->parentIndex);
        }
        else
        {
            return &il2cpp_defaults.enum_class->byval_arg;
        }
    }
    else
    {
        HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
        if (!MetadataUtil::IsEnumType(typeDef))
        {
            return il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(typeDef->parentIndex);
        }
        else
        {
            return &il2cpp_defaults.enum_class->byval_arg;
        }
    }
#else
    const Il2CppTypeDefinition* typeDef = (const Il2CppTypeDefinition*)typeHandle;
    return il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(typeDef->parentIndex);
#endif
}

bool MetadataUtil::IsTypeSameByTypeIndex(TypeIndex t1, TypeIndex t2)
{
    const Il2CppType* srcParamType = il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(t1);
    IL2CPP_ASSERT(srcParamType);
    const Il2CppType* dstParamType = il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(t2);
    IL2CPP_ASSERT(dstParamType);
    return il2cpp::metadata::Il2CppTypeEqualityComparer::AreEqual(srcParamType, dstParamType);
}

bool MetadataUtil::IsTypeEqual(const Il2CppType* t1, const Il2CppType* t2)
{
    return il2cpp::metadata::Il2CppTypeEqualityComparer::AreEqual(t1, t2);
}

bool MetadataUtil::IsTypeGenericCompatible(const Il2CppType* typeTo, const Il2CppType* typeFrom)
{
    if (typeTo->type != typeFrom->type)
    {
        return false;
    }
    switch (typeTo->type)
    {
    case IL2CPP_TYPE_VALUETYPE:
    {
        Il2CppClass* klass1 = il2cpp::vm::Class::FromIl2CppType(typeTo);
        Il2CppClass* klass2 = il2cpp::vm::Class::FromIl2CppType(typeFrom);
        return klass1->instance_size == klass2->instance_size;
    }
    case IL2CPP_TYPE_CLASS:
    {
        Il2CppClass* klass1 = il2cpp::vm::Class::FromIl2CppType(typeTo);
        Il2CppClass* klass2 = il2cpp::vm::Class::FromIl2CppType(typeFrom);
        return il2cpp::vm::Class::IsAssignableFrom(klass1, klass2);
    }
    case IL2CPP_TYPE_GENERICINST:
    {
        Il2CppClass* klass1 = il2cpp::vm::Class::FromIl2CppType(typeTo);
        Il2CppClass* klass2 = il2cpp::vm::Class::FromIl2CppType(typeFrom);
        if (IsClassValueType(klass1) != IsClassValueType(klass2))
        {
            return false;
        }
        if (IsClassValueType(klass1))
        {
            return klass1->instance_size == klass2->instance_size;
        }
        else
        {
            return il2cpp::vm::Class::IsAssignableFrom(klass1, klass2);
        }
        break;
    }
    default:
        return true;
    }
    return true;
}

const Il2CppType* MetadataUtil::TryInflateIfNeed(const Il2CppType* selfType, const Il2CppGenericContext* genericContext, bool inflateMethodVars)
{
    // FIXME mEMORY LEAK
    return genericContext ? il2cpp::metadata::GenericMetadata::InflateIfNeeded(selfType, genericContext, inflateMethodVars) : selfType;
}

const Il2CppType* MetadataUtil::TryInflateIfNeed(const Il2CppType* containerType, const Il2CppType* selfType)
{
    if (MetadataUtil::IsGenericIns(containerType) /* && IsGenericIns(selfType)*/)
    {
        // TOTO memory leak
        Il2CppGenericContext gc = { GetGenericClassInst(containerType->data.generic_class), nullptr };
        return il2cpp::metadata::GenericMetadata::InflateIfNeeded(selfType, &gc, true);
    }
    else
    {
        return selfType;
    }
}

const Il2CppGenericInst* MetadataUtil::TryInflateGenericInst(const Il2CppGenericInst* inst, const Il2CppGenericContext* genericContext)
{
    IL2CPP_ASSERT(inst->type_argc > 0);
    const Il2CppType** argv = (const Il2CppType**)alloca(sizeof(Il2CppType*) * inst->type_argc);
    for (uint32_t i = 0; i < inst->type_argc; i++)
    {
        argv[i] = MetadataUtil::TryInflateIfNeed(inst->type_argv[i], genericContext, true);
    }
    return il2cpp::vm::MetadataCache::GetGenericInst(argv, inst->type_argc);
}

bool MetadataUtil::HasNotInstantiatedGenericType(const Il2CppGenericInst* inst)
{
    if (inst == nullptr)
    {
        return false;
    }
    for (uint32_t i = 0; i < inst->type_argc; i++)
    {
        if (HasNotInstantiatedGenericType(inst->type_argv[i]))
        {
            return true;
        }
    }
    return false;
}

bool MetadataUtil::HasNotInstantiatedGenericType(const Il2CppType* type)
{
    switch (type->type)
    {
    case IL2CPP_TYPE_FNPTR:
        return true;
    case IL2CPP_TYPE_PTR:
    case IL2CPP_TYPE_SZARRAY:
        return HasNotInstantiatedGenericType(type->data.type);
    case IL2CPP_TYPE_ARRAY:
        return HasNotInstantiatedGenericType(type->data.array->etype);
    case IL2CPP_TYPE_CLASS:
    case IL2CPP_TYPE_VALUETYPE:
    {
        HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDefinition, type->data.typeHandle);
        return typeDefinition->genericContainerIndex != kGenericContainerIndexInvalid;
    }
    case IL2CPP_TYPE_GENERICINST:
    {
        Il2CppGenericClass* genericClass = type->data.generic_class;
        return HasNotInstantiatedGenericType(GetGenericClassInst(genericClass));
    }
    case IL2CPP_TYPE_VAR:
    case IL2CPP_TYPE_MVAR:
    {
        return true;
    }
    default:
        return false;
    }
}

const Il2CppType* MetadataUtil::GetIl2CppTypeFromTypeHandle(Il2CppMetadataTypeHandle typeHandle)
{
    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
    Il2CppType type = {};
    bool isValueType = MetadataUtil::IsValueType(typeDef);
    type.type = isValueType ? IL2CPP_TYPE_VALUETYPE : IL2CPP_TYPE_CLASS;
    type.data.typeHandle = typeHandle;
    type.valuetype = isValueType;
    return MetadataPool::GetPooledIl2CppType(type);
}

Il2CppMetadataGenericContainerHandle MetadataUtil::GetGenericContainerFromIl2CppType(const Il2CppType* type)
{
    const Il2CppType* baseType;
    switch (type->type)
    {
    case IL2CPP_TYPE_GENERICINST:
    {
        baseType = type->data.generic_class->type;
        break;
    }
    case IL2CPP_TYPE_VALUETYPE:
    case IL2CPP_TYPE_CLASS:
    {
        baseType = type;
        break;
    }
    default:
    {
        return nullptr;
    }
    }

    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, baseType->data.typeHandle);
    return interop::Il2CppApi::GetGenericContainerHandleFromIndex(typeDef->genericContainerIndex);
}

bool MetadataUtil::CanAotGenericImplementAsInterpreterMethod(const MethodInfo* method)
{
     Il2CppClass* klass = method->klass;
     Il2CppClass* parent = klass->parent;
     if (parent != il2cpp_defaults.multicastdelegate_class && parent != il2cpp_defaults.delegate_class)
     {
         return AOTHomologousImage::FindImageByAssembly(klass->image->assembly);
     }
     else
     {
         return strcmp(method->name, "Invoke") == 0;
     }
}

} // namespace metadata
} // namespace hybridclr
