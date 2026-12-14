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

#include "HybridClrApi.h"

#include "Il2CppApi.h"

#include "../Runtime.h"
#include "../metadata/Assembly.h"
#include "../metadata/MetadataPool.h"
#include "../metadata/MetadataIndex.h"
#include "../interp/Engine.h"

#include "hybridclr/metadata/InterpreterImage.h"
#include "hybridclr/metadata/TokenUtil.h"
#include "il2cpp-api-types.h"
#include "il2cpp-metadata.h"
#include "il2cpp-object-internals.h"
#include "vm/Array.h"
#include "vm/Exception.h"
#include "vm/GlobalMetadataFileInternals.h"
#include "vm/Method.h"
#include "vm/Type.h"
#include "vm/MetadataCache.h"
#include "vm/Reflection.h"
#include "vm/ClassInlines.h"
#include "utils/StringUtils.h"

namespace hybridclr
{
namespace interop
{

void HybridClrApi::InitializeHybridclrRuntime()
{
    Runtime::Initialize();
}

const Il2CppAssembly* HybridClrApi::LoadAssemblyFromBytes(Il2CppArray* rawAssembly, Il2CppArray* rawSymbolStore)
{
    if (!rawAssembly)
    {
        il2cpp::vm::Exception::GetArgumentNullException("rawAssembly");
    }
    const void* data = il2cpp::vm::Array::GetFirstElementAddress(rawAssembly);
    size_t dataSize = il2cpp::vm::Array::GetByteLength(rawAssembly);

    const void* symbolStoreData = nullptr;
    size_t symbolStoreSize = 0;
    if (rawSymbolStore)
    {
        symbolStoreData = il2cpp::vm::Array::GetFirstElementAddress(rawSymbolStore);
        symbolStoreSize = il2cpp::vm::Array::GetByteLength(rawSymbolStore);
    }
    return metadata::Assembly::LoadFromBytes(data, dataSize, symbolStoreData, symbolStoreSize);
}

const Il2CppAssembly* HybridClrApi::LoadAssemblyFromBytes(const void* rawAssemblyData, size_t rawAssemblyDataSize, const void* rawSymbolStoreData,
                                                          size_t rawSymbolStoreDataSize)
{
    return metadata::Assembly::LoadFromBytes(rawAssemblyData, rawAssemblyDataSize, rawSymbolStoreData, rawSymbolStoreDataSize);
}

// const Il2CppType* HybridClrApi::GetPooledIl2CppType(const Il2CppType& il2CppType)
// {
//     return metadata::MetadataPool::GetPooledIl2CppType(il2CppType);
// }

bool HybridClrApi::IsValidMethodPointer(Il2CppMethodPointer methodPointer)
{
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
    if (methodPointer == il2cpp::vm::Method::GetEntryPointNotFoundMethodInfo()->methodPointer ||
        methodPointer == il2cpp::vm::Method::GetStaticEntryPointNotFoundMethodInfo()->methodPointer)
        return false;
#endif
    return methodPointer != nullptr && methodPointer != Il2CppApi::GetAnUnresolvedCallStubWasNotFound() &&
           methodPointer != Il2CppApi::GetAnUnresolvedCallStubWasNotFoundValueType();
}

bool HybridClrApi::IsValidVirtualMethodPointer(Il2CppMethodPointer virtualMethodPointer)
{
    return virtualMethodPointer != nullptr && virtualMethodPointer != Il2CppApi::GetAnUnresolvedCallStubWasNotFound() &&
           virtualMethodPointer != Il2CppApi::GetAnUnresolvedCallStubWasNotFoundValueType();
}

bool HybridClrApi::IsValidMethodInvoker(InvokerMethod invokerMethod)
{
    return invokerMethod != nullptr && invokerMethod != il2cpp::vm::Runtime::GetMissingMethodInvoker();
}

bool HybridClrApi::CanAotGenericImplementAsInterpreterMethod(const MethodInfo* method)
{
    return method->is_inflated && metadata::MetadataUtil::CanAotGenericImplementAsInterpreterMethod(method);
}

bool HybridClrApi::HasAdjustorThunk(const MethodInfo* method)
{
    return il2cpp::vm::Method::IsInstance(method) && il2cpp::vm::Class::IsValuetype(method->klass);
}

Il2CppMethodPointer HybridClrApi::GetAot2InterpreterMethodPointer(const MethodInfo* method, bool isAdjustThunk)
{
    return isAdjustThunk ? interp::MethodBridge::GetAdjustThunkMethodPointer(method) : interp::MethodBridge::GetMethodPointer(method);
}

Il2CppMethodPointer HybridClrApi::GetAot2InterpreterMethodPointer(const Il2CppImage* image, uint32_t token, bool isAdjustThunk)
{
    Il2CppMetadataMethodDefinitionHandle methodHandle = GetMethodDefinitionHandleFromToken(image, token);
    if (!methodHandle)
    {
        std::string errorMsg = il2cpp::utils::StringUtils::Printf("assembly:%s, method not found, token: %d", image->name, token);
        il2cpp::vm::Exception::GetMissingMethodException(errorMsg.c_str());
    }
    return isAdjustThunk ? interp::MethodBridge::GetAdjustThunkMethodPointer(methodHandle) : interp::MethodBridge::GetMethodPointer(methodHandle);
}

InvokerMethod HybridClrApi::GetInterpreterMethodInvoker(const MethodInfo* method)
{
    return interp::MethodBridge::GetMethodInvoker(method);
}

InvokerMethod HybridClrApi::GetInterpreterMethodInvoker(const Il2CppImage* image, uint32_t token)
{
    Il2CppMetadataMethodDefinitionHandle methodHandle = GetMethodDefinitionHandleFromToken(image, token);
    if (!methodHandle)
    {
        std::string errorMsg = il2cpp::utils::StringUtils::Printf("assembly:%s, method not found, token: %d", image->name, token);
        il2cpp::vm::Exception::GetMissingMethodException(errorMsg.c_str());
    }
    return interp::MethodBridge::GetMethodInvoker(methodHandle);
}

static Il2CppCallConvention GetDelegateCallConvention(Il2CppClass* delegateKlass)
{
    const Il2CppImage* image = delegateKlass->image;

    Il2CppMetadataCustomAttributeHandle customAttributeHandle = il2cpp::vm::MetadataCache::GetCustomAttributeTypeToken(image, delegateKlass->token);
    if (!customAttributeHandle)
    {
        return IL2CPP_CALL_DEFAULT;
    }

    static Il2CppClass* umanagedFunctionPointerAttributeClass = nullptr;

    if (umanagedFunctionPointerAttributeClass == nullptr)
    {
        umanagedFunctionPointerAttributeClass =
            il2cpp::vm::Class::FromName(il2cpp_defaults.corlib, "System.Runtime.InteropServices", "UnmanagedFunctionPointerAttribute");
        if (umanagedFunctionPointerAttributeClass == nullptr)
        {
            return IL2CPP_CALL_DEFAULT;
        }
    }

    Il2CppObject* customAttribute = il2cpp::vm::Reflection::GetCustomAttribute(customAttributeHandle, umanagedFunctionPointerAttributeClass);

    if (!customAttribute)
    {
        return IL2CPP_CALL_DEFAULT;
    }

    int32_t callConv = *(int32_t*)(customAttribute + 1);
    IL2CPP_ASSERT(callConv >= 1 && callConv <= 5);
    return (Il2CppCallConvention)(callConv - 1);
}

class MonoPInvokeCallbackCustomAttributeReaderVisitor : public il2cpp::metadata::CustomAttributeReaderVisitor
{
  private:
    Il2CppClass* _delegateKlass;

