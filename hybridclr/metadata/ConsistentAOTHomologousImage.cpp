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

#include "ConsistentAOTHomologousImage.h"
#include "MethodBodyHolder.h"

#include "il2cpp-metadata.h"
#include "vm/MetadataLock.h"
#include "vm/GlobalMetadata.h"
#include "vm/Class.h"
#include "vm/Image.h"
#include "vm/Exception.h"
#include "vm/MetadataCache.h"
#include "metadata/GenericMetadata.h"
#include "../utils/ExceptionUtil.h"
#include "../interop/MetadataCompat.h"

namespace hybridclr
{
namespace metadata
{

void ConsistentAOTHomologousImage::InitRuntimeMetadatas()
{
    InitTypes();
    InitMethods();
    InitFields();
}

void ConsistentAOTHomologousImage::InitTypes()
{
    const Table& typeDefTb = _rawImage->GetTable(TableType::TYPEDEF);
    uint32_t typeCount = typeDefTb.rowNum;
    _il2cppTypeForTypeDefs.resize(typeCount);
    _typeHandles.resize(typeCount);

    Il2CppImage* image = _targetAssembly->image;
    // if (image->typeCount != typeCount)
    //{
    //	utils::ExceptionUtil::RaiseExecutionEngineException("image metadata not match");
    // }
    for (uint32_t index = 0; index < image->typeCount; index++)
    {
        Il2CppMetadataTypeHandle typeHandle = il2cpp::vm::MetadataCache::GetAssemblyTypeHandle(image, index);
        HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
        uint32_t rowIndex = TokenUtil::DecodeTokenRowIndex(typeDef->token);
        IL2CPP_ASSERT(rowIndex > 0);
        if (rowIndex > typeCount)
        {
            continue;
        }
        TbTypeDef data = _rawImage->ReadTypeDef(rowIndex);
        uint32_t typeIndex = rowIndex - 1;
        _typeHandles[typeIndex] = typeHandle;
        const Il2CppType* il2cppType = interop::Il2CppApi::GetIl2CppTypeFromIndex(typeDef->byvalTypeIndex);
        _il2cppTypeForTypeDefs[typeIndex] = il2cppType;

        const char* name1 = _rawImage->GetStringFromRawIndex(data.typeName);
        const char* name2 = interop::Il2CppApi::GetCStringFromIndex(typeDef->nameIndex);
        if (std::strcmp(name1, name2))
        {
            utils::ExceptionUtil::RaiseExecutionEngineException("metadata type not match");
        }
        const char* namespaze1 = _rawImage->GetStringFromRawIndex(data.typeNamespace);
        const char* namespaze2 = interop::Il2CppApi::GetCStringFromIndex(typeDef->namespaceIndex);
        if (std::strcmp(namespaze1, namespaze2))
        {
            utils::ExceptionUtil::RaiseExecutionEngineException("metadata type not match");
        }
    }
}

void ConsistentAOTHomologousImage::InitMethods()
{
    const Table& methodTb = _rawImage->GetTable(TableType::METHOD);
    _methodHandles.resize(methodTb.rowNum);

    for (Il2CppMetadataTypeHandle typeHandle : _typeHandles)
    {
        if (typeHandle == nullptr)
            continue;
        HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
        for (uint16_t i = 0; i < typeDef->method_count; i++)
        {
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
            const auto method = interop::Il2CppApi::GetAOTMethodInfo(_targetAssembly->image, typeHandle, i);
            const auto methodHandle = method.handle;
            uint32_t rowIndex = TokenUtil::DecodeTokenRowIndex(method.token);
            if (rowIndex == 0 || rowIndex > methodTb.rowNum)
                continue;
            const char* methodName = method.name;
#else
            MethodIndex encodedMethodIndex = typeDef->methodStart + i;
            Il2CppMetadataMethodDefinitionHandle methodHandle = interop::Il2CppApi::GetMethodHandleFromIndex(encodedMethodIndex);
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef, methodHandle);
            uint32_t rowIndex = TokenUtil::DecodeTokenRowIndex(methodDef->token);
            const char* methodName = interop::Il2CppApi::GetCStringFromIndex(methodDef->nameIndex);
#endif
            IL2CPP_ASSERT(rowIndex > 0 && rowIndex <= methodTb.rowNum);
            uint32_t methodIndex = rowIndex - 1;
            IL2CPP_ASSERT(_methodHandles[methodIndex] == nullptr);
            _methodHandles[methodIndex] = methodHandle;

            TbMethod methodData = _rawImage->ReadMethod(rowIndex);
            const char* name1 = _rawImage->GetStringFromRawIndex(methodData.name);
            if (std::strcmp(name1, methodName))
            {
                utils::ExceptionUtil::RaiseExecutionEngineException("metadata method not match");
            }
        }
    }
}

void ConsistentAOTHomologousImage::InitFields()
{
    const Table& fieldTb = _rawImage->GetTable(TableType::FIELD);
    _fields.resize(fieldTb.rowNum);

    for (size_t i = 0; i < _typeHandles.size(); i++)
    {
        Il2CppMetadataTypeHandle typeHandle = _typeHandles[i];
        if (typeHandle == nullptr)
            continue;
        HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
        for (uint16_t j = 0; j < typeDef->field_count; j++)
        {
            FieldIndex encodedFieldIndex = typeDef->fieldStart + j;
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
            const auto field = interop::Il2CppApi::GetAOTFieldInfo(_targetAssembly->image, encodedFieldIndex);
            uint32_t rowIndex = TokenUtil::DecodeTokenRowIndex(field.token);
            const char* fieldName = field.name;
#else
            const Il2CppFieldDefinition fieldDef = interop::Il2CppApi::GetFieldDefinitionFromIndex(encodedFieldIndex);
            uint32_t rowIndex = TokenUtil::DecodeTokenRowIndex(fieldDef.token);
            const char* fieldName = interop::Il2CppApi::GetCStringFromIndex(fieldDef.nameIndex);
#endif
            if (rowIndex == 0 || rowIndex > fieldTb.rowNum)
                continue;
            uint32_t fieldIndex = rowIndex - 1;
            IL2CPP_ASSERT(_fields[fieldIndex].fieldIndex == 0);
            _fields[fieldIndex] = {(uint32_t)i, (TypeFieldIndex)j};

            TbField fieldData = _rawImage->ReadField(rowIndex);
            const char* name1 = _rawImage->GetStringFromRawIndex(fieldData.name);
            if (std::strcmp(name1, fieldName))
            {
                utils::ExceptionUtil::RaiseExecutionEngineException("metadata field not match");
            }
        }
    }
}

MethodBody* ConsistentAOTHomologousImage::GetMethodBody(uint32_t token)
{
    uint32_t rowIndex = TokenUtil::DecodeTokenRowIndex(token);
    IL2CPP_ASSERT(rowIndex > 0);
    TbMethod methodData = _rawImage->ReadMethod(rowIndex);
    MethodBody* body = new (HYBRIDCLR_MALLOC_ZERO(sizeof(MethodBody))) MethodBody();
    MethodBodyHolder holder(body);
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef, _methodHandles[rowIndex - 1]);
    ReadMethodBody(*methodDef, methodData, *body);
    return holder.release();
}

