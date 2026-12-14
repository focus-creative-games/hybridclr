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

#include "Il2CppApi.h"
#include "gc/gc_wrapper.h"

#include "metadata/GenericMethod.h"
#include "vm/GlobalMetadata.h"
#include "vm/GlobalMetadataFileInternals.h"
#include "vm/Type.h"
#include "vm/Exception.h"
#include "vm/Reflection.h"
#include "utils/StringUtils.h"
#include "../metadata/Image.h"
#include "vm/Runtime.h"
#include "vm/Method.h"
#include "icalls/mscorlib/System/RuntimeTypeHandle.h"
#include "icalls/mscorlib/System/RuntimeType.h"
#include "icalls/mscorlib/System/Type.h"

#include "HybridClrApi.h"
#include "../metadata/MetadataUtil.h"

namespace il2cpp
{
namespace icalls
{
namespace mscorlib
{
namespace System
{
Il2CppObject* Public_CreateCustomAttributeData(const Il2CppAssembly* assembly, const il2cpp::metadata::LazyCustomAttributeData& data);
std::string Public_getFullName(Il2CppReflectionRuntimeType* _type, bool full_name, bool assembly_qualified);
} // namespace System
} // namespace mscorlib
} // namespace icalls

namespace vm
{
Il2CppException* Public_GetStackOverflowException(const char* msg);
Il2CppException* Public_GetBadImageFormatException(const char* msg);
Il2CppException* Public_GetMissingFieldException(const char* msg);

void Public_GetAllAssemblies(il2cpp::vm::AssemblyVector& assemblies);
Il2CppAssembly* Public_FindAssemblyByName(const char* assemblyName);
void Public_InvalidateAssemblyList();

Il2CppMetadataTypeHandle Public_TypeHandleFromName(const Il2CppImage* image, const char* namespaze, const char* name);
bool Public_MetadataContains(const void* metaPtr);
void Public_RegisterInterpreterAssembly(const Il2CppAssembly* assembly);

} // namespace vm

namespace metadata
{
Il2CppMethodPointer Public_GetAnUnresolvedCallStubWasNotFound();

Il2CppMethodPointer Public_GetAnUnresolvedCallStubWasNotFoundValueType();
} // namespace metadata
} // namespace il2cpp

// GlobalMetadata.cpp
bool Public_IsAOTMetadata(const void* data);
Il2CppMetadataImageHandle Public_CreateImageHandle(const Il2CppImage* image, TypeDefinitionIndex typeStart, TypeDefinitionIndex exportedTypeStart,
                                                   CustomAttributeIndex customAttributeStart, MethodIndex entryPointIndex);
MethodIndex Public_GetMethodIndexFromMethodHandle(Il2CppMetadataMethodDefinitionHandle handle);
Il2CppMetadataMethodDefinitionHandle Public_GetMethodDefinitionHandleFromIndex(MethodIndex index);

#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
Il2CppMethodDefinition Public_GetMethodDefinitionFromIndex(MethodIndex index);
Il2CppMethodDefinition Public_GetMethodDefinitionFromHandle(Il2CppMetadataMethodDefinitionHandle handle);
Il2CppFieldDefinition Public_GetFieldDefinitionFromIndex(FieldIndex encodedIndex);
Il2CppParameterDefinition Public_GetParameterDefinitionFromIndex(const Il2CppImage* image, const ParameterIndex index);
#else

const Il2CppParameterDefinition& Public_GetParameterDefinitionFromIndex(const Il2CppImage* image, const ParameterIndex index);
const Il2CppFieldDefinition& Public_GetFieldDefinitionFromIndex(FieldIndex index);
#endif
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
Il2CppGenericContainer Public_GetGenericContainerFromHandle(Il2CppMetadataGenericContainerHandle handle);
Il2CppMetadataMethodInfo Public_GetAOTMethodInfo(const Il2CppImage* image, Il2CppMetadataTypeHandle typeHandle, TypeMethodIndex index);
Il2CppMetadataFieldInfo Public_GetAOTFieldInfo(const Il2CppImage* image, FieldIndex index);
Il2CppParameterDefinition Public_GetAOTParameterDefinition(const Il2CppMethodDefinition& method, ParameterIndex index);
#else
const Il2CppGenericContainer& Public_GetGenericContainerFromIndex(GenericContainerIndex index);
#endif

