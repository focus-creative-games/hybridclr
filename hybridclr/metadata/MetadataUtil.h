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
#include "vm/GenericClass.h"
#include "il2cpp-metadata.h"
#include "vm/GlobalMetadata.h"
#include "vm/MetadataCache.h"
#include "utils/HashUtils.h"
#include "metadata/GenericMetadata.h"

#include "../CommonDef.h"
#include "../metadata/MetadataIndex.h"

namespace hybridclr
{
namespace metadata
{

#define IMPLMAP_FLAG_NOT_MANGLE 0x1

#define IMPLMAP_FLAG_CHARSET_MASK 0x6
#define IMPLMAP_FLAG_CHARSET_NOT_SPECIFIED 0x0
#define IMPLMAP_FLAG_CHARSET_ANSI 0x2
#define IMPLMAP_FLAG_CHARSET_UNICODE 0x4
#define IMPLMAP_FLAG_CHARSET_AUTO 0x6

#define IMPLMAP_FLAG_SUPPORTS_LAST_ERROR 0x40

#define IMPLMAP_FLAG_CALLCONV_MASK 0x700
#define IMPLMAP_FLAG_CALLCONV_PLATFORMAPI 0x100
#define IMPLMAP_FLAG_CALLCONV_CDECL 0x200
#define IMPLMAP_FLAG_CALLCONV_STDCALL 0x300
#define IMPLMAP_FLAG_CALLCONV_THISCALL 0x400
#define IMPLMAP_FLAG_CALLCONV_FASTCALL 0x500

class MetadataUtil
{
  public:

    static bool IsInterpreterAssembly(const Il2CppAssembly* assembly)
    {
        return IsInterpreterImage(assembly->image);
    }

    static bool IsInterpreterImage(const Il2CppImage* image);
    static const Il2CppGenericInst* GetGenericClassInst(const Il2CppGenericClass* genericClass)
    {
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
        return il2cpp::vm::GenericClass::GetInstance(genericClass);
#else
        return genericClass->context.class_inst;
#endif
    }

    static bool IsInterpreterKlass(const Il2CppClass* klass);
    static bool IsInterpreterMethod(const MethodInfo* method);
    static bool IsInterpreterTypeHandle(Il2CppMetadataTypeHandle handle);
    static bool IsInterpreterMethodHandle(Il2CppMetadataMethodDefinitionHandle handle);
    static bool IsInterpreterGenericParameterHandle(Il2CppMetadataGenericParameterHandle handle);
    static bool IsInterpreterCustomAttributeHandle(Il2CppMetadataCustomAttributeHandle handle);

    static bool IsInterpreterType(const Il2CppTypeDefinition& typeDef)
    {
        return MetadataIndex::IsInterpreterIndex(typeDef.byvalTypeIndex);
    }

    static bool IsInterpreterType(const Il2CppTypeDefinition* typeDef)
    {
        return MetadataIndex::IsInterpreterIndex(typeDef->byvalTypeIndex);
    }

    static bool IsInterpreterMethod(const Il2CppMethodDefinition& method)
    {
        return MetadataIndex::IsInterpreterIndex(method.declaringType);
    }

    static bool IsMethodPointerImplementedByInterpreter(const MethodInfo* method)
    {
        return method->isMethodPointerImplementedByInterp;
    }

    //static bool IsVirtualMethodPointerImplementedByInterpreter(const MethodInfo* method)
    //{
    //    return method->isVirtualMethodPointerImplementedByInterp;
    //}

    static bool IsInstanceMethod(const MethodInfo* method)
    {
        return !(method->flags & METHOD_ATTRIBUTE_STATIC);
    }

    static bool IsInstanceMethod(const Il2CppMethodDefinition& method)
    {
        return !(method.flags & METHOD_ATTRIBUTE_STATIC);
    }

    static bool IsInstanceMethod(const Il2CppMethodDefinition* method)
    {
        return IsInstanceMethod(*method);
    }

    static bool IsStaticMethod(const MethodInfo* method)
    {
        return (method->flags & METHOD_ATTRIBUTE_STATIC);
    }

    static bool IsPrivateMethod(uint32_t flags)
    {
        return (flags & METHOD_ATTRIBUTE_MEMBER_ACCESS_MASK) == METHOD_ATTRIBUTE_PRIVATE;
    }

    static bool IsPublicMethod(uint32_t flags)
    {
        return (flags & METHOD_ATTRIBUTE_MEMBER_ACCESS_MASK) == METHOD_ATTRIBUTE_PUBLIC;
    }

    static bool IsGenericIns(const Il2CppType* type)
    {
        return type->type == IL2CPP_TYPE_GENERICINST;
    }

