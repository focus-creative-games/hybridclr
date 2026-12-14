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
#include "vm/GlobalMetadataFileInternals.h"
#include <unordered_map>

#include "metadata/CustomAttributeDataReader.h"
#include "CustomAttributeDataWriter.h"

#include "Image.h"
#include "MethodBodyHolder.h"
#include "PeImageLoader.h"
#include "CustomAttributeDataWriter.h"
#include "../utils/ExceptionUtil.h"
#include "MetadataIndex.h"

namespace hybridclr
{
namespace metadata
{
struct InterfaceOffsetInfo
{
    const Il2CppType* type;
    uint32_t offset;
};

struct TypeDefinitionDetail
{
    uint32_t methodImplStart;
    uint32_t methodImplCount;
    uint32_t vtableCount;
    Il2CppTypeDefinitionSizes typeSizes;
    VirtualMethodImpl* vtable;
};

struct ParamDetail
{
    Il2CppParameterDefinition paramDef;
    uint32_t parameterIndex;
    uint32_t defaultValueIndex; // -1 for invalid
};

struct FieldDetail
{
    Il2CppFieldDefinition fieldDef;
    uint32_t typeDefIndex;
    uint32_t offset;
    uint32_t defaultValueIndex; // -1 for invalid
};

struct PropertyDetail
{
    const char* name;
    uint16_t flags;
    uint32_t signatureBlobIndex;
    uint32_t getterMethodIndex; // start from 1;
    uint32_t setterMethodIndex;
    Il2CppMetadataTypeHandle declaringType;
    Il2CppPropertyDefinition il2cppDefinition;
};

struct EventDetail
{
    const char* name;
    uint16_t eventFlags;
    uint32_t eventType;         // TypeDefOrRef codedIndex
    uint32_t addMethodIndex;    // start from 1
    uint32_t removeMethodIndex; // start from 1
    uint32_t fireMethodIndex;   // start from 1;
    Il2CppMetadataTypeHandle declaringType;
    Il2CppEventDefinition il2cppDefinition;
};

struct CustomAttribute
{
    uint32_t ctorMethodToken;
    uint32_t value;
};

struct CustomAttributesInfo
{
    int32_t typeRangeIndex;
    bool inited;
    void* dataStartPtr;
    void* dataEndPtr;
};

enum class BlobSource
{
    RAW_IMAGE = 0,
    CONVERTED_IL2CPP_FORMAT = 1,
};

struct ImplMapInfo
{
    const char* moduleName;
    const char* importName;
    uint32_t mappingFlags;
};

class InterpreterImage : public Image
{
  public:
    static void Initialize();

    static uint32_t AllocImageIndex(uint32_t dllLength);

    static void RegisterImage(InterpreterImage* image);

    static InterpreterImage* GetImage(uint32_t imageIndex)
    {
        // os::FastAutoLock lock(&s_imageLock);
        IL2CPP_ASSERT(imageIndex < kMaxMetadataImageCount);
        return s_images[imageIndex];
    }

    static InterpreterImage* GetImage(const Il2CppImage* image)
    {
        return GetImage(MetadataIndex::DecodeImageIndex(image->token));
    }

    static InterpreterImage* GetImage(const Il2CppClass* klass)
    {
        return GetImage(klass->image);
    }

    static InterpreterImage* GetImage(Il2CppMetadataTypeHandle typeHandle)
    {
        const Il2CppTypeDefinition* typeDef = (const Il2CppTypeDefinition*)typeHandle;
        return GetImage(MetadataIndex::DecodeImageIndex(typeDef->byvalTypeIndex));
    }

    static InterpreterImage* GetImage(Il2CppMetadataMethodDefinitionHandle methodHandle)
    {
        const Il2CppMethodDefinition* method = (const Il2CppMethodDefinition*)methodHandle;
        return GetImage(MetadataIndex::DecodeImageIndex(method->nameIndex));
    }

    static InterpreterImage* GetImage(const MethodInfo* method)
    {
        return GetImage(method->klass->image);
    }

    static InterpreterImage* GetImageByEncodedIndex(uint32_t encodedIndex)
    {
        return GetImage(MetadataIndex::DecodeImageIndex(encodedIndex));
    }