const char* Public_GetStringFromIndex(StringIndex index);
TypeDefinitionIndex Public_GetTypeDefinitionIndexFromTypeHandle(Il2CppMetadataTypeHandle handle);
Il2CppClass* Public_CreateTypeInfoFromTypeDefinitionIndex(TypeDefinitionIndex index);
Il2CppInterfaceOffsetInfo Public_GetInterfaceOffsetInfo(Il2CppMetadataTypeHandle typeHandle, const TypeInterfaceOffsetIndex index);
const MethodInfo* Public_GetMethodInfoFromVTableSlot(Il2CppMetadataTypeHandle typeHandle, int32_t vTableSlot);
Il2CppTypeDefinition Public_GetTypeDefinitionFromTypeHandle(Il2CppMetadataTypeHandle handle);
const Il2CppType* Public_GetInterfaceFromOffset(Il2CppMetadataTypeHandle typeHandle, TypeInterfaceIndex offset);
Il2CppMetadataGenericContainerHandle Public_GetGenericContainerHandleFromIndex(GenericContainerIndex index);
Il2CppGenericParameter Public_GetGenericParameterFromHandle(Il2CppMetadataGenericParameterHandle handle);

namespace hybridclr
{
namespace interop
{

#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
bool Il2CppApi::IsAOTMetadata(const void* data)
{
    return Public_IsAOTMetadata(data);
}
#endif

Il2CppObject* Il2CppApi::CreateCustomAttributeData(const Il2CppAssembly* assembly, const il2cpp::metadata::LazyCustomAttributeData& data)
{
    return il2cpp::icalls::mscorlib::System::Public_CreateCustomAttributeData(assembly, data);
}

void Il2CppApi::GetAllAssemblies(il2cpp::vm::AssemblyVector& assemblies)
{
    il2cpp::vm::Public_GetAllAssemblies(assemblies);
}

Il2CppAssembly* Il2CppApi::FindAssemblyByName(const char* assemblyName)
{
    return il2cpp::vm::Public_FindAssemblyByName(assemblyName);
}

void Il2CppApi::InvalidateAssemblyList()
{
    il2cpp::vm::Public_InvalidateAssemblyList();
}

Il2CppMetadataImageHandle Il2CppApi::CreateImageHandle(const Il2CppImage* image, TypeDefinitionIndex typeStart, TypeDefinitionIndex exportedTypeStart,
                                                       CustomAttributeIndex customAttributeStart, MethodIndex entryPointIndex)
{
    return Public_CreateImageHandle(image, typeStart, exportedTypeStart, customAttributeStart, entryPointIndex);
}

Il2CppMetadataTypeHandle Il2CppApi::GetTypeHandleFromIndex(TypeDefinitionIndex encodedIndex)
{
    return il2cpp::vm::GlobalMetadata::GetTypeHandleFromIndex(encodedIndex);
}

TypeDefinitionIndex Il2CppApi::GetTypeDefinitionIndexFromTypeHandle(Il2CppMetadataTypeHandle handle)
{
    return Public_GetTypeDefinitionIndexFromTypeHandle(handle);
}

Il2CppClass* Il2CppApi::CreateTypeInfoFromTypeDefinitionIndex(TypeDefinitionIndex index)
{
    return Public_CreateTypeInfoFromTypeDefinitionIndex(index);
}

Il2CppMetadataMethodDefinitionHandle Il2CppApi::GetMethodHandleFromIndex(MethodIndex index)
{
    return Public_GetMethodDefinitionHandleFromIndex(index);
}

#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
Il2CppMetadataMethodInfo Il2CppApi::GetAOTMethodInfo(const Il2CppImage* image, Il2CppMetadataTypeHandle typeHandle, TypeMethodIndex index)
{
    return Public_GetAOTMethodInfo(image, typeHandle, index);
}

Il2CppMetadataFieldInfo Il2CppApi::GetAOTFieldInfo(const Il2CppImage* image, FieldIndex index)
{
    return Public_GetAOTFieldInfo(image, index);
}
#endif

#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
Il2CppTypeDefinition Il2CppApi::GetTypeDefinitionFromTypeHandle(Il2CppMetadataTypeHandle handle)
{
    return Public_GetTypeDefinitionFromTypeHandle(handle);
}

Il2CppMethodDefinition Il2CppApi::GetMethodDefinitionFromHandle(Il2CppMetadataMethodDefinitionHandle handle)
{
    return Public_GetMethodDefinitionFromHandle(handle);
}

Il2CppFieldDefinition Il2CppApi::GetFieldDefinitionFromIndex(FieldIndex encodedIndex)
{
    return Public_GetFieldDefinitionFromIndex(encodedIndex);
}

Il2CppParameterDefinition Il2CppApi::GetParameterDefinitionFromIndex(Il2CppMetadataMethodDefinitionHandle methodHandle, const ParameterIndex indexInMethod)
{
    if (HybridClrApi::IsInterpreterMethodHandle(methodHandle))
    {
        return *hybridclr::interop::HybridClrApi::GetParameterDefinitionFromIndex(methodHandle, indexInMethod);
    }
    else
    {
        const Il2CppMethodDefinition& methodDef = GetMethodDefinitionFromHandle(methodHandle);
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
        return Public_GetAOTParameterDefinition(methodDef, indexInMethod);
#else
        return Public_GetParameterDefinitionFromIndex(nullptr, methodDef.parameterStart + indexInMethod);
#endif
    }
}

Il2CppParameterDefinition Il2CppApi::GetParameterDefinitionFromIndex(const Il2CppMethodDefinition& methodDef, const ParameterIndex indexInMethod)
{
    if (HybridClrApi::IsInterpreterIndex(methodDef.declaringType))
    {
        const Il2CppImage* image = HybridClrApi::GetImageForTypeDefinitionIndex(methodDef.declaringType);
        return *HybridClrApi::GetParameterDefinitionFromIndex(image, methodDef.parameterStart + indexInMethod);
    }
    else
    {
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
        return Public_GetAOTParameterDefinition(methodDef, indexInMethod);
#else
        return Public_GetParameterDefinitionFromIndex(nullptr, methodDef.parameterStart + indexInMethod);
#endif
    }
}
#else
const Il2CppTypeDefinition& Il2CppApi::GetTypeDefinitionFromTypeHandle(Il2CppMetadataTypeHandle handle)
{
    return *(const Il2CppTypeDefinition*)handle;
}

const Il2CppMethodDefinition& Il2CppApi::GetMethodDefinitionFromHandle(Il2CppMetadataMethodDefinitionHandle handle)
{
    return *(const Il2CppMethodDefinition*)handle;
}

const Il2CppFieldDefinition& Il2CppApi::GetFieldDefinitionFromIndex(FieldIndex encodedIndex)
{
    return Public_GetFieldDefinitionFromIndex(encodedIndex);
}

const Il2CppParameterDefinition& Il2CppApi::GetParameterDefinitionFromIndex(Il2CppMetadataMethodDefinitionHandle methodHandle,
                                                                            const ParameterIndex indexInMethod)
{
    if (HybridClrApi::IsInterpreterMethodHandle(methodHandle))
    {
        return *hybridclr::interop::HybridClrApi::GetParameterDefinitionFromIndex(methodHandle, indexInMethod);
    }
    else
    {
        const Il2CppMethodDefinition& methodDef = GetMethodDefinitionFromHandle(methodHandle);
        return Public_GetParameterDefinitionFromIndex(nullptr, methodDef.parameterStart + indexInMethod);
    }
}

const Il2CppParameterDefinition& Il2CppApi::GetParameterDefinitionFromIndex(const Il2CppMethodDefinition& methodDef, const ParameterIndex indexInMethod)
{
    if (HybridClrApi::IsInterpreterIndex(methodDef.declaringType))
    {
        const Il2CppImage* image = HybridClrApi::GetImageForTypeDefinitionIndex(methodDef.declaringType);
        return *HybridClrApi::GetParameterDefinitionFromIndex(image, methodDef.parameterStart + indexInMethod);
    }
    else
    {
        return Public_GetParameterDefinitionFromIndex(nullptr, methodDef.parameterStart + indexInMethod);
    }
}
#endif

Il2CppMetadataGenericContainerHandle Il2CppApi::GetGenericContainerHandleFromIndex(GenericContainerIndex encodedIndex)
{
    return Public_GetGenericContainerHandleFromIndex(encodedIndex);
}

#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
Il2CppGenericContainer Il2CppApi::GetGenericContainerFromIndex(GenericContainerIndex encodedIndex)
{
    return GetGenericContainerFromHandle(GetGenericContainerHandleFromIndex(encodedIndex));
}

Il2CppGenericContainer Il2CppApi::GetGenericContainerFromHandle(Il2CppMetadataGenericContainerHandle handle)
{
    return Public_GetGenericContainerFromHandle(handle);
}
#else
const Il2CppGenericContainer& Il2CppApi::GetGenericContainerFromIndex(GenericContainerIndex encodedIndex)
{
    return Public_GetGenericContainerFromIndex(encodedIndex);
}
#endif

Il2CppGenericParameter Il2CppApi::GetGenericParameterFromHandle(Il2CppMetadataGenericParameterHandle handle)
{
#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
    return Public_GetGenericParameterFromHandle(handle);
#else
    return *(const Il2CppGenericParameter*)handle;
#endif
}

Il2CppException* Il2CppApi::GetStackOverflowException(const char* msg)
{
    return il2cpp::vm::Public_GetStackOverflowException(msg);
}

Il2CppException* Il2CppApi::GetBadImageFormatException(const char* msg)
{
    return il2cpp::vm::Public_GetBadImageFormatException(msg);
}

Il2CppException* Il2CppApi::GetMissingFieldException(const char* msg)
{
    return il2cpp::vm::Public_GetMissingFieldException(msg);
}

MethodIndex Il2CppApi::GetMethodIndexFromMethodHandle(Il2CppMetadataMethodDefinitionHandle handle)
{
    return Public_GetMethodIndexFromMethodHandle(handle);
}

const Il2CppType* Il2CppApi::GetInterfaceFromOffset(Il2CppMetadataTypeHandle typeHandle, const TypeInterfaceIndex offset)
{
    return Public_GetInterfaceFromOffset(typeHandle, offset);
}

Il2CppInterfaceOffsetInfo Il2CppApi::GetInterfaceOffsetInfo(Il2CppMetadataTypeHandle typeHandle, const TypeInterfaceOffsetIndex index)
{
    return Public_GetInterfaceOffsetInfo(typeHandle, index);
}

const MethodInfo* Il2CppApi::GetMethodInfoFromVTableSlot(Il2CppMetadataTypeHandle typeHandle, int32_t vTableSlot)
{
    const MethodInfo* method = Public_GetMethodInfoFromVTableSlot(typeHandle, vTableSlot);
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
    // IL2CPP uses placeholder methods for missing or ambiguous vtable entries.
    // They have no declaring type or method definition in the metadata.
    if (method == il2cpp::vm::Method::GetEntryPointNotFoundMethodInfo() ||
        method == il2cpp::vm::Method::GetStaticEntryPointNotFoundMethodInfo() ||
        method == il2cpp::vm::Method::GetAmbiguousMethodInfo() ||
        method == il2cpp::vm::Method::GetStaticAmbiguousMethodInfo())
        return nullptr;
#endif
    return method;
}

PackingSize Il2CppApi::ConvertPackingSizeToEnum(uint8_t packingSize)
{
    switch (packingSize)
    {
    case 0:
        return PackingSize::Zero;
    case 1:
        return PackingSize::One;
    case 2:
        return PackingSize::Two;
    case 4:
        return PackingSize::Four;
    case 8:
        return PackingSize::Eight;
    case 16:
        return PackingSize::Sixteen;
    case 32:
        return PackingSize::ThirtyTwo;
    case 64:
        return PackingSize::SixtyFour;
    case 128:
        return PackingSize::OneHundredTwentyEight;
    default:
        Assert(0 && "Invalid packing size!");
        return PackingSize::Zero;
    }
}

Il2CppMetadataTypeHandle Il2CppApi::TypeHandleFromName(const Il2CppImage* image, const char* namespaze, const char* name)
{
    return il2cpp::vm::Public_TypeHandleFromName(image, namespaze, name);
}

bool Il2CppApi::MetadataContains(const void* metaPtr)
{
    return il2cpp::vm::Public_MetadataContains(metaPtr);
}

void Il2CppApi::RegisterInterpreterAssembly(const Il2CppAssembly* assembly)
{
    il2cpp::vm::Public_RegisterInterpreterAssembly(assembly);
}

static void ResolveStrippedNetStandardAssemblyNames(il2cpp::vm::TypeNameParseInfo& info)
{
    if (info.assembly_name().name == "netstandard")
    {
        if (Il2CppClass* klass = metadata::Image::FindNetStandardExportedType(info.ns().c_str(), info.name().c_str()))
        {
            il2cpp::vm::TypeNameParseInfo::AssemblyName assemblyName;
            assemblyName.name = klass->image->nameNoExt;
            info.SetAssemblyName(assemblyName);
        }
    }
    // The parser owns this mutable tree, but exposes its children as const.
    for (const auto& argument : info.type_arguments())
        ResolveStrippedNetStandardAssemblyNames(const_cast<il2cpp::vm::TypeNameParseInfo&>(argument));
}

Il2CppReflectionType* Il2CppApi::GetReflectionTypeFromName(Il2CppString* name)
{
    const std::string typeName = il2cpp::utils::StringUtils::Utf16ToUtf8(il2cpp::utils::StringUtils::GetChars(name));
    il2cpp::vm::TypeNameParseInfo info;
    il2cpp::vm::TypeNameParser parser(typeName, info, false);
    if (!parser.Parse())
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentException("typeName", "Invalid type name"));