  public:
    MonoPInvokeCallbackCustomAttributeReaderVisitor() : _delegateKlass(nullptr)
    {
    }

    Il2CppClass* GetDelegateKlass() const
    {
        return _delegateKlass;
    }

    void VisitArgument(const il2cpp::metadata::CustomAttributeArgument& argument, uint32_t index) override
    {
        if (index == 0)
        {
            if (argument.klass == il2cpp_defaults.systemtype_class)
            {
                Il2CppReflectionType* delegateType = (Il2CppReflectionType*)argument.data.obj;
                if (delegateType)
                {
                    _delegateKlass = il2cpp::vm::Class::FromIl2CppType(delegateType->type);
                }
            }
        }
    }
};

static Il2CppClass* GetDelegateKlassOfMonoPInvokeCallback(const MethodInfo* method)
{
    Il2CppMetadataCustomAttributeHandle customAttributeHandle =
        il2cpp::vm::MetadataCache::GetCustomAttributeTypeToken(method->klass->image, method->token);

    il2cpp::metadata::CustomAttributeDataReader reader = il2cpp::vm::MetadataCache::GetCustomAttributeDataReader(customAttributeHandle);

    if (reader.GetCount() == 0)
        return NULL;

    auto filter = [](const MethodInfo* ctor) -> bool { return strcmp(ctor->klass->name, "MonoPInvokeCallbackAttribute") == 0; };

    uint32_t attributeCount = reader.GetCount(filter);

    if (attributeCount == 0)
        return NULL;

    il2cpp::metadata::CustomAttributeDataIterator iter = reader.GetDataIterator(filter);
    MonoPInvokeCallbackCustomAttributeReaderVisitor visitor;
    for (uint32_t i = 0; i < attributeCount; i++)
    {
        Il2CppException* exc = NULL;
        if (reader.VisitCustomAttributeData(&iter, &visitor, &exc))
        {
            return visitor.GetDelegateKlass();
        }

        if (exc != NULL)
            il2cpp::vm::Exception::Raise(exc);
    }
    return nullptr;
}

Il2CppMethodPointer HybridClrApi::GetReversePInvokeWrapper(const Il2CppImage* image, const MethodInfo* method)
{
    Il2CppClass* delegateKlass = GetDelegateKlassOfMonoPInvokeCallback(method);
    Il2CppCallConvention callv = delegateKlass != nullptr ? GetDelegateCallConvention(delegateKlass) : IL2CPP_CALL_DEFAULT;
    return interp::MethodBridge::GetReversePInvokeWrapper(image, method, callv);
}

Il2CppMethodPointer HybridClrApi::GetReversePInvokeWrapperForDelegate(const Il2CppDelegate* delegate)
{
    const MethodInfo* method = delegate->method;
    return interp::MethodBridge::GetReversePInvokeWrapper(method->klass->image, method, GetDelegateCallConvention(delegate->object.klass));
}

const char* HybridClrApi::GetCStringFromIndex(StringIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetStringFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

const Il2CppImage* HybridClrApi::GetImageForTypeDefinitionIndex(TypeDefinitionIndex encodedIndex)
{
    return metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex)->GetIl2CppImage();
}

const Il2CppAssembly* HybridClrApi::GetReferencedAssembly(const Il2CppAssembly* assembly, int32_t referencedAssemblyTableIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(assembly->image);
    return interpreterImage->GetReferencedAssembly(referencedAssemblyTableIndex);
}

const Il2CppImage* HybridClrApi::GetImageOfCurrentConstructingCustomAttribute()
{
    auto frame = interp::MachineState::GetCurrentThreadMachineState().GetTopFrame();
    if (frame)
    {
        return frame->method->klass->image;
    }
    return nullptr;
}

const Il2CppImage* HybridClrApi::GetImageOfCurrentExecutingImage()
{
    return interp::MachineState::GetCurrentThreadMachineState().GetTopExecutingImage();
}

const Il2CppType* HybridClrApi::GetPooledIl2CppType(const Il2CppType& type)
{
    return metadata::MetadataPool::GetPooledIl2CppType(type);
}

const Il2CppType* HybridClrApi::GetIl2CppTypeFromIndex(TypeIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetIl2CppTypeFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

Il2CppMetadataTypeHandle HybridClrApi::GetAssemblyExportedTypeHandle(const Il2CppImage* image, AssemblyExportedTypeIndex index)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(image);
    return interpreterImage->GetAssemblyExportedTypeHandleFromRawIndex(index);
}

Il2CppMetadataTypeHandle HybridClrApi::GetTypeHandleFromIndex(TypeDefinitionIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetTypeHandleFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

TypeDefinitionIndex HybridClrApi::GetEncodedTypeDefinitionIndexFromTypeHandle(Il2CppMetadataTypeHandle handle)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(handle);
    return interpreterImage->EncodeWithIndex(interpreterImage->GetTypeRawIndex(handle));
}

Il2CppClass* HybridClrApi::GetClassFromTypeHandle(Il2CppMetadataTypeHandle handle)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(handle);
    return interpreterImage->GetTypeInfoFromTypeHandle(handle);
}

Il2CppClass* HybridClrApi::GetClassFromTypeHandle_OnlyCached(Il2CppMetadataTypeHandle handle)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(handle);
    return interpreterImage->GetTypeInfoFromTypeHandle_OnlyCached(handle);
}