  private:
    static InterpreterImage* s_images[kMaxMetadataImageCount];

  public:
    InterpreterImage(uint32_t imageIndex)
        : _index(imageIndex), _inited(false), _il2cppImage(nullptr), _constValues(1024), _il2cppFormatCustomDataBlob(256), _tempCtorArgBlob(256),
          _tempFieldBlob(256), _tempPropertyBlob(256)
    {
    }

    LoadImageErrorCode Load(const void* imageData, size_t length)
    {
        if (_inited)
        {
            utils::ExceptionUtil::RaiseExecutionEngineException("image can't be inited again");
        }
        _inited = true;
        LoadImageErrorCode err = InitRawImage(imageData, length);
        if (err != LoadImageErrorCode::OK)
        {
            return err;
        }
        if (!PeImageLoader::Load(*_rawImage, imageData, length))
        {
            delete _rawImage;
            _rawImage = nullptr;
            return LoadImageErrorCode::BAD_IMAGE;
        }
        return LoadImageErrorCode::OK;
    }

    bool IsInitialized() const
    {
        return _inited;
    }

    uint32_t GetIndex() const
    {
        return _index;
    }

    const Il2CppImage* GetIl2CppImage() const
    {
        return _il2cppImage;
    }

    uint32_t EncodeWithIndex(uint32_t rawIndex) const
    {
        return MetadataIndex::EncodeImageAndMetadataIndex(_index, rawIndex);
    }

    uint32_t EncodeWithIndexExcept0(uint32_t rawIndex) const
    {
        return rawIndex != 0 ? MetadataIndex::EncodeImageAndMetadataIndex(_index, rawIndex) : 0;
    }

    MethodBody* GetMethodBody(uint32_t token) override
    {
        IL2CPP_ASSERT(TokenUtil::DecodeTokenTableType(token) == TableType::METHOD);
        uint32_t rowIndex = TokenUtil::DecodeTokenRowIndex(token);
        IL2CPP_ASSERT(rowIndex > 0 && rowIndex <= (uint32_t)_methodDefines.size());

        const Il2CppMethodDefinition* methodDef = &_methodDefines[rowIndex - 1];
        bool isGenericMethod =
            methodDef->genericContainerIndex != kGenericContainerIndexInvalid ||
            _typesDefines[MetadataIndex::DecodeMetadataIndex(methodDef->declaringType)].genericContainerIndex != kGenericContainerIndexInvalid;

        TbMethod methodData = _rawImage->ReadMethod(rowIndex);
        MethodBody* resultMethodBody = new (HYBRIDCLR_MALLOC_ZERO(sizeof(MethodBody))) MethodBody();
        MethodBodyHolder holder(resultMethodBody);
        ReadMethodBody(*methodDef, methodData, *resultMethodBody);
        return holder.release();
    }

    // type index start from 0, difference with table index...
    Il2CppMetadataTypeHandle GetTypeHandleFromRawIndex(AssemblyTypeIndex index) const
    {
        IL2CPP_ASSERT(MetadataIndex::DecodeImageIndex(index) == 0);
        IL2CPP_ASSERT(index >= 0 && (size_t)index < _typesDefines.size());
        return (Il2CppMetadataTypeHandle)&_typesDefines[index];
    }

    Il2CppMetadataTypeHandle GetAssemblyExportedTypeHandleFromRawIndex(AssemblyTypeIndex index);

    const Il2CppTypeDefinitionSizes* GetTypeDefinitionSizesFromRawIndex(TypeDefinitionIndex index) const
    {
        IL2CPP_ASSERT((size_t)index < _typeDetails.size());
        return &_typeDetails[index].typeSizes;
    }

    const char* GetStringFromRawIndex(StringIndex index) const
    {
        IL2CPP_ASSERT(MetadataIndex::DecodeImageIndex(index) == 0);
        return _rawImage->GetStringFromRawIndex(index);
    }

    uint32_t GetTypeRawIndex(Il2CppMetadataTypeHandle typeHandle) const
    {
        return (uint32_t)((const Il2CppTypeDefinition*)typeHandle - &_typesDefines[0]);
    }

    const Il2CppTypeDefinition* GetTypeDefinitionByTypeHandle(Il2CppMetadataTypeHandle typeHandle) const
    {
        return (const Il2CppTypeDefinition*)typeHandle;
    }