    static bool IsVirtualMethod(uint32_t flags)
    {
        return flags & METHOD_ATTRIBUTE_VIRTUAL;
    }

    static bool IsAbstractMethod(uint32_t flags)
    {
        return flags & METHOD_ATTRIBUTE_ABSTRACT;
    }

    static bool IsNewSlot(uint32_t flags)
    {
        return flags & METHOD_ATTRIBUTE_NEW_SLOT;
    }

    static bool IsSealed(uint32_t flags)
    {
        return flags & METHOD_ATTRIBUTE_FINAL;
    }

    static bool IsInterface(uint32_t flags)
    {
        return flags & TYPE_ATTRIBUTE_INTERFACE;
    }

    static bool IsPInvokeMethod(uint32_t flags)
    {
        return flags & METHOD_ATTRIBUTE_PINVOKE_IMPL;
    }

    static bool IsDllImportNoMangle(uint32_t mappingFlags)
    {
        return mappingFlags & IMPLMAP_FLAG_NOT_MANGLE;
    }

    static bool IsPrologHasThis(uint32_t flags)
    {
        return flags & 0x20;
    }

    static bool IsPrologExplicitThis(uint32_t flags)
    {
        return flags & 0x40;
    }

    static bool IsInstanceField(const Il2CppType* type)
    {
        return (type->attrs & FIELD_ATTRIBUTE_STATIC) == 0;
    }

    static Il2CppCharSet GetDllImportCharSet(uint32_t mappingFlags)
    {
        uint32_t charSet = mappingFlags & IMPLMAP_FLAG_CHARSET_MASK;
        switch (charSet)
        {
        case IMPLMAP_FLAG_CHARSET_NOT_SPECIFIED:
            return Il2CppCharSet::CHARSET_NOT_SPECIFIED;
        case IMPLMAP_FLAG_CHARSET_ANSI:
            return Il2CppCharSet::CHARSET_ANSI;
        case IMPLMAP_FLAG_CHARSET_UNICODE:
            return Il2CppCharSet::CHARSET_UNICODE;
        default:
            IL2CPP_ASSERT(false);
            return Il2CppCharSet::CHARSET_NOT_SPECIFIED;
        }
    }

    static Il2CppCallConvention GetDllImportCallConvention(uint32_t mappingFlags)
    {
        uint32_t callConv = mappingFlags & IMPLMAP_FLAG_CALLCONV_MASK;
        switch (callConv)
        {
        case IMPLMAP_FLAG_CALLCONV_PLATFORMAPI:
            return Il2CppCallConvention::IL2CPP_CALL_DEFAULT;
        case IMPLMAP_FLAG_CALLCONV_CDECL:
            return Il2CppCallConvention::IL2CPP_CALL_C;
        case IMPLMAP_FLAG_CALLCONV_STDCALL:
            return Il2CppCallConvention::IL2CPP_CALL_STDCALL;
        case IMPLMAP_FLAG_CALLCONV_THISCALL:
            return Il2CppCallConvention::IL2CPP_CALL_THISCALL;
        case IMPLMAP_FLAG_CALLCONV_FASTCALL:
            return Il2CppCallConvention::IL2CPP_CALL_FASTCALL;
        default:
            IL2CPP_ASSERT(false);
            return Il2CppCallConvention::IL2CPP_CALL_DEFAULT;
        }
    }

    static bool IsClassValueType(const Il2CppClass* klass)
    {
        return klass->byval_arg.valuetype;
    }

    static bool IsValueTypeIgnoreByRef(const Il2CppType* type);

    static bool IsValueType(const Il2CppTypeDefinition& typeDef);

    static bool IsValueType(const Il2CppTypeDefinition* typeDef)
    {
        return IsValueType(*typeDef);
    }

    static bool IsEnumType(const Il2CppTypeDefinition& typeDef);

    static bool IsEnumType(const Il2CppTypeDefinition* typeDef)
    {
        return IsEnumType(*typeDef);
    }

    static Il2CppMetadataTypeHandle GetUnderlyingTypeHandle(const Il2CppType* type)
    {
        if (IsGenericIns(type))
        {
            return type->data.generic_class->type->data.typeHandle;
        }
        else
        {
            return type->data.typeHandle;
        }
    }

    static uint32_t GetActualArgumentNum(const MethodInfo* method)
    {
        return (uint32_t)method->parameters_count + (!(method->flags & METHOD_ATTRIBUTE_STATIC));
    }

    static bool IsReturnVoidMethod(const MethodInfo* method)
    {
        return method->return_type->type == IL2CPP_TYPE_VOID;
    }

    static bool IsVoidType(const Il2CppType* type)
    {
        return type->type == IL2CPP_TYPE_VOID;
    }