Il2CppClass* HybridClrApi::GetClassFromTypeDefinitionIndex(TypeDefinitionIndex index)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(index);
    return interpreterImage->GetTypeInfoFromTypeDefinitionRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(index), false);
}

Il2CppClass* HybridClrApi::GetTypeInfoFromTypeIndex(TypeIndex index, bool throwOnError)
{
    const Il2CppType* type = hybridclr::interop::HybridClrApi::GetIl2CppTypeFromIndex(index);
    Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type, throwOnError);
    if (klass != nullptr)
    {
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
        if (throwOnError)
            return il2cpp::vm::ClassInlines::InitFromCodegenSlow(klass);
        il2cpp::vm::Class::Init(klass);
        if (klass->initializationExceptionGCHandle)
            return nullptr;
#else
        il2cpp::vm::ClassInlines::InitFromCodegenSlow(klass, throwOnError);
#endif
    }
    return klass;
}

MethodIndex HybridClrApi::GetMethodIndexFromMethodHandle(Il2CppMetadataMethodDefinitionHandle handle)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(handle);
    return interpreterImage->GetMethodIndexFromMethodHandle(handle);
}

Il2CppMetadataMethodDefinitionHandle HybridClrApi::GetMethodDefinitionHandleFromToken(const Il2CppImage* image, uint32_t token)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(image);
    return interpreterImage->GetMethodHandleFromRawIndex(metadata::TokenUtil::DecodeTokenRowIndex(token) - 1);
}