    Il2CppTypeDefinition& GetTypeDefinitionByTypeDetail(const TypeDefinitionDetail* typeDetail)
    {
        uint32_t index = (uint32_t)(typeDetail - &_typeDetails[0]);
        return _typesDefines[index];
    }

    uint32_t GetTypeRawIndexByEncodedIl2CppTypeIndex(int32_t il2cppTypeIndex) const
    {
        return GetTypeRawIndex(_types[MetadataIndex::DecodeMetadataIndex(il2cppTypeIndex)]->data.typeHandle);
    }

    const Il2CppType* GetIl2CppTypeFromRawIndex(uint32_t index) const
    {
        IL2CPP_ASSERT((size_t)index < _types.size());
        return _types[index];
    }

    const Il2CppType* GetIl2CppTypeFromRawTypeDefIndex(uint32_t index) override
    {
        IL2CPP_ASSERT(index < (uint32_t)_typesDefines.size());
        return _types[MetadataIndex::DecodeMetadataIndex(_typesDefines[index].byvalTypeIndex)];
    }

    const Il2CppFieldDefinition* GetFieldDefinitionFromRawIndex(uint32_t index) const
    {
        IL2CPP_ASSERT(index < (uint32_t)_fieldDetails.size());
        return &_fieldDetails[index].fieldDef;
    }

    const FieldDetail& GetFieldDetailFromRawIndex(uint32_t index) const
    {
        IL2CPP_ASSERT(index < (uint32_t)_fieldDetails.size());
        return _fieldDetails[index];
    }

    Il2CppMetadataMethodDefinitionHandle GetMethodHandleFromRawIndex(uint32_t index) override
    {
        IL2CPP_ASSERT((size_t)index < _methodDefines.size());
        return (Il2CppMetadataMethodDefinitionHandle)&_methodDefines[index];
    }

    const Il2CppMethodDefinition* GetMethodDefinitionByMethodHandle(Il2CppMetadataMethodDefinitionHandle methodHandle) const
    {
        return (const Il2CppMethodDefinition*)methodHandle;
    }

    MethodIndex GetMethodIndexFromMethodHandle(Il2CppMetadataMethodDefinitionHandle methodHandle) const
    {
        return EncodeWithIndex((uint32_t)((Il2CppMethodDefinition*)methodHandle - &_methodDefines[0]));
    }

    Il2CppMetadataGenericParameterHandle GetGenericParameterByRawIndex(uint32_t index) const
    {
        IL2CPP_ASSERT(index < (uint32_t)_genericParams.size());
        return (Il2CppMetadataGenericParameterHandle)&_genericParams[index];
    }

    Il2CppMetadataGenericContainerHandle GetGenericContainerByRawIndex(uint32_t index) override
    {
        if (index != kGenericContainerIndexInvalid)
        {
            IL2CPP_ASSERT(index < (uint32_t)_genericContainers.size());
            return (Il2CppMetadataGenericContainerHandle)&_genericContainers[index];
        }
        return nullptr;
    }

    Il2CppGenericContainer& GetGenericContainerByHandle(Il2CppMetadataGenericContainerHandle handle) const
    {
        return *(Il2CppGenericContainer*)handle;
    }

    Il2CppMetadataGenericContainerHandle GetGenericContainerByTypeHandle(Il2CppMetadataTypeHandle typeHandle)
    {
        const Il2CppTypeDefinition* typeDef = (const Il2CppTypeDefinition*)typeHandle;
        GenericContainerIndex idx = MetadataIndex::DecodeMetadataIndex(typeDef->genericContainerIndex);
        if (idx != kGenericContainerIndexInvalid)
        {
            IL2CPP_ASSERT(idx < (GenericContainerIndex)_genericContainers.size());
            return (Il2CppMetadataGenericContainerHandle)&_genericContainers[idx];
        }
        return nullptr;
    }

    Il2CppMetadataGenericContainerHandle GetGenericContainerByTypeDefRawIndex(int32_t typeDefIndex) override
    {
        IL2CPP_ASSERT(typeDefIndex < (int32_t)_typeDetails.size());
        return GetGenericContainerByTypeHandle((Il2CppMetadataTypeHandle)&_typesDefines[typeDefIndex]);
    }