    static const MethodInfo* GetUnderlyingMethodInfo(const MethodInfo* method)
    {
        // return !method->genericMethod || method->is_generic ? method : method->genericMethod->methodDefinition;
        return method->is_inflated ? method->genericMethod->methodDefinition : method;
    }

    static Il2CppMetadataMethodDefinitionHandle GetMethodDefinitionHandle(const MethodInfo* method)
    {
        const MethodInfo* underlyingMethod = GetUnderlyingMethodInfo(method);
        return underlyingMethod->methodMetadataHandle;
    }

    static bool IsChildTypeOfMulticastDelegate(const Il2CppClass* klass)
    {
        return klass->parent == il2cpp_defaults.multicastdelegate_class;
    }

    static int32_t GetActualParamCount(const MethodInfo* methodInfo)
    {
        return IsInstanceMethod(methodInfo) ? (methodInfo->parameters_count + 1) : methodInfo->parameters_count;
    }

    static int32_t GetFieldOffset(const FieldInfo* fieldInfo)
    {
        Il2CppClass* klass = fieldInfo->parent;
        return IsClassValueType(klass) ? (fieldInfo->offset - sizeof(Il2CppObject)) : fieldInfo->offset;
    }

    static int32_t GetThreadStaticFieldOffset(const FieldInfo* fieldInfo)
    {
        return il2cpp::vm::MetadataCache::GetThreadLocalStaticOffsetForField(const_cast<FieldInfo*>(fieldInfo));
    }

    static const Il2CppType* GetEnumElementIl2CppTypeFromTypeHandle(Il2CppMetadataTypeHandle typeHandle);
    static const Il2CppType* GetParentIl2CppTypeFromTypeHandle(Il2CppMetadataTypeHandle typeHandle);

    static bool CanAotGenericImplementAsInterpreterMethod(const MethodInfo* method);

    
    static const Il2CppType* TryInflateIfNeed(const Il2CppType* selfType, const Il2CppGenericContext* genericContext, bool inflateMethodVars);
    static const Il2CppType* TryInflateIfNeed(const Il2CppType* containerType, const Il2CppType* selfType);

    static bool IsTypeSameByTypeIndex(TypeIndex t1, TypeIndex t2);

    static bool IsTypeEqual(const Il2CppType* t1, const Il2CppType* t2);

    static bool IsTypeGenericCompatible(const Il2CppType* t1, const Il2CppType* t2);

    

    static const Il2CppGenericInst* TryInflateGenericInst(const Il2CppGenericInst* inst, const Il2CppGenericContext* genericContext);

    static bool HasNotInstantiatedGenericType(const Il2CppType* type);
    static bool HasNotInstantiatedGenericType(const Il2CppGenericInst* inst);

    static int32_t GetTypeValueSize(const Il2CppType* type);

    static int32_t GetTypeValueSize(const Il2CppClass* klass)
    {
        if (IsClassValueType(klass))
        {
            return il2cpp::vm::Class::GetValueSize((Il2CppClass*)klass, nullptr);
        }
        else
        {
            return sizeof(Il2CppObject*);
        }
    }

    static const Il2CppType* GetIl2CppTypeFromTypeHandle(Il2CppMetadataTypeHandle typeHandle);
    
    static Il2CppMetadataGenericContainerHandle GetGenericContainerFromIl2CppType(const Il2CppType* type);

    static Il2CppMetadataGenericContainerHandle GetGenericContainer(const MethodInfo* methodDef)
    {
        return methodDef->is_inflated ? methodDef->genericMethod->methodDefinition->genericContainerHandle : methodDef->genericContainerHandle;
    }
};

class Il2CppTypeHashShallow
{
  public:
    size_t operator()(const Il2CppType* t1) const
    {
        size_t h = (size_t)t1->data.dummy;
        h = il2cpp::utils::HashUtils::Combine(h, t1->attrs);
        h = il2cpp::utils::HashUtils::Combine(h, (size_t)t1->type);
        h = il2cpp::utils::HashUtils::Combine(h, t1->byref);
        h = il2cpp::utils::HashUtils::Combine(h, t1->pinned);
        h = il2cpp::utils::HashUtils::Combine(h, t1->valuetype);
        return h;
    }
};

class Il2CppTypeEqualityComparerShallow
{
  public:
    bool operator()(const Il2CppType* t1, const Il2CppType* t2) const
    {
        return (t1->data.dummy == t2->data.dummy) && t1->type == t2->type && t1->attrs == t2->attrs && t1->byref == t2->byref && t1->pinned == t2->pinned &&
               t1->valuetype == t2->valuetype;
    }
};

} // namespace metadata
} // namespace hybridclr
