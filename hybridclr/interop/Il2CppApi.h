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
#include <string>
#include <unordered_set>
#include <vector>

#include "il2cpp-class-internals.h"

#include "il2cpp-metadata.h"
#include "metadata/CustomAttributeDataReader.h"
#include "vm/GlobalMetadataFileInternals.h"
#include "vm/GlobalMetadata.h"
#include "vm/Assembly.h"
#include "gc/GarbageCollector.h"

namespace hybridclr
{
namespace interop
{

// keep sync with il2cpp/vm/GlobalMetadata.h
enum class PackingSize
{
    Zero,
    One,
    Two,
    Four,
    Eight,
    Sixteen,
    ThirtyTwo,
    SixtyFour,
    OneHundredTwentyEight
};

const int kBitIsValueType = 1;
const int kBitIsEnum = 2;
const int kBitHasFinalizer = 3;
const int kBitHasStaticConstructor = 4;
const int kBitIsBlittable = 5;
const int kBitIsImportOrWindowsRuntime = 6;
const int kPackingSize = 7; // This uses 4 bits from bit 7 to bit 10
const int kPackingSizeIsDefault = 11;
const int kClassSizeIsDefault = 12;
const int kSpecifiedPackingSize = 13; // This uses 4 bits from bit 13 to bit 16
const int kBitIsByRefLike = 17;

class Il2CppApi
{
  public:
    static Il2CppObject* CreateCustomAttributeData(const Il2CppAssembly* assembly, const il2cpp::metadata::LazyCustomAttributeData& data);
    static void GetAllAssemblies(il2cpp::vm::AssemblyVector& assemblies);
    static Il2CppAssembly* FindAssemblyByName(const char* assemblyName);
    static void InvalidateAssemblyList();

#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
    static bool IsAOTMetadata(const void* data);
#endif

    static Il2CppMetadataImageHandle CreateImageHandle(const Il2CppImage* image, TypeDefinitionIndex typeStart, TypeDefinitionIndex exportedTypeStart,
                                                       CustomAttributeIndex customAttributeStart, MethodIndex entryPointIndex);
    static Il2CppMetadataTypeHandle GetTypeHandleFromIndex(TypeDefinitionIndex encodedIndex);
    static Il2CppMetadataMethodDefinitionHandle GetMethodHandleFromIndex(MethodIndex index);
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
    static Il2CppMetadataMethodInfo GetAOTMethodInfo(const Il2CppImage* image, Il2CppMetadataTypeHandle typeHandle, TypeMethodIndex index);
    static Il2CppMetadataFieldInfo GetAOTFieldInfo(const Il2CppImage* image, FieldIndex index);
#endif
    static TypeDefinitionIndex GetTypeDefinitionIndexFromTypeHandle(Il2CppMetadataTypeHandle handle);

    static Il2CppClass* GetTypeInfoFromTypeDefinitionIndex(TypeDefinitionIndex index)
    {
        return il2cpp::vm::GlobalMetadata::GetTypeInfoFromTypeDefinitionIndex(index);
    }

#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
    static Il2CppClass* GetTypeInfoFromHandle_OnlyCached(Il2CppMetadataTypeHandle handle)
    {
        return il2cpp::vm::GlobalMetadata::GetTypeInfoFromHandle_OnlyCached(handle);
    }
#endif

    static Il2CppClass* CreateTypeInfoFromTypeDefinitionIndex(TypeDefinitionIndex index);

#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
    static Il2CppTypeDefinition GetTypeDefinitionFromTypeHandle(Il2CppMetadataTypeHandle handle);
    static Il2CppMethodDefinition GetMethodDefinitionFromHandle(Il2CppMetadataMethodDefinitionHandle handle);
    static Il2CppFieldDefinition GetFieldDefinitionFromIndex(FieldIndex encodedIndex);
    static Il2CppParameterDefinition GetParameterDefinitionFromIndex(Il2CppMetadataMethodDefinitionHandle methodHandle, const ParameterIndex indexInMethod);
    static Il2CppParameterDefinition GetParameterDefinitionFromIndex(const Il2CppMethodDefinition& methodDef, const ParameterIndex indexInMethod);
#else
    static const Il2CppTypeDefinition& GetTypeDefinitionFromTypeHandle(Il2CppMetadataTypeHandle handle);
    static const Il2CppMethodDefinition& GetMethodDefinitionFromHandle(Il2CppMetadataMethodDefinitionHandle handle);
    static const Il2CppFieldDefinition& GetFieldDefinitionFromIndex(FieldIndex encodedIndex);
    static const Il2CppParameterDefinition& GetParameterDefinitionFromIndex(Il2CppMetadataMethodDefinitionHandle methodHandle,
                                                                            const ParameterIndex indexInMethod);
    static const Il2CppParameterDefinition& GetParameterDefinitionFromIndex(const Il2CppMethodDefinition& methodDef, const ParameterIndex indexInMethod);
#endif

#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
    static Il2CppGenericContainer GetGenericContainerFromIndex(GenericContainerIndex encodedIndex);
    static Il2CppGenericContainer GetGenericContainerFromHandle(Il2CppMetadataGenericContainerHandle handle);
#else
    static const Il2CppGenericContainer& GetGenericContainerFromIndex(GenericContainerIndex encodedIndex);