    const il2cpp::utils::dynamic_array<MethodImpl> GetTypeMethodImplByTypeDefinition(Il2CppMetadataTypeHandle typeHandle);

    const Il2CppType* GetGenericParameterConstraintFromIndex(GenericParameterConstraintIndex index)
    {
        IL2CPP_ASSERT((size_t)index < _genericConstraints.size());
        TypeIndex typeIndex = _genericConstraints[index];
        if (typeIndex == kTypeIndexInvalid)
        {
            TbGenericParamConstraint data = _rawImage->ReadGenericParamConstraint(index + 1);
            Il2CppGenericParameter& genericParam = _genericParams[data.owner - 1];

            Il2CppMetadataGenericContainerHandle klassGc;
            Il2CppMetadataGenericContainerHandle methodGc;
            GetClassAndMethodGenericContainerFromGenericContainerIndex(genericParam.ownerIndex, klassGc, methodGc);

            const Il2CppType* paramCons = ReadTypeFromToken(klassGc, methodGc, TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexTableType(data.constraint),
                                                            TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexRowIndex(data.constraint));
            _genericConstraints[index] = typeIndex = MetadataIndex::DecodeMetadataIndex(AddIl2CppTypeCache(paramCons));
        }
        return _types[typeIndex];
    }

    Il2CppClass* GetNestedTypeFromOffset(Il2CppMetadataTypeHandle typeHandle, TypeNestedTypeIndex offset);

    uint32_t GetTypeDefinitionCount() const
    {
        return (uint32_t)_typesDefines.size();
    }

    uint32_t GetMethodDefinitionCount() const
    {
        return (uint32_t)_methodDefines.size();
    }

    const MethodInfo* GetMethodInfoFromMethodDefinitionRawIndex(uint32_t index);
    const MethodInfo* GetMethodInfoFromMethodHandle(Il2CppMetadataMethodDefinitionHandle methodHandle);
    Il2CppMetadataMethodDefinitionHandle GetMethodHandleFromVTableSlot(Il2CppMetadataTypeHandle typeHandle, int32_t vTableSlot);
    const MethodInfo* GetMethodInfoFromVTableSlot(Il2CppMetadataTypeHandle typeHandle, int32_t vTableSlot);

    Il2CppMetadataTypeHandle GetNestedTypes(Il2CppMetadataTypeHandle typeHandle, void** iter);

    void GetClassAndMethodGenericContainerFromGenericContainerIndex(GenericContainerIndex idx, Il2CppMetadataGenericContainerHandle& klassGc,
                                                                    Il2CppMetadataGenericContainerHandle& methodGc);

    Il2CppMethodPointer GetAdjustorThunk(uint32_t token);
    Il2CppMethodPointer GetMethodPointer(uint32_t token);
    InvokerMethod GetMethodInvoker(uint32_t token);

    const Il2CppParameterDefinition* GetParameterDefinitionFromRawIndex(uint32_t index)
    {
        IL2CPP_ASSERT((size_t)index < _params.size());
        return &_params[index].paramDef;
    }

    const Il2CppParameterDefaultValue* GetParameterDefaultValueEntryByRawIndex(uint32_t index)
    {
        IL2CPP_ASSERT(index < (uint32_t)_params.size());
        uint32_t defaultValueIndex = _params[index].defaultValueIndex;
        return defaultValueIndex != kDefaultValueIndexNull ? &_paramDefaultValues[defaultValueIndex] : nullptr;
    }

    uint32_t GetFieldOffset(Il2CppMetadataTypeHandle typeHandle, int32_t fieldIndexInType)
    {
        const Il2CppTypeDefinition* typeDef = (const Il2CppTypeDefinition*)typeHandle;
        uint32_t fieldActualIndex = MetadataIndex::DecodeMetadataIndex(typeDef->fieldStart) + fieldIndexInType;
        IL2CPP_ASSERT(fieldActualIndex < (uint32_t)_fieldDetails.size());
        return _fieldDetails[fieldActualIndex].offset;
    }