Il2CppMetadataMethodDefinitionHandle HybridClrApi::GetMethodDefinitionHandleFromIndex(MethodIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetMethodHandleFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

const MethodInfo* HybridClrApi::GetMethodInfoFromMethodDefinitionIndex(MethodIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetMethodInfoFromMethodDefinitionRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

const MethodInfo* HybridClrApi::GetMethodInfoFromMethodHandle(Il2CppMetadataMethodDefinitionHandle handle)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(handle);
    return interpreterImage->GetMethodInfoFromMethodHandle(handle);
}

const Il2CppMethodDefinition* HybridClrApi::GetMethodDefinitionFromIndex(Il2CppMetadataTypeHandle typeHandle, int32_t methodIndexInType)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    const Il2CppTypeDefinition* typeDef = interpreterImage->GetTypeDefinitionByTypeHandle(typeHandle);
    MethodIndex methodIndex = typeDef->methodStart + methodIndexInType;
    Il2CppMetadataMethodDefinitionHandle methodHandle =
        interpreterImage->GetMethodHandleFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(methodIndex));
    return GetMethodDefinitionFromHandle(methodHandle);
}

const Il2CppMethodDefinition* HybridClrApi::GetMethodDefinitionFromHandle(Il2CppMetadataMethodDefinitionHandle handle)
{
    return (Il2CppMethodDefinition*)handle;
}

const MethodInfo* HybridClrApi::GetMethodInfoFromVTableSlot(Il2CppMetadataTypeHandle typeHandle, int32_t vTableSlot)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    return interpreterImage->GetMethodInfoFromVTableSlot(typeHandle, vTableSlot);
}

const Il2CppParameterDefinition* HybridClrApi::GetParameterDefinitionFromIndex(const Il2CppImage* image, ParameterIndex index)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(image);
    return interpreterImage->GetParameterDefinitionFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(index));
}

const Il2CppParameterDefinition* HybridClrApi::GetParameterDefinitionFromIndex(Il2CppMetadataMethodDefinitionHandle methodHandle,
                                                                               int32_t parameterIndexInMethod)
{
    const Il2CppMethodDefinition* methodDef = GetMethodDefinitionFromHandle(methodHandle);
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(methodDef->declaringType);
    ParameterIndex parameterIndex = methodDef->parameterStart + parameterIndexInMethod;
    return interpreterImage->GetParameterDefinitionFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(parameterIndex));
}

