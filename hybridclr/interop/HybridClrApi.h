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
#include "il2cpp-api-types.h"
#include "il2cpp-metadata.h"


#include "il2cpp-config.h"
#include "il2cpp-class-internals.h"
#include "vm/GlobalMetadataFileInternals.h"
#include "metadata/CustomAttributeDataReader.h"

#include "../metadata/MetadataIndex.h"
#include "../metadata/MetadataUtil.h"
#include "../interp/MethodBridge.h"
#include "../utils/CStringHash.h"

namespace hybridclr
{
namespace interop
{
class HybridClrApi
{
  public:
    static void InitializeHybridclrRuntime();
    static const Il2CppAssembly* LoadAssemblyFromBytes(Il2CppArray* rawAssembly, Il2CppArray* rawSymbolStore);
    static const Il2CppAssembly* LoadAssemblyFromBytes(const void* rawAssemblyData, size_t rawAssemblyDataSize, const void* rawSymbolStoreData,
                                                       size_t rawSymbolStoreDataSize);

    // static const Il2CppType* GetPooledIl2CppType(const Il2CppType& il2CppType);

    static bool IsInterpreterAssembly(const Il2CppAssembly* assembly)
    {
        return IsInterpreterImage(assembly->image);
    }

    static bool IsInterpreterImage(const Il2CppImage* image)
    {
        return metadata::MetadataUtil::IsInterpreterImage(image);
    }

    static bool IsInterpreterKlass(const Il2CppClass* klass)
    {
        return metadata::MetadataUtil::IsInterpreterKlass(klass);
    }

    static bool IsInterpreterMethod(const MethodInfo* method)
    {
        return metadata::MetadataUtil::IsInterpreterMethod(method);
    }

    static bool IsInterpreterTypeHandle(Il2CppMetadataTypeHandle handle)
    {
        return metadata::MetadataUtil::IsInterpreterTypeHandle(handle);
    }

    static bool IsInterpreterMethodHandle(Il2CppMetadataMethodDefinitionHandle handle)
    {
        return metadata::MetadataUtil::IsInterpreterMethodHandle(handle);
    }

    static bool IsInterpreterGenericParameterHandle(Il2CppMetadataGenericParameterHandle handle)
    {
        return metadata::MetadataUtil::IsInterpreterGenericParameterHandle(handle);
    }

    static bool IsInterpreterCustomAttributeHandle(Il2CppMetadataCustomAttributeHandle handle)
    {
        return metadata::MetadataUtil::IsInterpreterCustomAttributeHandle(handle);
    }

    static bool IsInterpreterIndex(uint32_t index)
    {
        return metadata::MetadataIndex::IsInterpreterIndex(index);
    }

    static bool IsValidMethodPointer(Il2CppMethodPointer methodPointer);
    static bool IsValidVirtualMethodPointer(Il2CppMethodPointer virtualMethodPointer);
    static bool IsValidMethodInvoker(InvokerMethod invokerMethod);
    static bool CanAotGenericImplementAsInterpreterMethod(const MethodInfo* method);
    static bool HasAdjustorThunk(const MethodInfo* method);
    static Il2CppMethodPointer GetAot2InterpreterMethodPointer(const MethodInfo* method, bool isAdjustThunk);
    static Il2CppMethodPointer GetAot2InterpreterMethodPointer(const Il2CppImage* image, uint32_t token, bool isAdjustThunk);
    static InvokerMethod GetInterpreterMethodInvoker(const MethodInfo* method);
    static InvokerMethod GetInterpreterMethodInvoker(const Il2CppImage* image, uint32_t token);

    static void SetupInterpreterImplementationForAotGeneratedMethod(const MethodInfo* method)
    {
        interp::MethodBridge::SetupInterpreterImplementationForAotGeneratedMethod(method);
    }

    static Il2CppMethodPointer GetReversePInvokeWrapper(const Il2CppImage* image, const MethodInfo* method);
    static Il2CppMethodPointer GetReversePInvokeWrapperForDelegate(const Il2CppDelegate* delegate);

    // metadata

    // string
    static const char* GetCStringFromIndex(StringIndex encodedIndex);

    // assembly
    static const Il2CppImage* GetImageForTypeDefinitionIndex(TypeDefinitionIndex encodedIndex);
    // static const Il2CppAssembly* GetAssemblyByName(const char* nameToFind);
    static const Il2CppAssembly* GetReferencedAssembly(const Il2CppAssembly* assembly, int32_t referencedAssemblyTableIndex);

    static const Il2CppImage* GetImageOfCurrentConstructingCustomAttribute();
    static const Il2CppImage* GetImageOfCurrentExecutingImage();

    // type
    static const Il2CppType* GetPooledIl2CppType(const Il2CppType& type);
    static const Il2CppType* GetIl2CppTypeFromIndex(TypeIndex encodedIndex);
    static Il2CppMetadataTypeHandle GetAssemblyExportedTypeHandle(const Il2CppImage* image, AssemblyExportedTypeIndex index);

    static Il2CppMetadataTypeHandle GetTypeHandleFromIndex(TypeDefinitionIndex encodedIndex);
    static TypeDefinitionIndex GetEncodedTypeDefinitionIndexFromTypeHandle(Il2CppMetadataTypeHandle handle);
    static Il2CppClass* GetClassFromTypeHandle(Il2CppMetadataTypeHandle handle);
    static Il2CppClass* GetClassFromTypeHandle_OnlyCached(Il2CppMetadataTypeHandle handle);
    static Il2CppClass* GetClassFromTypeDefinitionIndex(TypeDefinitionIndex index);
    static Il2CppClass* GetTypeInfoFromTypeIndex(TypeIndex index, bool throwOnError);