    uint32_t GetFieldOffset(TypeDefinitionIndex typeIndex, int32_t fieldIndexInType)
    {
        Il2CppMetadataTypeHandle typeHandle = (Il2CppMetadataTypeHandle)&_typesDefines[typeIndex];
        return GetFieldOffset(typeHandle, fieldIndexInType);
    }

    uint32_t GetFieldOffset(const Il2CppClass* klass, int32_t fieldIndexInType)
    {
        return GetFieldOffset(klass->typeMetadataHandle, fieldIndexInType);
    }

    int32_t GetPackingSize(Il2CppMetadataTypeHandle typeHandle) const
    {
        int32_t typeIndex = GetTypeRawIndex(typeHandle);
        auto it = _classLayouts.find(typeIndex);
        return it != _classLayouts.end() ? it->second.packingSize : 0;
    }

    TbClassLayout GetClassLayout(Il2CppMetadataTypeHandle typeHandle) const
    {
        int32_t typeIndex = GetTypeRawIndex(typeHandle);
        auto it = _classLayouts.find(typeIndex);
        return it != _classLayouts.end() ? it->second : TbClassLayout{};
    }

    const Il2CppFieldDefaultValue* GetFieldDefaultValueEntryByRawIndex(uint32_t index)
    {
        IL2CPP_ASSERT(index < (uint32_t)_fieldDetails.size());
        uint32_t fdvIndex = _fieldDetails[index].defaultValueIndex;
        IL2CPP_ASSERT(fdvIndex != kDefaultValueIndexNull);
        return &_fieldDefaultValues[fdvIndex];
    }

    static uint32_t EncodeWithBlobSource(uint32_t index, BlobSource source)
    {
        return (index << 1) | (uint32_t)source;
    }

    const uint8_t* GetFieldOrParameterDefalutValueByRawIndex(uint32_t index)
    {
        BlobSource source = (BlobSource)(index & 0x1);
        uint32_t offset = index >> 1;
        if (source == BlobSource::RAW_IMAGE)
        {
            return _rawImage->GetFieldOrParameterDefalutValueByRawIndex(offset);
        }
        else
        {
            return _constValues.DataAt(offset);
        }
    }

    DefaultValueDataIndex ConvertConstValue(CustomAttributeDataWriter& writer, uint32_t blobIndex, const Il2CppType* type);

    const Il2CppPropertyDefinition* GetPropertyDefinitionFromRawIndex(uint32_t index)
    {
        IL2CPP_ASSERT(index > 0 && index <= (uint32_t)_propeties.size());
        PropertyDetail& pd = _propeties[index - 1];
        return &pd.il2cppDefinition;
    }

    Il2CppMetadataPropertyInfo GetPropertyInfo(const Il2CppClass* klass, TypePropertyIndex index)
    {
        Il2CppMetadataTypeHandle typeHandle = klass->typeMetadataHandle;
        const Il2CppTypeDefinition* typeDef = (const Il2CppTypeDefinition*)typeHandle;
        IL2CPP_ASSERT(typeDef->propertyStart);
        uint32_t rowIndex = MetadataIndex::DecodeMetadataIndex(typeDef->propertyStart) + index;
        PropertyDetail& pd = _propeties[rowIndex - 1];
        uint32_t baseMethodIdx = MetadataIndex::DecodeMetadataIndex(typeDef->methodStart) + 1;
#if HYBRIDCLR_TUANJIE_VERSION
        const MethodInfo* getter =
            pd.getterMethodIndex ? il2cpp::vm::Class::GetOrSetupOneMethod(const_cast<Il2CppClass*>(klass), pd.getterMethodIndex - baseMethodIdx) : nullptr;
        const MethodInfo* setter =
            pd.setterMethodIndex ? il2cpp::vm::Class::GetOrSetupOneMethod(const_cast<Il2CppClass*>(klass), pd.setterMethodIndex - baseMethodIdx) : nullptr;
#else
        const MethodInfo* getter = pd.getterMethodIndex ? klass->methods[pd.getterMethodIndex - baseMethodIdx] : nullptr;
        const MethodInfo* setter = pd.setterMethodIndex ? klass->methods[pd.setterMethodIndex - baseMethodIdx] : nullptr;
#endif
        return {pd.name, getter, setter, pd.flags, TokenUtil::EncodeToken(TableType::PROPERTY, rowIndex)};
    }