const Il2CppType* ConsistentAOTHomologousImage::GetIl2CppTypeFromRawTypeDefIndex(uint32_t index)
{
    IL2CPP_ASSERT((size_t)index < _il2cppTypeForTypeDefs.size());
    return _il2cppTypeForTypeDefs[index];
}

Il2CppMetadataGenericContainerHandle ConsistentAOTHomologousImage::GetGenericContainerByRawIndex(uint32_t index)
{
    return interop::Il2CppApi::GetGenericContainerHandleFromIndex(index);
}

Il2CppMetadataGenericContainerHandle ConsistentAOTHomologousImage::GetGenericContainerByTypeDefRawIndex(int32_t typeDefIndex)
{
    Il2CppMetadataTypeHandle typeHandle = il2cpp::vm::GlobalMetadata::GetTypeHandleFromIndex(typeDefIndex);
    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
    return interop::Il2CppApi::GetGenericContainerHandleFromIndex(typeDef->genericContainerIndex);
}

Il2CppMetadataMethodDefinitionHandle ConsistentAOTHomologousImage::GetMethodHandleFromRawIndex(uint32_t index)
{
    IL2CPP_ASSERT((size_t)index < _methodHandles.size());
    return _methodHandles[index];
}

void ConsistentAOTHomologousImage::ReadFieldRefInfoFromFieldDefToken(uint32_t rowIndex, FieldRefInfo& ret)
{
    IL2CPP_ASSERT(rowIndex > 0);
    AOTFieldData& fd = _fields[rowIndex - 1];
    ret.containerType = _il2cppTypeForTypeDefs[fd.typeDefIndex];
    ret.fieldIndex = fd.fieldIndex;
}
} // namespace metadata
} // namespace hybridclr