    if (!FindAssemblyByName("netstandard"))
        ResolveStrippedNetStandardAssemblyNames(info);

#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
    const Il2CppType* type = il2cpp::vm::Class::il2cpp_type_from_type_info(info, il2cpp::vm::kTypeSearchFlagThrowOnError, nullptr);
#else
    const Il2CppType* type = il2cpp::vm::Class::il2cpp_type_from_type_info(info, il2cpp::vm::kTypeSearchFlagThrowOnError);
#endif
    if (!type)
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetTypeLoadException(info));
    return il2cpp::vm::Reflection::GetTypeObject(type);
}

const MethodInfo* Il2CppApi::GetGenericVirtualMethod(const MethodInfo* result, const MethodInfo* inflateMethod)
{
    return il2cpp::metadata::GenericMethod::GetGenericVirtualMethod(result, inflateMethod);
}

Il2CppString* Il2CppApi::GetKlassFullName(const Il2CppType* type)
{
    Il2CppReflectionType* refType = il2cpp::icalls::mscorlib::System::Type::internal_from_handle((intptr_t)type);
    return il2cpp::icalls::mscorlib::System::RuntimeType::getFullName((Il2CppReflectionRuntimeType*)refType, false, false);
}

std::string Il2CppApi::GetKlassFullName2(const Il2CppType* type)
{
    Il2CppReflectionType* refType = il2cpp::icalls::mscorlib::System::Type::internal_from_handle((intptr_t)type);
    return il2cpp::icalls::mscorlib::System::Public_getFullName((Il2CppReflectionRuntimeType*)refType, false, false);
}