    const Il2CppEventDefinition* GetEventDefinitionFromRawIndex(uint32_t index)
    {
        IL2CPP_ASSERT(index > 0 && index <= (uint32_t)_events.size());
        EventDetail& pd = _events[index - 1];
        return &pd.il2cppDefinition;
    }

    Il2CppMetadataEventInfo GetEventInfo(const Il2CppClass* klass, TypeEventIndex index)
    {
        Il2CppMetadataTypeHandle typeHandle = klass->typeMetadataHandle;
        const Il2CppTypeDefinition* typeDef = (const Il2CppTypeDefinition*)typeHandle;
        IL2CPP_ASSERT(typeDef->eventStart);
        uint32_t rowIndex = MetadataIndex::DecodeMetadataIndex(typeDef->eventStart) + index;
        EventDetail& pd = _events[rowIndex - 1];
        uint32_t baseMethodIdx = MetadataIndex::DecodeMetadataIndex(typeDef->methodStart) + 1;
#if HYBRIDCLR_TUANJIE_VERSION
        const MethodInfo* addOn =
            pd.addMethodIndex ? il2cpp::vm::Class::GetOrSetupOneMethod(const_cast<Il2CppClass*>(klass), pd.addMethodIndex - baseMethodIdx) : nullptr;
        const MethodInfo* removeOn =
            pd.removeMethodIndex ? il2cpp::vm::Class::GetOrSetupOneMethod(const_cast<Il2CppClass*>(klass), pd.removeMethodIndex - baseMethodIdx) : nullptr;
        const MethodInfo* raiseOn =
            pd.fireMethodIndex ? il2cpp::vm::Class::GetOrSetupOneMethod(const_cast<Il2CppClass*>(klass), pd.fireMethodIndex - baseMethodIdx) : nullptr;
#else
        const MethodInfo* addOn = pd.addMethodIndex ? klass->methods[pd.addMethodIndex - baseMethodIdx] : nullptr;
        const MethodInfo* removeOn = pd.removeMethodIndex ? klass->methods[pd.removeMethodIndex - baseMethodIdx] : nullptr;
        const MethodInfo* raiseOn = pd.fireMethodIndex ? klass->methods[pd.fireMethodIndex - baseMethodIdx] : nullptr;
#endif
        return {pd.name, &klass->byval_arg, addOn, removeOn, raiseOn, TokenUtil::EncodeToken(TableType::EVENT, rowIndex)};
    }

    const Il2CppAssembly* GetReferencedAssembly(int32_t referencedAssemblyTableIndex);

    Il2CppMetadataCustomAttributeHandle GetCustomAttributeHandleByToken(uint32_t token) const
    {
        auto it = _tokenCustomAttributes.find(token);
        return it != _tokenCustomAttributes.end()
                   ? (Il2CppMetadataCustomAttributeHandle)&_customAttributeHandles[MetadataIndex::DecodeMetadataIndex(it->second.typeRangeIndex)]
                   : nullptr;
    }

    CustomAttributeIndex GetCustomAttributeIndex(uint32_t token)
    {
        auto it = _tokenCustomAttributes.find(token);
        return it != _tokenCustomAttributes.end() ? it->second.typeRangeIndex : kCustomAttributeIndexInvalid;
    }

    void InitCustomAttributeData(CustomAttributesInfo& cai, const Il2CppCustomAttributeDataRange& dataRange);

    il2cpp::metadata::CustomAttributeDataReader CreateCustomAttributeDataReader(Il2CppMetadataCustomAttributeHandle handle)
    {
        const Il2CppCustomAttributeDataRange* dataRange = (const Il2CppCustomAttributeDataRange*)handle;
        IL2CPP_ASSERT(_tokenCustomAttributes.find(dataRange->token) != _tokenCustomAttributes.end());
        CustomAttributesInfo& cai = _tokenCustomAttributes[dataRange->token];
        if (!cai.inited)
        {
            InitCustomAttributeData(cai, *dataRange);
        }
        return il2cpp::metadata::CustomAttributeDataReader(_il2cppImage, cai.dataStartPtr, cai.dataEndPtr);
    }