uint32_t HybridClrApi::GetFieldOffset(Il2CppMetadataTypeHandle typeHandle, int32_t fieldIndexInType)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    return interpreterImage->GetFieldOffset(typeHandle, fieldIndexInType);
}

const Il2CppFieldDefinition* HybridClrApi::GetFieldDefinitionFromIndex(FieldIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetFieldDefinitionFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

const Il2CppFieldDefinition* HybridClrApi::GetFieldDefinitionFromIndex(Il2CppMetadataTypeHandle typeHandle, int32_t fieldIndexInType)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    const Il2CppTypeDefinition* typeDef = interpreterImage->GetTypeDefinitionByTypeHandle(typeHandle);
    FieldIndex fieldIndex = typeDef->fieldStart + fieldIndexInType;
    return interpreterImage->GetFieldDefinitionFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(fieldIndex));
}

const Il2CppEventDefinition* HybridClrApi::GetEventDefinitionFromIndex(EventIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetEventDefinitionFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

const Il2CppEventDefinition* HybridClrApi::GetEventDefinitionFromIndex(Il2CppMetadataTypeHandle typeHandle, EventIndex eventIndexInType)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    const Il2CppTypeDefinition* typeDef = interpreterImage->GetTypeDefinitionByTypeHandle(typeHandle);
    EventIndex eventIndex = typeDef->eventStart + eventIndexInType;
    return interpreterImage->GetEventDefinitionFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(eventIndex));
}

const Il2CppPropertyDefinition* HybridClrApi::GetPropertyDefinitionFromIndex(const Il2CppImage* image, PropertyIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(image);
    return interpreterImage->GetPropertyDefinitionFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

const Il2CppPropertyDefinition* HybridClrApi::GetPropertyDefinitionFromIndex(Il2CppMetadataTypeHandle typeHandle, PropertyIndex propertyIndexInType)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    const Il2CppTypeDefinition* typeDef = interpreterImage->GetTypeDefinitionByTypeHandle(typeHandle);
    PropertyIndex propertyIndex = typeDef->propertyStart + propertyIndexInType;
    return interpreterImage->GetPropertyDefinitionFromRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(propertyIndex));
}

// type miscellaneous
const Il2CppTypeDefinitionSizes* HybridClrApi::GetTypeDefinitionSizesFromHandle(Il2CppMetadataTypeHandle handle)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(handle);
    TypeDefinitionIndex index = interpreterImage->GetTypeRawIndex(handle);
    return interpreterImage->GetTypeDefinitionSizesFromRawIndex(index);
}

const Il2CppType* HybridClrApi::GetInterfaceIl2CppTypeFromOffset(Il2CppMetadataTypeHandle typeHandle, const TypeInterfaceIndex offsetInType)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    return interpreterImage->GetInterfaceFromOffset(typeHandle, offsetInType);
}

Il2CppInterfaceOffsetInfo HybridClrApi::GetInterfaceOffsetInfo(Il2CppMetadataTypeHandle typeHandle, const TypeInterfaceOffsetIndex index)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    return interpreterImage->GetInterfaceOffsetInfo(typeHandle, index);
}

Il2CppClass* HybridClrApi::GetNestedTypeFromOffset(Il2CppMetadataTypeHandle typeHandle, TypeNestedTypeIndex offsetInType)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    return interpreterImage->GetNestedTypeFromOffset(typeHandle, offsetInType);
}

Il2CppMetadataTypeHandle HybridClrApi::GetNestedTypes(Il2CppMetadataTypeHandle typeHandle, void** iter)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    return interpreterImage->GetNestedTypes(typeHandle, iter);
}

const Il2CppGenericParameter* HybridClrApi::GetGenericParameterFromHandle(Il2CppMetadataGenericParameterHandle handle)
{
    return (const Il2CppGenericParameter*)handle;
}

const Il2CppType* HybridClrApi::GetGenericParameterConstraintFromIndex(Il2CppMetadataGenericParameterHandle handle, GenericParameterConstraintIndex index)
{
    const Il2CppGenericParameter* genericParam = GetGenericParameterFromHandle(handle);
    GenericParameterConstraintIndex constraintIndex = genericParam->constraintsStart + index;
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(genericParam->ownerIndex);
    return interpreterImage->GetGenericParameterConstraintFromIndex(constraintIndex);
}