    static const Il2CppGenericContainer& GetGenericContainerFromHandle(Il2CppMetadataGenericContainerHandle handle)
    {
        return *(const Il2CppGenericContainer*)handle;
    }

#endif
    static Il2CppMetadataGenericContainerHandle GetGenericContainerHandleFromIndex(GenericContainerIndex encodedIndex);
    static Il2CppGenericParameter GetGenericParameterFromHandle(Il2CppMetadataGenericParameterHandle handle);

    static Il2CppMetadataTypeHandle GetNestedTypes(Il2CppMetadataTypeHandle handle, void** iter)
    {
        return il2cpp::vm::GlobalMetadata::GetNestedTypes(handle, iter);
    }

    static MethodIndex GetMethodIndexFromMethodHandle(Il2CppMetadataMethodDefinitionHandle handle);

    static const MethodInfo* GetMethodInfoFromMethodHandle(Il2CppMetadataMethodDefinitionHandle handle)
    {
        return il2cpp::vm::GlobalMetadata::GetMethodInfoFromMethodHandle(handle);
    }

    static const Il2CppType* GetInterfaceFromOffset(Il2CppMetadataTypeHandle typeHandle, const TypeInterfaceIndex offset);
    static Il2CppInterfaceOffsetInfo GetInterfaceOffsetInfo(Il2CppMetadataTypeHandle typeHandle, const TypeInterfaceOffsetIndex index);
    static const MethodInfo* GetMethodInfoFromVTableSlot(Il2CppMetadataTypeHandle typeHandle, int32_t vTableSlot);
    static PackingSize ConvertPackingSizeToEnum(uint8_t packingSize);
    static Il2CppMetadataTypeHandle TypeHandleFromName(const Il2CppImage* image, const char* namespaze, const char* name);
    static bool MetadataContains(const void* metaPtr);
    static void RegisterInterpreterAssembly(const Il2CppAssembly* assembly);

    IL2CPP_FORCE_INLINE static void SetWriteBarrier(void** ptr)
    {
        il2cpp::gc::GarbageCollector::SetWriteBarrier(ptr);
    }

    IL2CPP_FORCE_INLINE static void SetWriteBarrier(void** ptr, size_t size)
    {
        il2cpp::gc::GarbageCollector::SetWriteBarrier(ptr, size);
    }

    IL2CPP_FORCE_INLINE static bool IsClassValueType(const Il2CppClass* klass)
    {
        return klass->byval_arg.valuetype;
    }

    IL2CPP_FORCE_INLINE static bool IsCctorFinishOrNoCctor(const Il2CppClass* klass)
    {
        return klass->cctor_finished_or_no_cctor;
    }

    static Il2CppReflectionType* GetReflectionTypeFromName(Il2CppString* name);

    static const MethodInfo* GetGenericVirtualMethod(const MethodInfo* result, const MethodInfo* inflateMethod);

    static Il2CppString* GetKlassFullName(const Il2CppType* type);
    static std::string GetKlassFullName2(const Il2CppType* type);

    IL2CPP_FORCE_INLINE static void* GetNulllableDataOffset(void* nullableObj, Il2CppClass* nullableClass)
    {
        uint32_t field_offset = nullableClass->fields[1].offset - sizeof(Il2CppObject); // offset of value field
        return (uint8_t*)nullableObj + field_offset;
    }

    IL2CPP_FORCE_INLINE static uint8_t* GetNulllableHasValueOffset(void* nullableObj, Il2CppClass* nullableClass)
    {
        uint32_t field_offset = nullableClass->fields[0].offset - sizeof(Il2CppObject); // offset of has_value field
        return (uint8_t*)nullableObj + field_offset;
    }

    static void ConstructDelegate(Il2CppDelegate* delegate, Il2CppObject* target, const MethodInfo* method);

    static Il2CppMethodPointer GetAnUnresolvedCallStubWasNotFound();
    static Il2CppMethodPointer GetAnUnresolvedCallStubWasNotFoundValueType();
    static InvokerMethod GetMissingMethodInvoker();

    static Il2CppException* GetStackOverflowException(const char* msg);
    static Il2CppException* GetBadImageFormatException(const char* msg);
    static Il2CppException* GetMissingFieldException(const char* msg);

    static const char* GetCStringFromIndex(StringIndex encodedIndex);
    static const Il2CppType* GetIl2CppTypeFromIndex(TypeIndex encodedIndex);

};
} // namespace interop
} // namespace hybridclr