    std::tuple<void*, void*> CreateCustomAttributeDataTuple(const Il2CppCustomAttributeDataRange* dataRange)
    {
        IL2CPP_ASSERT(_tokenCustomAttributes.find(dataRange->token) != _tokenCustomAttributes.end());
        CustomAttributesInfo& cai = _tokenCustomAttributes[dataRange->token];
        if (!cai.inited)
        {
            InitCustomAttributeData(cai, *dataRange);
        }
        return std::tuple<void*, void*>(cai.dataStartPtr, cai.dataEndPtr);
    }

    std::tuple<void*, void*> CreateCustomAttributeDataTupleByToken(uint32_t token)
    {
        const Il2CppCustomAttributeDataRange* dataRangeCur = (const Il2CppCustomAttributeDataRange*)GetCustomAttributeHandleByToken(token);
        return dataRangeCur ? CreateCustomAttributeDataTuple(dataRangeCur) : std::tuple<void*, void*>(nullptr, nullptr);
    }

    void BuildCustomAttributesData(CustomAttributesInfo& cai, const Il2CppCustomAttributeDataRange& typeRange);
    void ConvertILCustomAttributeData2Il2CppFormat(const MethodInfo* ctorMethod, BlobReader& reader);
    void ConvertFixedArg(CustomAttributeDataWriter& writer, BlobReader& reader, const Il2CppType* type, bool writeType);
    void ConvertBoxedValue(CustomAttributeDataWriter& writer, BlobReader& reader, bool writeType);
    void ConvertSystemType(CustomAttributeDataWriter& writer, BlobReader& reader, bool writeType);
    void WriteEncodeTypeEnum(CustomAttributeDataWriter& writer, const Il2CppType* type);
    void WriteTypeIndex(CustomAttributeDataWriter& writer, const Il2CppType* type);
    void GetFieldDeclaringTypeIndexAndFieldIndexByName(Il2CppMetadataTypeHandle declaringType, const char* name, int32_t& typeIndex, int32_t& fieldIndex);
    void GetPropertyDeclaringTypeIndexAndPropertyIndexByName(Il2CppMetadataTypeHandle declaringType, const char* name, int32_t& typeIndex, int32_t& fieldIndex);

    ImplMapInfo* GetImplMapInfo(uint32_t token)
    {
        auto it = _implMapInfos.find(token);
        return it != _implMapInfos.end() ? &it->second : nullptr;
    }

    Il2CppClass* GetTypeInfoFromTypeDefinitionRawIndex(uint32_t index, bool cacheOnly);
    Il2CppClass* GetTypeInfoFromTypeHandle(Il2CppMetadataTypeHandle typeHandle);
    Il2CppClass* GetTypeInfoFromTypeHandle_OnlyCached(Il2CppMetadataTypeHandle typeHandle);

    const Il2CppType* GetInterfaceFromGlobalIndex(TypeInterfaceIndex offset);
    // const Il2CppType* GetInterfaceFromIndex(const Il2CppClass* klass, TypeInterfaceIndex index);
    // const Il2CppType* GetInterfaceFromOffset(const Il2CppClass* klass, TypeInterfaceIndex offset);
    const Il2CppType* GetInterfaceFromOffset(Il2CppMetadataTypeHandle typeHandle, TypeInterfaceIndex offsetInType);
    Il2CppInterfaceOffsetInfo GetInterfaceOffsetInfo(Il2CppMetadataTypeHandle typeHandle, TypeInterfaceOffsetIndex offsetInType);

    uint32_t AddIl2CppTypeCache(const Il2CppType* type);

    uint32_t AddIl2CppGenericContainers(Il2CppGenericContainer& geneContainer);

    const Il2CppType* GetModuleIl2CppType(uint32_t moduleRowIndex, uint32_t typeNamespace, uint32_t typeName, bool raiseExceptionIfNotFound) override;
    void ReadFieldRefInfoFromFieldDefToken(uint32_t rowIndex, FieldRefInfo& ret) override;
    void ReadMethodDefSig(BlobReader& reader, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                          Il2CppMetadataGenericContainerHandle methodGenericContainer, Il2CppMethodDefinition& methodDef, std::vector<ParamDetail>& paramArr);

    void InitBasic(Il2CppImage* image);
    void BuildIl2CppImage(Il2CppImage* image);
    void BuildIl2CppAssembly(Il2CppAssembly* assembly);