Il2CppMetadataGenericParameterHandle HybridClrApi::GetGenericParameterHandleFromIndex(GenericParameterIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetGenericParameterByRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

// generic container
Il2CppMetadataGenericContainerHandle HybridClrApi::GetGenericContainerHandleFromIndex(GenericContainerIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetGenericContainerByRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

// default value
const Il2CppFieldDefaultValue* HybridClrApi::GetFieldDefaultValueEntry(Il2CppMetadataTypeHandle typeHandle, int32_t fieldIndexInType)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(typeHandle);
    const Il2CppTypeDefinition* typeDef = interpreterImage->GetTypeDefinitionByTypeHandle(typeHandle);
    FieldIndex fieldIndex = typeDef->fieldStart + fieldIndexInType;
    return interpreterImage->GetFieldDefaultValueEntryByRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(fieldIndex));
}

const uint8_t* HybridClrApi::GetFieldOrParameterDefalutValue(uint32_t encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetFieldOrParameterDefalutValueByRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(encodedIndex));
}

const Il2CppParameterDefaultValue* HybridClrApi::GetParameterDefaultValueEntry(Il2CppMetadataMethodDefinitionHandle methodHandle,
                                                                               const int32_t parameterPosition)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(methodHandle);
    const Il2CppMethodDefinition* methodDef = GetMethodDefinitionFromHandle(methodHandle);
    ParameterIndex parameterIndex = methodDef->parameterStart + parameterPosition;
    return interpreterImage->GetParameterDefaultValueEntryByRawIndex(metadata::MetadataIndex::DecodeMetadataIndex(parameterIndex));
}

// custom attribute
Il2CppMetadataImageHandle HybridClrApi::GetImageForCustomAttributeIndex(CustomAttributeIndex encodedIndex)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(encodedIndex);
    return interpreterImage->GetIl2CppImage()->metadataHandle;
}


Il2CppMetadataImageHandle HybridClrApi::GetImageForCustomAttributeHandle(Il2CppMetadataCustomAttributeHandle handle)
{
    const Il2CppCustomAttributeDataRange* dataRange = reinterpret_cast<const Il2CppCustomAttributeDataRange*>(handle);
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(dataRange->startOffset);
    return interpreterImage->GetIl2CppImage()->metadataHandle;
}


CustomAttributeIndex HybridClrApi::GetCustomAttributeIndexFromHandle(Il2CppMetadataCustomAttributeHandle handle)
{
    const Il2CppCustomAttributeDataRange* dataRange = reinterpret_cast<const Il2CppCustomAttributeDataRange*>(handle);
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImageByEncodedIndex(dataRange->startOffset);
    return interpreterImage->GetCustomAttributeIndex(dataRange->token);
}

Il2CppMetadataCustomAttributeHandle HybridClrApi::GetCustomAttributeHandleFromToken(const Il2CppImage* image, uint32_t token)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(image);
    return interpreterImage->GetCustomAttributeHandleByToken(token);
}

il2cpp::metadata::CustomAttributeDataReader HybridClrApi::CreateCustomAttributeDataReader(Il2CppMetadataCustomAttributeHandle handle, const Il2CppImage* image)
{
    metadata::InterpreterImage* interpreterImage = metadata::InterpreterImage::GetImage(image);
    return interpreterImage->CreateCustomAttributeDataReader(handle);
}

// stack trace
void HybridClrApi::SetupInterpreterFramesDebugInfo(std::vector<Il2CppStackFrameInfo>& frames)
{
    interp::MachineState::GetCurrentThreadMachineState().SetupFramesDebugInfo(frames);
}

void HybridClrApi::AppendInterpreterFrames(std::vector<Il2CppStackFrameInfo>& frames)
{
    interp::MachineState::GetCurrentThreadMachineState().AppendInterpreterFrames(frames);
}

void HybridClrApi::FreeMachineStateOfCurrentThread()
{
    interp::MachineState::GetCurrentThreadMachineState().FreeThreadLocalMachineState();
}

} // namespace interop
} // namespace hybridclr