    static const Il2CppTypeDefinition* GetTypeDefinitionFromTypeHandle(Il2CppMetadataTypeHandle handle)
    {
        return (const Il2CppTypeDefinition*)(handle);
    }

    // method
    static MethodIndex GetMethodIndexFromMethodHandle(Il2CppMetadataMethodDefinitionHandle handle);
    static Il2CppMetadataMethodDefinitionHandle GetMethodDefinitionHandleFromToken(const Il2CppImage* image, uint32_t token);
    static Il2CppMetadataMethodDefinitionHandle GetMethodDefinitionHandleFromIndex(MethodIndex encodedIndex);
    static const MethodInfo* GetMethodInfoFromMethodDefinitionIndex(MethodIndex encodedIndex);
    static const MethodInfo* GetMethodInfoFromMethodHandle(Il2CppMetadataMethodDefinitionHandle handle);
    static const Il2CppMethodDefinition* GetMethodDefinitionFromIndex(Il2CppMetadataTypeHandle typeHandle, int32_t methodIndexInType);
    static const Il2CppMethodDefinition* GetMethodDefinitionFromHandle(Il2CppMetadataMethodDefinitionHandle handle);
    static const MethodInfo* GetMethodInfoFromVTableSlot(Il2CppMetadataTypeHandle typeHandle, int32_t vTableSlot);

    // parameter
    static const Il2CppParameterDefinition* GetParameterDefinitionFromIndex(const Il2CppImage* image, ParameterIndex index);
    static const Il2CppParameterDefinition* GetParameterDefinitionFromIndex(Il2CppMetadataMethodDefinitionHandle methodHandle, int32_t parameterIndexInMethod);

    // field
    static uint32_t GetFieldOffset(Il2CppMetadataTypeHandle typeHandle, int32_t fieldIndexInType);

    static int32_t GetFieldMarshaledSizeForField(const FieldInfo* field)
    {
        return -1;
    }

    static const Il2CppFieldDefinition* GetFieldDefinitionFromIndex(FieldIndex encodedIndex);
    static const Il2CppFieldDefinition* GetFieldDefinitionFromIndex(Il2CppMetadataTypeHandle typeHandle, int32_t fieldIndexInType);

    // event
    static const Il2CppEventDefinition* GetEventDefinitionFromIndex(EventIndex encodedIndex);
    static const Il2CppEventDefinition* GetEventDefinitionFromIndex(Il2CppMetadataTypeHandle typeHandle, EventIndex eventIndexInType);

    // property
    static const Il2CppPropertyDefinition* GetPropertyDefinitionFromIndex(const Il2CppImage* image, PropertyIndex encodedIndex);
    static const Il2CppPropertyDefinition* GetPropertyDefinitionFromIndex(Il2CppMetadataTypeHandle typeHandle, PropertyIndex propertyIndexInType);

    // type miscellaneous
    static const Il2CppTypeDefinitionSizes* GetTypeDefinitionSizesFromHandle(Il2CppMetadataTypeHandle handle);
    static Il2CppInterfaceOffsetInfo GetInterfaceOffsetInfo(Il2CppMetadataTypeHandle typeHandle, const TypeInterfaceOffsetIndex index);
    static const Il2CppType* GetInterfaceIl2CppTypeFromOffset(Il2CppMetadataTypeHandle typeHandle, const TypeInterfaceIndex offset);

    static Il2CppClass* GetNestedTypeFromOffset(Il2CppMetadataTypeHandle typeHandle, TypeNestedTypeIndex offset);
    static Il2CppMetadataTypeHandle GetNestedTypes(Il2CppMetadataTypeHandle handle, void** iter);

    // generic parameter
    static const Il2CppGenericParameter* GetGenericParameterFromHandle(Il2CppMetadataGenericParameterHandle handle);
    static const Il2CppType* GetGenericParameterConstraintFromIndex(Il2CppMetadataGenericParameterHandle handle, GenericParameterConstraintIndex index);
    static Il2CppMetadataGenericParameterHandle GetGenericParameterHandleFromIndex(GenericParameterIndex encodedIndex);

    // generic container
    static Il2CppMetadataGenericContainerHandle GetGenericContainerHandleFromIndex(GenericContainerIndex encodedIndex);

    // default value
    static const Il2CppFieldDefaultValue* GetFieldDefaultValueEntry(Il2CppMetadataTypeHandle typeHandle, int32_t fieldIndexInType);
    static const uint8_t* GetFieldOrParameterDefalutValue(uint32_t encodedIndex);
    static const Il2CppParameterDefaultValue* GetParameterDefaultValueEntry(Il2CppMetadataMethodDefinitionHandle methodHandle, const int32_t parameterPosition);

    // custom attribute
    static Il2CppMetadataImageHandle GetImageForCustomAttributeIndex(CustomAttributeIndex index);
    static Il2CppMetadataImageHandle GetImageForCustomAttributeHandle(Il2CppMetadataCustomAttributeHandle handle);
    static CustomAttributeIndex GetCustomAttributeIndexFromHandle(Il2CppMetadataCustomAttributeHandle handle);
    static Il2CppMetadataCustomAttributeHandle GetCustomAttributeHandleFromToken(const Il2CppImage* image, uint32_t token);
    static il2cpp::metadata::CustomAttributeDataReader CreateCustomAttributeDataReader(Il2CppMetadataCustomAttributeHandle handle, const Il2CppImage* image);

    // stack trace
    static void SetupInterpreterFramesDebugInfo(std::vector<Il2CppStackFrameInfo>& frames);
    static void AppendInterpreterFrames(std::vector<Il2CppStackFrameInfo>& frames);

    static void FreeMachineStateOfCurrentThread();

};
} // namespace interop
} // namespace hybridclr