void Il2CppApi::ConstructDelegate(Il2CppDelegate* delegate, Il2CppObject* target, const MethodInfo* method)
{
    //if (!method->hasTryImplementedByInterp)
    //{
    //    HybridClrApi::SetupInterpreterImplementationForAotGeneratedMethod(method);
    //}
    delegate->method = method;
    delegate->invoke_impl = method->methodPointer;
    if (target)
    {
        delegate->target = target;
        delegate->invoke_impl_this = target;
        SetWriteBarrier((void**)&delegate->target);
        SetWriteBarrier((void**)&delegate->invoke_impl_this);
    }
}

Il2CppMethodPointer Il2CppApi::GetAnUnresolvedCallStubWasNotFound()
{
    return il2cpp::metadata::Public_GetAnUnresolvedCallStubWasNotFound();
}

Il2CppMethodPointer Il2CppApi::GetAnUnresolvedCallStubWasNotFoundValueType()
{
    return il2cpp::metadata::Public_GetAnUnresolvedCallStubWasNotFoundValueType();
}

InvokerMethod Il2CppApi::GetMissingMethodInvoker()
{
    return il2cpp::vm::Runtime::GetMissingMethodInvoker();
}

const char* Il2CppApi::GetCStringFromIndex(StringIndex encodedIndex)
{
    return Public_GetStringFromIndex(encodedIndex);
}

const Il2CppType* Il2CppApi::GetIl2CppTypeFromIndex(TypeIndex encodedIndex)
{
    return il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(encodedIndex);
}

} // namespace interop
} // namespace hybridclr