    void InitRuntimeMetadatas() override;

  protected:
    void InitTypeDefs_0();
    void InitTypeDefs_1();
    void InitTypeDefs_2();
    void InitConsts();

    void InitClass();

    void InitParamDefs();
    void InitGenericParamConstraintDefs();
    void InitGenericParamDefs0();
    void InitGenericParamDefs();
    void InitFieldDefs();
    void InitFieldLayouts();
    void InitFieldRVAs();
    void InitBlittables();
    void InitMethodDefs0();
    void InitMethodDefs();
    void InitMethodImpls0();
    void InitNestedClass();
    void InitClassLayouts0();
    void InitClassLayouts();
    void InitCustomAttributes();
    void InitModuleRefs();
    void InitImplMaps();
    void InitProperties();
    void InitEvents();
    void InitMethodSemantics();
    void InitInterfaces();
    void InitVTables();

    void ComputeBlittable(Il2CppMetadataTypeHandle typeHandle, std::vector<bool>& computFlags);
    void ComputeHasFinalizer(Il2CppMetadataTypeHandle typeHandle, std::vector<bool>& computFlags);
    void InitHasFinalizers();
    void ComputeVTable(TypeDefinitionDetail* tdd);

    void SetIl2CppImage(Il2CppImage* image)
    {
        _il2cppImage = image;
    }

    Il2CppString* ReadSerString(BlobReader& reader);
    bool ReadUTF8SerString(BlobReader& reader, std::string& s);

    Il2CppReflectionType* ReadSystemType(BlobReader& reader);
    Il2CppObject* ReadBoxedValue(BlobReader& reader);
    void ReadFixedArg(BlobReader& reader, const Il2CppType* argType, void* data);
    void ReadCustomAttributeFieldOrPropType(BlobReader& reader, Il2CppType& type);

    bool _inited;
    Il2CppImage* _il2cppImage;
    const uint32_t _index;

    std::vector<TypeDefinitionDetail> _typeDetails;
    std::vector<Il2CppTypeDefinition> _typesDefines;

    std::vector<const Il2CppType*> _types;
    Il2CppHashMap<const Il2CppType*, uint32_t, Il2CppTypeHashShallow, Il2CppTypeEqualityComparerShallow> _type2Indexs;
    std::vector<TypeIndex> _interfaceDefines;
    std::vector<InterfaceOffsetInfo> _interfaceOffsets;

    std::vector<Il2CppMethodDefinition> _methodDefines;

    std::vector<ParamDetail> _params;
    std::vector<int32_t>*
        _paramRawIndex2ActualParamIndex; // rawIindex = rowIndex - 1; because local function, param list count maybe less than actual method param count
    std::vector<Il2CppParameterDefaultValue> _paramDefaultValues;

    std::vector<Il2CppGenericParameter> _genericParams;
    std::vector<TypeIndex> _genericConstraints; // raw TypeIndex
    std::vector<Il2CppGenericContainer> _genericContainers;

    std::vector<FieldDetail> _fieldDetails;
    std::vector<Il2CppFieldDefaultValue> _fieldDefaultValues;

    std::unordered_map<uint32_t, TbClassLayout> _classLayouts;
    std::vector<uint32_t> _nestedTypeDefineIndexs;

    // runtime data
    std::vector<Il2CppClass*> _classList;
    Il2CppType2TypeDeclaringTreeMap _cacheTrees;
    CustomAttributeDataWriter _constValues;

    std::unordered_map<uint32_t, CustomAttributesInfo> _tokenCustomAttributes;
    std::vector<Il2CppCustomAttributeDataRange> _customAttributeHandles;

    CustomAttributeDataWriter _il2cppFormatCustomDataBlob;
    CustomAttributeDataWriter _tempCtorArgBlob;
    CustomAttributeDataWriter _tempFieldBlob;
    CustomAttributeDataWriter _tempPropertyBlob;
    std::vector<CustomAttribute> _customAttribues;

    std::vector<PropertyDetail> _propeties;
    std::vector<EventDetail> _events;

    std::vector<const char*> _moduleRefs;
    std::unordered_map<uint32_t, ImplMapInfo> _implMapInfos;
};
} // namespace metadata
} // namespace hybridclr