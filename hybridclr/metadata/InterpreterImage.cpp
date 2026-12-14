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

#include "InterpreterImage.h"

#include <cstring>
#include <cmath>
#include <iostream>
#include <algorithm>

#include "il2cpp-api-types.h"
#include "vm/GlobalMetadata.h"
#include "vm/GlobalMetadataFileInternals.h"
#include "vm/Image.h"
#include "vm/Type.h"
#include "vm/Field.h"
#include "vm/Object.h"
#include "vm/Runtime.h"
#include "vm/Array.h"
#include "vm/MetadataLock.h"
#include "vm/MetadataCache.h"
#include "vm/MetadataAlloc.h"
#include "vm/String.h"
#include "vm/Reflection.h"
#include "metadata/FieldLayout.h"
#include "metadata/Il2CppTypeCompare.h"
#include "metadata/GenericMetadata.h"
#include "metadata/CustomAttributeCreator.h"
#include "os/Atomic.h"
#include "icalls/mscorlib/System/MonoCustomAttrs.h"

#include "TokenUtil.h"
#include "MetadataIndex.h"
#include "MetadataUtil.h"
#include "MemberResolve.h"
#include "ClassFieldLayoutCalculator.h"
#include "MetadataPool.h"
#include "../utils/ExceptionUtil.h"
#include "../interp/Engine.h"
#include "../interop/Il2CppApi.h"
#include "../interop/MetadataCompat.h"
#include "../interp/MethodBridge.h"

namespace hybridclr
{
namespace metadata
{

static uint32_t s_nextImageIndexByKind[4] = {(1u << kMetadataImageIndexExtraShiftBitsA), 0, 0, 0};

InterpreterImage* InterpreterImage::s_images[kMaxMetadataImageCount] = {};

static int32_t GetImageKindByDllLength(uint32_t dllLength)
{
    uint32_t maxPossibleIndexValue = dllLength * 4;
    for (int32_t i = 3; i >= 0; i--)
    {
        if (maxPossibleIndexValue <= kMetadataIndexMaskArr[i])
        {
            return i;
        }
    }
    return -1;
}

void InterpreterImage::Initialize()
{
}

uint32_t InterpreterImage::AllocImageIndex(uint32_t dllLength)
{
    int32_t kind = GetImageKindByDllLength(dllLength);
    if (kind < 0)
    {
        return kInvalidImageIndex;
    }
    for (int32_t finalKind = kind; finalKind >= 0; finalKind--)
    {
        uint32_t newImageIndex = s_nextImageIndexByKind[finalKind];
        // 255 is preserved for invalid image index when kind is 3
        if (newImageIndex >= kMaxMetadataImageIndexWithoutKind - (finalKind == 3))
        {
            continue;
        }
        s_nextImageIndexByKind[finalKind] += (1u << kMetadataImageIndexExtraShiftBitsArr[finalKind]);
        return newImageIndex | ((uint32_t)finalKind << (kMetadataImageIndexBits - kMetadataKindBits));
    }
    return kInvalidImageIndex;
}

void InterpreterImage::RegisterImage(InterpreterImage* image)
{
    il2cpp::os::Atomic::FullMemoryBarrier();
    IL2CPP_ASSERT(image->GetIndex() > 0);
    s_images[image->GetIndex()] = image;
}

void InterpreterImage::InitBasic(Il2CppImage* image)
{
    SetIl2CppImage(image);
    RegisterImage(this);
}

void InterpreterImage::BuildIl2CppAssembly(Il2CppAssembly* ass)
{
    ass->token = TokenUtil::EncodeToken(TableType::ASSEMBLY, 1);
    ass->referencedAssemblyStart = EncodeWithIndex(1);
    ass->referencedAssemblyCount = _rawImage->GetTableRowNum(TableType::ASSEMBLYREF);

    TbAssembly data = _rawImage->ReadAssembly(1);
    auto& aname = ass->aname;
    aname.hash_alg = data.hashAlgId;
    aname.major = data.majorVersion;
    aname.minor = data.minorVersion;
    aname.build = data.buildNumber;
    aname.revision = data.revisionNumber;
    aname.flags = data.flags;
    aname.public_key = _rawImage->GetBlobFromRawIndex(data.publicKey);
    aname.name = _rawImage->GetStringFromRawIndex(data.name);
    aname.culture = _rawImage->GetStringFromRawIndex(data.locale);
}

void InterpreterImage::BuildIl2CppImage(Il2CppImage* image2)
{
    image2->typeCount = _rawImage->GetTableRowNum(TableType::TYPEDEF);
    image2->exportedTypeCount = _rawImage->GetTableRowNum(TableType::EXPORTEDTYPE);
    image2->customAttributeCount = _rawImage->GetTableRowNum(TableType::CUSTOMATTRIBUTE);

    image2->metadataHandle = hybridclr::interop::Il2CppApi::CreateImageHandle(image2, EncodeWithIndex(0), EncodeWithIndex(0), EncodeWithIndex(0),
                                                                              EncodeWithIndexExcept0(_rawImage->GetEntryPointToken()));

    image2->nameToClassHashTable = nullptr;
    image2->codeGenModule = nullptr;

    image2->token = EncodeWithIndex(0); // TODO
    image2->dynamic = 0;
    image2->isInterpreterImage = true;
}

void InterpreterImage::InitRuntimeMetadatas()
{
    InitGenericParamDefs0();
    InitTypeDefs_0();
    InitMethodDefs0();
    InitGenericParamDefs();
    InitNestedClass(); // must before typedefs1, because parent may be nested class
    InitTypeDefs_1();

    InitGenericParamConstraintDefs();

    InitParamDefs();
    InitMethodDefs();
    InitFieldDefs();
    InitFieldLayouts();
    InitFieldRVAs();
    InitBlittables();
    InitMethodImpls0();
    InitProperties();
    InitEvents();
    InitMethodSemantics();
    InitConsts();
    InitCustomAttributes();
    InitModuleRefs();
    InitImplMaps();
    InitClassLayouts0();
    InitHasFinalizers();
    InitTypeDefs_2();
    InitClassLayouts();
    InitInterfaces();
    InitClass();
    InitVTables();

    Il2CppHashMap<const Il2CppType*, uint32_t, Il2CppTypeHashShallow, Il2CppTypeEqualityComparerShallow> temp;
    _type2Indexs.swap(temp);

    delete _paramRawIndex2ActualParamIndex;
    _paramRawIndex2ActualParamIndex = nullptr;
}

void InterpreterImage::InitTypeDefs_0()
{
    const Table& typeDefTb = _rawImage->GetTable(TableType::TYPEDEF);
    _typesDefines.resize(typeDefTb.rowNum);
    _typeDetails.resize(typeDefTb.rowNum);
    for (uint32_t i = 0, n = typeDefTb.rowNum; i < n; i++)
    {
        Il2CppTypeDefinition& cur = _typesDefines[i];
        TypeDefinitionDetail& typeDetail = _typeDetails[i];
        typeDetail.typeSizes = {};

        uint32_t rowIndex = i + 1;
        TbTypeDef data = _rawImage->ReadTypeDef(rowIndex);

        cur = {};

#if !HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
        cur.elementTypeIndex = kTypeDefinitionIndexInvalid;
#endif
        cur.genericContainerIndex = kGenericContainerIndexInvalid;
        cur.declaringTypeIndex = kTypeDefinitionIndexInvalid;

        cur.token = TokenUtil::EncodeToken(TableType::TYPEDEF, rowIndex);

        bool isValueType = data.extends && IsValueTypeFromToken(TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexTableType(data.extends),
                                                                TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexRowIndex(data.extends));
        Il2CppType* cppType = MetadataMallocT<Il2CppType>();
        cppType->type = isValueType ? IL2CPP_TYPE_VALUETYPE : IL2CPP_TYPE_CLASS;
        cppType->valuetype = isValueType;
        cppType->data.typeHandle = (Il2CppMetadataTypeHandle)&cur;
        cur.byvalTypeIndex = AddIl2CppTypeCache(cppType);

        if (MetadataUtil::IsInterface(cur.flags))
        {
            cur.interfaceOffsetsStart = EncodeWithIndex(0);
            cur.interface_offsets_count = 0;
            cur.vtableStart = EncodeWithIndex(0);
            cur.vtable_count = 0;
        }
        else
        {
            cur.interfaceOffsetsStart = 0;
            cur.interface_offsets_count = 0;
            cur.vtableStart = 0;
            cur.vtable_count = 0;
        }
    }
}

void InterpreterImage::InitTypeDefs_1()
{
    const Table& typeDefTb = _rawImage->GetTable(TableType::TYPEDEF);
    for (uint32_t i = 0, n = typeDefTb.rowNum; i < n; i++)
    {
        Il2CppTypeDefinition& last = _typesDefines[i > 0 ? i - 1 : 0];
        Il2CppTypeDefinition& cur = _typesDefines[i];
        Il2CppMetadataTypeHandle curTypeHandle = (Il2CppMetadataTypeHandle)&cur;
        uint32_t rowIndex = i + 1;
        TbTypeDef data = _rawImage->ReadTypeDef(rowIndex); // token from 1

        cur.flags = data.flags;
        cur.nameIndex = EncodeWithIndex(data.typeName);
        cur.namespaceIndex = EncodeWithIndex(data.typeNamespace);

        cur.fieldStart = EncodeWithIndex(data.fieldList - 1);
        cur.methodStart = EncodeWithIndex(data.methodList - 1);

        if (i > 0)
        {
            last.field_count = (uint16_t)(cur.fieldStart - last.fieldStart);
            last.method_count = (uint16_t)(cur.methodStart - last.methodStart);
        }
        if (i == n - 1)
        {
            cur.field_count = (uint16_t)(_rawImage->GetTableRowNum(TableType::FIELD) - MetadataIndex::DecodeMetadataIndex(cur.fieldStart));
            cur.method_count = (uint16_t)(_rawImage->GetTableRowNum(TableType::METHOD) - MetadataIndex::DecodeMetadataIndex(cur.methodStart));
        }

        if (data.extends != 0)
        {
            const Il2CppType* parentType =
                ReadTypeFromToken(GetGenericContainerByTypeHandle(curTypeHandle), nullptr, TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexTableType(data.extends),
                                  TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexRowIndex(data.extends));

            bool isEnumType = false;
            if (parentType->type == IL2CPP_TYPE_CLASS || parentType->type == IL2CPP_TYPE_VALUETYPE)
            {
                HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(parentDef, parentType->data.typeHandle);
                // FIXE ME . check mscorelib
                const char* parentNs = interop::Il2CppApi::GetCStringFromIndex(parentDef->namespaceIndex);
                if (std::strcmp(parentNs, "System") == 0)
                {
                    const char* parentName = interop::Il2CppApi::GetCStringFromIndex(parentDef->nameIndex);
                    if (std::strcmp(parentName, "Enum") == 0)
                    {
                        cur.bitfield |= (1 << (interop::kBitIsValueType - 1));
                        cur.bitfield |= (1 << (interop::kBitIsEnum - 1));
                        isEnumType = true;
                    }
                    else if (std::strcmp(parentName, "ValueType") == 0)
                    {
                        cur.bitfield |= (1 << (interop::kBitIsValueType - 1));
                    }
                }
            }
#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
            cur.parentIndex = !isEnumType ? AddIl2CppTypeCache(parentType) : kInvalidIndex;
#else
            cur.parentIndex = AddIl2CppTypeCache(parentType);
#endif
        }
        else
        {
            cur.parentIndex = kInvalidIndex;
        }
    }
}

void InterpreterImage::ComputeHasFinalizer(Il2CppMetadataTypeHandle typeHandle, std::vector<bool>& computFlags)
{
    if (!MetadataUtil::IsInterpreterTypeHandle(typeHandle))
    {
        return;
    }
    Il2CppTypeDefinition& typeDef = *const_cast<Il2CppTypeDefinition*>(interop::MetadataCompat::GetInterpreterTypeDefinitionFromTypeHandle(typeHandle));
    if (MetadataIndex::DecodeImageIndex(typeDef.byvalTypeIndex) != GetIndex())
    {
        return;
    }
    uint32_t typeIndex = GetTypeRawIndex(typeHandle);
    if (computFlags[typeIndex])
    {
        return;
    }
    computFlags[typeIndex] = true;
    if (typeDef.bitfield & (1 << (interop::kBitHasFinalizer - 1)))
    {
        return;
    }
    if (typeDef.parentIndex != kInvalidIndex)
    {
        const Il2CppType* parentType = MetadataUtil::GetParentIl2CppTypeFromTypeHandle(typeHandle);
        Il2CppMetadataTypeHandle parentTypeHandle = metadata::MetadataUtil::GetUnderlyingTypeHandle(parentType);

        ComputeHasFinalizer(parentTypeHandle, computFlags);
        HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(parentDef, parentTypeHandle);
        if (parentDef->bitfield & (1 << (interop::kBitHasFinalizer - 1)))
        {
            typeDef.bitfield |= (1 << (interop::kBitHasFinalizer - 1));
        }
    }
}

void InterpreterImage::InitHasFinalizers()
{
    const Table& typeDefTb = _rawImage->GetTable(TableType::TYPEDEF);
    std::vector<bool> computFlags(typeDefTb.rowNum, false);
    for (uint32_t i = 0, n = typeDefTb.rowNum; i < n; i++)
    {
        Il2CppTypeDefinition& cur = _typesDefines[i];
        ComputeHasFinalizer((Il2CppMetadataTypeHandle)&cur, computFlags);
    }
}

void InterpreterImage::InitTypeDefs_2()
{
    const Table& typeDefTb = _rawImage->GetTable(TableType::TYPEDEF);
    for (uint32_t i = 0, n = typeDefTb.rowNum; i < n; i++)
    {
        TbTypeDef data = _rawImage->ReadTypeDef(i + 1); // token from 1

        Il2CppTypeDefinition& last = _typesDefines[i > 0 ? i - 1 : 0];
        Il2CppTypeDefinition& cur = _typesDefines[i];
        uint32_t typeIndex = i; // type index start from 0, diff with field index ...

        // enum element_type ==
        if (MetadataUtil::IsEnumType(cur))
        {
#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
            cur.parentIndex = _fieldDetails[MetadataIndex::DecodeMetadataIndex(cur.fieldStart)].fieldDef.typeIndex;
#else
            cur.elementTypeIndex = _fieldDetails[MetadataIndex::DecodeMetadataIndex(cur.fieldStart)].fieldDef.typeIndex;
#endif
        }

        auto classLayoutRow = _classLayouts.find(typeIndex);
        uint16_t packingSize = 0;
        if (classLayoutRow != _classLayouts.end())
        {
            auto& layoutData = classLayoutRow->second;
            packingSize = layoutData.packingSize;
        }
        else
        {
            cur.bitfield |= (1 << (interop::kClassSizeIsDefault - 1));
        }
        if (packingSize != 0)
        {
            interop::PackingSize packingSizeEnum = interop::Il2CppApi::ConvertPackingSizeToEnum(static_cast<uint8_t>(packingSize));
            cur.bitfield |= ((uint32_t)packingSizeEnum << (interop::kPackingSize - 1));
            cur.bitfield |= ((uint32_t)packingSizeEnum << (interop::kSpecifiedPackingSize - 1));
        }
        else
        {
            cur.bitfield |= (1 << (interop::kPackingSizeIsDefault - 1));
        }
    }
}

void InterpreterImage::InitParamDefs()
{
    const Table& tb = _rawImage->GetTable(TableType::PARAM);

    // extra 16 for not name params
    _params.reserve(tb.rowNum + 16);
    _paramRawIndex2ActualParamIndex = new std::vector<TypeIndex>(tb.rowNum);
    // for (uint32_t i = 0; i < tb.rowNum; i++)
    //{
    //	uint32_t rowIndex = i + 1;
    //	Il2CppParameterDefinition& pd = _params[i].paramDef;
    //	TbParam data = _rawImage->ReadParam(rowIndex);

    //	pd.nameIndex = EncodeWithIndex(data.name);
    //	pd.token = TokenUtil::EncodeToken(TableType::PARAM, rowIndex);
    //	// pd.typeIndex 在InitMethodDefs中解析signature后填充。
    //}
}

void InterpreterImage::InitFieldDefs()
{
    const Table& fieldTb = _rawImage->GetTable(TableType::FIELD);
    _fieldDetails.resize(fieldTb.rowNum);

    for (size_t i = 0; i < _typesDefines.size(); i++)
    {
        Il2CppTypeDefinition& typeDef = _typesDefines[i];
        uint32_t start = MetadataIndex::DecodeMetadataIndex(typeDef.fieldStart);
        for (uint32_t k = 0; k < typeDef.field_count; k++)
        {
            FieldDetail& fd = _fieldDetails[start + k];
            fd.typeDefIndex = (uint32_t)i;
        }
    }

    for (uint32_t i = 0, n = fieldTb.rowNum; i < n; i++)
    {
        FieldDetail& fd = _fieldDetails[i];
        Il2CppFieldDefinition& cur = fd.fieldDef;

        fd.offset = 0;
        fd.defaultValueIndex = kDefaultValueIndexNull;

        uint32_t rowIndex = i + 1;
        TbField data = _rawImage->ReadField(rowIndex);

        BlobReader br = _rawImage->GetBlobReaderByRawIndex(data.signature);
        FieldRefSig frs;
        ReadFieldRefSig(br, GetGenericContainerByTypeDefRawIndex(MetadataIndex::DecodeMetadataIndex(fd.typeDefIndex)), frs);
        if (data.flags != 0)
        {
            Il2CppType typeWithAttrs = *frs.type;
            typeWithAttrs.attrs = data.flags;
            frs.type = MetadataPool::GetPooledIl2CppType(typeWithAttrs);
        }

        // cur = {};
        cur.nameIndex = EncodeWithIndex(data.name);
        cur.token = TokenUtil::EncodeToken(TableType::FIELD, rowIndex);
        cur.typeIndex = AddIl2CppTypeCache(frs.type);
    }
}

void InterpreterImage::InitFieldLayouts()
{
    const Table& tb = _rawImage->GetTable(TableType::FIELDLAYOUT);
    for (uint32_t i = 0; i < tb.rowNum; i++)
    {
        TbFieldLayout data = _rawImage->ReadFieldLayout(i + 1);
        _fieldDetails[data.field - 1].offset = sizeof(Il2CppObject) + data.offset;
    }
}

void InterpreterImage::InitFieldRVAs()
{
    const Table& tb = _rawImage->GetTable(TableType::FIELDRVA);
    for (uint32_t i = 0; i < tb.rowNum; i++)
    {
        TbFieldRVA data = _rawImage->ReadFieldRVA(i + 1);
        FieldDetail& fd = _fieldDetails[data.field - 1];
        fd.defaultValueIndex = (uint32_t)_fieldDefaultValues.size();

        Il2CppFieldDefaultValue fdv = {};
        fdv.fieldIndex = data.field - 1;
        fdv.typeIndex = fd.fieldDef.typeIndex;

        uint32_t dataImageOffset = (uint32_t)-1;
        bool ret = _rawImage->TranslateRVAToImageOffset(data.rva, dataImageOffset);
        IL2CPP_ASSERT(ret);
        fdv.dataIndex = (DefaultValueDataIndex)EncodeWithIndex(EncodeWithBlobSource(dataImageOffset, BlobSource::RAW_IMAGE));
        _fieldDefaultValues.push_back(fdv);
    }
}

void InterpreterImage::InitBlittables()
{
    const Table& typeDefTb = _rawImage->GetTable(TableType::TYPEDEF);

    std::vector<bool> computFlags(typeDefTb.rowNum, false);

    for (uint32_t i = 0, n = typeDefTb.rowNum; i < n; i++)
    {
        ComputeBlittable((Il2CppMetadataTypeHandle)&_typesDefines[i], computFlags);
    }
}

void InterpreterImage::ComputeBlittable(Il2CppMetadataTypeHandle typeHandle, std::vector<bool>& computFlags)
{
    if (!MetadataUtil::IsInterpreterTypeHandle(typeHandle))
    {
        return;
    }
    Il2CppTypeDefinition& typeDef = *const_cast<Il2CppTypeDefinition*>(interop::MetadataCompat::GetInterpreterTypeDefinitionFromTypeHandle(typeHandle));
    if (MetadataIndex::DecodeImageIndex(typeDef.byvalTypeIndex) != GetIndex())
    {
        return;
    }
    uint32_t typeIndex = GetTypeRawIndex(typeHandle);
    if (computFlags[typeIndex])
    {
        return;
    }
    computFlags[typeIndex] = true;

    const Il2CppType* type = GetIl2CppTypeFromRawIndex(MetadataIndex::DecodeMetadataIndex(typeDef.byvalTypeIndex));

    const char* typeName = interop::Il2CppApi::GetCStringFromIndex(typeDef.nameIndex);

    bool blittable = false;
    if (type->type == IL2CPP_TYPE_VALUETYPE)
    {
        blittable = true;
        for (int i = 0; i < typeDef.field_count; i++)
        {
            const Il2CppFieldDefinition& field = *GetFieldDefinitionFromRawIndex(MetadataIndex::DecodeMetadataIndex(typeDef.fieldStart + i));
            const Il2CppType* fieldType = il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(field.typeIndex);
            if (!hybridclr::metadata::MetadataUtil::IsInstanceField(fieldType))
            {
                continue;
            }

            switch (fieldType->type)
            {
            case IL2CPP_TYPE_BOOLEAN:
            case IL2CPP_TYPE_CHAR:
            case IL2CPP_TYPE_I1:
            case IL2CPP_TYPE_U1:
            case IL2CPP_TYPE_I2:
            case IL2CPP_TYPE_U2:
            case IL2CPP_TYPE_I4:
            case IL2CPP_TYPE_U4:
            case IL2CPP_TYPE_I:
            case IL2CPP_TYPE_U:
            case IL2CPP_TYPE_I8:
            case IL2CPP_TYPE_U8:
            case IL2CPP_TYPE_R4:
            case IL2CPP_TYPE_R8:
            case IL2CPP_TYPE_PTR:
            case IL2CPP_TYPE_FNPTR:
            {
                break;
            }
            case IL2CPP_TYPE_VALUETYPE:
            {
                Il2CppMetadataTypeHandle fieldTypeHandle = fieldType->data.typeHandle;
                ComputeBlittable(fieldTypeHandle, computFlags);
                HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(fieldTypeDef, fieldTypeHandle);
                blittable = fieldTypeDef->bitfield & (1 << (interop::kBitIsBlittable - 1));
                break;
            }
            default:
            {
                blittable = false;
            }
            }
            if (!blittable)
            {
                break;
            }
        }
    }
    if (blittable)
    {
        typeDef.bitfield |= (1 << (interop::kBitIsBlittable - 1));
    }
}

DefaultValueDataIndex InterpreterImage::ConvertConstValue(CustomAttributeDataWriter& writer, uint32_t blobIndex, const Il2CppType* type)
{
    Il2CppTypeEnum ttype = type->type;
    if (ttype == IL2CPP_TYPE_CLASS)
    {
        return kDefaultValueIndexNull;
    }

    DefaultValueIndex retIndex = EncodeWithIndex(EncodeWithBlobSource((DefaultValueIndex)writer.Size(), BlobSource::CONVERTED_IL2CPP_FORMAT));

    BlobReader reader = _rawImage->GetBlobReaderByRawIndex(blobIndex);
    switch (type->type)
    {
    case IL2CPP_TYPE_BOOLEAN:
    case IL2CPP_TYPE_I1:
    case IL2CPP_TYPE_U1:
    {
        writer.Write(reader, 1);
        break;
    }
    case IL2CPP_TYPE_CHAR:
    case IL2CPP_TYPE_I2:
    case IL2CPP_TYPE_U2:
    {
        writer.Write(reader, 2);
        break;
    }
    case IL2CPP_TYPE_I4:
    {
        writer.WriteCompressedInt32((int32_t)reader.Read32());
        break;
    }
    case IL2CPP_TYPE_U4:
    {
        writer.WriteCompressedUint32(reader.Read32());
        break;
    }
    case IL2CPP_TYPE_R4:
    {
        writer.Write(reader, 4);
        break;
    }
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
    case IL2CPP_TYPE_R8:
    {
        writer.Write(reader, 8);
        break;
    }
    case IL2CPP_TYPE_STRING:
    {
        std::string str = il2cpp::utils::StringUtils::Utf16ToUtf8((const Il2CppChar*)reader.GetData(), reader.GetLength() / 2);
        writer.WriteCompressedInt32((int32_t)str.length());
        writer.WriteBytes((const uint8_t*)str.c_str(), (int32_t)str.length());
        break;
    }
    default:
    {
        utils::ExceptionUtil::RaiseExecutionEngineException("not supported const type");
    }
    }

    return retIndex;
}

void InterpreterImage::InitConsts()
{
    const Table& tb = _rawImage->GetTable(TableType::CONSTANT);
    for (uint32_t i = 0; i < tb.rowNum; i++)
    {
        TbConstant data = _rawImage->ReadConstant(i + 1);
        TableType parentType = TokenUtil::DecodeHasConstantType(data.parent);
        uint32_t rowIndex = TokenUtil::DecodeHashConstantIndex(data.parent);

        Il2CppType tempType = {};
        tempType.type = (Il2CppTypeEnum)data.type;
        const Il2CppType& type = *MetadataPool::GetPooledIl2CppType(tempType);
        TypeIndex dataTypeIndex = AddIl2CppTypeCache(&type);
        switch (parentType)
        {
        case TableType::FIELD:
        {
            FieldDetail& fd = _fieldDetails[rowIndex - 1];
            fd.defaultValueIndex = (uint32_t)_fieldDefaultValues.size();

            Il2CppFieldDefaultValue fdv = {};
            fdv.fieldIndex = rowIndex - 1;
            fdv.typeIndex = dataTypeIndex;
            fdv.dataIndex = ConvertConstValue(_constValues, data.value, &type);
            _fieldDefaultValues.push_back(fdv);
            break;
        }
        case TableType::PARAM:
        {
            int32_t actualIndex = (*_paramRawIndex2ActualParamIndex)[rowIndex - 1];
            ParamDetail& fd = _params[actualIndex];
            fd.defaultValueIndex = (uint32_t)_paramDefaultValues.size();

            Il2CppParameterDefaultValue pdv = {};
            pdv.typeIndex = dataTypeIndex;
            pdv.parameterIndex = fd.parameterIndex;
            pdv.dataIndex = ConvertConstValue(_constValues, data.value, &type);
            _paramDefaultValues.push_back(pdv);
            break;
        }
        case TableType::PROPERTY:
        {
            utils::ExceptionUtil::RaiseNotSupportedException("not support property const");
            break;
        }
        default:
        {
            utils::ExceptionUtil::RaiseExecutionEngineException("not support const TableType");
            break;
        }
        }
    }
}

void InterpreterImage::InitCustomAttributes()
{
    const Table& tb = _rawImage->GetTable(TableType::CUSTOMATTRIBUTE);
    _tokenCustomAttributes.reserve(tb.rowNum);

    uint32_t threadStaticMethodToken = 0;
    Il2CppCustomAttributeDataRange* curTypeRange = nullptr;
    for (uint32_t rowIndex = 1; rowIndex <= tb.rowNum; rowIndex++)
    {
        TbCustomAttribute data = _rawImage->ReadCustomAttribute(rowIndex);
        TableType parentType = TokenUtil::DecodeHasCustomAttributeCodedIndexTableType(data.parent);
        uint32_t parentRowIndex = TokenUtil::DecodeHasCustomAttributeCodedIndexRowIndex(data.parent);
        uint32_t token = TokenUtil::EncodeToken(parentType, parentRowIndex);
        if (curTypeRange == nullptr || curTypeRange->token != token)
        {
            IL2CPP_ASSERT(_tokenCustomAttributes.find(token) == _tokenCustomAttributes.end());
            int32_t attributeStartIndex = EncodeWithIndex((int32_t)_customAttribues.size());
            int32_t handleIndex = (int32_t)_customAttributeHandles.size();
            _tokenCustomAttributes[token] = {(int32_t)EncodeWithIndex(handleIndex), false, nullptr, nullptr};
            _customAttributeHandles.push_back({token, (uint32_t)attributeStartIndex});
            curTypeRange = &_customAttributeHandles[handleIndex];
        }
        TableType ctorMethodTableType = TokenUtil::DecodeCustomAttributeTypeCodedIndexTableType(data.type);
        uint32_t ctorMethodRowIndex = TokenUtil::DecodeCustomAttributeTypeCodedIndexRowIndex(data.type);
        uint32_t ctorMethodToken = TokenUtil::EncodeToken(ctorMethodTableType, ctorMethodRowIndex);
        // CustomAttribute ca = { ctorMethodToken, data.value };
        // ca.value = data.value;
        // ReadMethodRefInfoFromToken(nullptr, nullptr, , ca.attrCtorMethod);
        _customAttribues.push_back({ctorMethodToken, data.value});

        if (parentType == TableType::FIELD)
        {
            // try set thread static flags
            if (threadStaticMethodToken == 0)
            {
                if (IsThreadStaticCtorToken(ctorMethodTableType, ctorMethodRowIndex))
                {
                    threadStaticMethodToken = ctorMethodToken;
                }
            }
            if (ctorMethodToken == threadStaticMethodToken)
            {
                IL2CPP_ASSERT(threadStaticMethodToken != 0);
                _fieldDetails[parentRowIndex - 1].offset = THREAD_LOCAL_STATIC_MASK;
            }
        }
    }
    IL2CPP_ASSERT(_tokenCustomAttributes.size() == _customAttributeHandles.size());
    // add extra Il2CppCustomAttributeDataRange for compute count
    _customAttributeHandles.push_back({0, EncodeWithIndex((int32_t)_customAttribues.size())});
}

void InterpreterImage::InitCustomAttributeData(CustomAttributesInfo& cai, const Il2CppCustomAttributeDataRange& dataRange)
{
    il2cpp::os::FastAutoLock metaLock(&il2cpp::vm::g_MetadataLock);
    if (cai.inited)
    {
        return;
    }
    BuildCustomAttributesData(cai, dataRange);
    il2cpp::os::Atomic::FullMemoryBarrier();
    cai.inited = true;
}

void InterpreterImage::BuildCustomAttributesData(CustomAttributesInfo& cai, const Il2CppCustomAttributeDataRange& curTypeRange)
{
    hybridclr::interp::InterpImageOfCurrentConstructingCustomAttributeScope scope(interp::MachineState::GetCurrentThreadMachineState(), this->_il2cppImage);
    _il2cppFormatCustomDataBlob.Reset();
    const Il2CppCustomAttributeDataRange& nextTypeRange = *(&curTypeRange + 1);
    uint32_t attrCount = nextTypeRange.startOffset - curTypeRange.startOffset;
    IL2CPP_ASSERT(attrCount > 0 && attrCount < 1024);
    _il2cppFormatCustomDataBlob.WriteAttributeCount(attrCount);
    int32_t attrStartOffset = MetadataIndex::DecodeMetadataIndex(curTypeRange.startOffset);
    int32_t methodIndexDataOffset = _il2cppFormatCustomDataBlob.Size();
    _il2cppFormatCustomDataBlob.Skip(attrCount * sizeof(int32_t));
    for (uint32_t i = 0; i < attrCount; i++)
    {
        const CustomAttribute& ca = _customAttribues[attrStartOffset + (int32_t)i];
        MethodRefInfo mri = {};
        ReadMethodRefInfoFromToken(nullptr, nullptr, TokenUtil::DecodeTokenTableType(ca.ctorMethodToken), TokenUtil::DecodeTokenRowIndex(ca.ctorMethodToken),
                                   mri);
        const MethodInfo* ctorMethod = MemberResolve::GetMethodInfoFromMethodDef(mri.containerType, mri.methodHandle);
        MethodIndex ctorIndex = interop::Il2CppApi::GetMethodIndexFromMethodHandle(mri.methodHandle);
        _il2cppFormatCustomDataBlob.WriteMethodIndex(methodIndexDataOffset, ctorIndex);
        methodIndexDataOffset += sizeof(int32_t);
        if (ca.value != 0)
        {
            BlobReader reader = _rawImage->GetBlobReaderByRawIndex(ca.value);
            ConvertILCustomAttributeData2Il2CppFormat(ctorMethod, reader);
        }
        else
        {
            _il2cppFormatCustomDataBlob.WriteCompressedUint32(0);
            _il2cppFormatCustomDataBlob.WriteCompressedUint32(0);
            _il2cppFormatCustomDataBlob.WriteCompressedUint32(0);
        }
    }
    void* resultData = HYBRIDCLR_MALLOC(_il2cppFormatCustomDataBlob.Size());
    std::memcpy(resultData, _il2cppFormatCustomDataBlob.Data(), _il2cppFormatCustomDataBlob.Size());
    cai.dataStartPtr = resultData;
    cai.dataEndPtr = (uint8_t*)resultData + _il2cppFormatCustomDataBlob.Size();
}

void InterpreterImage::WriteTypeIndex(CustomAttributeDataWriter& writer, const Il2CppType* type)
{
    int32_t typeIndex;
    if (type->type == IL2CPP_TYPE_CLASS || type->type == IL2CPP_TYPE_VALUETYPE)
    {
        HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, type->data.typeHandle)
        typeIndex = typeDef->byvalTypeIndex;
    }
    else
    {
        typeIndex = AddIl2CppTypeCache(type);
    }
    writer.WriteCompressedInt32(typeIndex);
}

void InterpreterImage::WriteEncodeTypeEnum(CustomAttributeDataWriter& writer, const Il2CppType* type)
{
    Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
    if (type->type == IL2CPP_TYPE_ENUM || klass->enumtype)
    {
        writer.WriteByte((byte)IL2CPP_TYPE_ENUM);
        WriteTypeIndex(writer, type);
    }
    else if (klass == il2cpp_defaults.systemtype_class)
    {
        writer.WriteByte((byte)IL2CPP_TYPE_IL2CPP_TYPE_INDEX);
    }
    else
    {
        writer.WriteByte((uint8_t)type->type);
    }
}

void InterpreterImage::ConvertBoxedValue(CustomAttributeDataWriter& writer, BlobReader& reader, bool writeType)
{
    uint64_t obj = 0;
    Il2CppType kind = {};
    ReadCustomAttributeFieldOrPropType(reader, kind);
    ConvertFixedArg(writer, reader, &kind, true);
}

void InterpreterImage::ConvertSystemType(CustomAttributeDataWriter& writer, BlobReader& reader, bool writeType)
{
    if (writeType)
    {
        writer.WriteByte((byte)IL2CPP_TYPE_IL2CPP_TYPE_INDEX);
    }
    Il2CppString* fullName = ReadSerString(reader);
    if (!fullName)
    {
        writer.WriteCompressedInt32(-1);
        return;
    }
    Il2CppReflectionType* type = interop::Il2CppApi::GetReflectionTypeFromName(fullName);
    if (!type)
    {
        std::string stdTypeName = il2cpp::utils::StringUtils::Utf16ToUtf8(fullName->chars);
        TEMP_FORMAT(errMsg, "CustomAttribute fixed arg type:System.Type fullName:'%s' not find", stdTypeName.c_str());
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetTypeLoadException(errMsg));
    }
    WriteTypeIndex(writer, type->type);
}

void InterpreterImage::ConvertFixedArg(CustomAttributeDataWriter& writer, BlobReader& reader, const Il2CppType* type, bool writeType)
{
    switch (type->type)
    {
    case IL2CPP_TYPE_BOOLEAN:
    case IL2CPP_TYPE_I1:
    case IL2CPP_TYPE_U1:
    {
        if (writeType)
        {
            writer.WriteByte((uint8_t)type->type);
        }
        writer.Write(reader, 1);
        break;
    }
    case IL2CPP_TYPE_CHAR:
    case IL2CPP_TYPE_I2:
    case IL2CPP_TYPE_U2:
    {
        if (writeType)
        {
            writer.WriteByte((uint8_t)type->type);
        }
        writer.Write(reader, 2);
        break;
    }
    case IL2CPP_TYPE_I4:
    {
        if (writeType)
        {
            writer.WriteByte((uint8_t)type->type);
        }
        writer.WriteCompressedInt32((int32_t)reader.Read32());
        break;
    }
    case IL2CPP_TYPE_U4:
    {
        if (writeType)
        {
            writer.WriteByte((uint8_t)type->type);
        }
        writer.WriteCompressedUint32(reader.Read32());
        break;
    }
    case IL2CPP_TYPE_R4:
    {
        if (writeType)
        {
            writer.WriteByte((uint8_t)type->type);
        }
        writer.Write(reader, 4);
        break;
    }
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
    case IL2CPP_TYPE_R8:
    {
        if (writeType)
        {
            writer.WriteByte((uint8_t)type->type);
        }
        writer.Write(reader, 8);
        break;
    }
    case IL2CPP_TYPE_SZARRAY:
    {
        if (writeType)
        {
            writer.WriteByte((uint8_t)type->type);
        }
        int32_t numElem = (int32_t)reader.Read32();
        writer.WriteCompressedInt32(numElem);
        if (numElem != -1)
        {
            // Il2CppType kind = {};
            // ReadCustomAttributeFieldOrPropType(reader, kind);
            const Il2CppType* eleType = type->data.type;
            WriteEncodeTypeEnum(writer, eleType);
            if (eleType->type == IL2CPP_TYPE_OBJECT)
            {
                // kArrayTypeWithDifferentElements
                writer.WriteByte(1);
                for (uint16_t i = 0; i < numElem; i++)
                {
                    ConvertBoxedValue(writer, reader, false);
                }
            }
            else
            {
                // all element type is same.
                writer.WriteByte(0);
                for (uint16_t i = 0; i < numElem; i++)
                {
                    ConvertFixedArg(writer, reader, eleType, false);
                }
            }
        }
        break;
    }
    case IL2CPP_TYPE_STRING:
    {
        if (writeType)
        {
            writer.WriteByte((uint8_t)type->type);
        }
        byte b = reader.PeekByte();
        if (b == 0xFF)
        {
            reader.SkipByte();
            writer.WriteCompressedInt32(-1);
        }
        else if (b == 0)
        {
            reader.SkipByte();
            writer.WriteCompressedInt32(0);
        }
        else
        {
            const byte* beginDataPtr = reader.GetDataOfReadPosition();
            uint32_t len = reader.ReadCompressedUint32();
            writer.WriteCompressedInt32((int32_t)len);
            writer.WriteBytes(reader.GetDataOfReadPosition(), len);
            reader.SkipBytes(len);
        }
        break;
    }
    case IL2CPP_TYPE_OBJECT:
    {
        ConvertBoxedValue(writer, reader, writeType);
        break;
    }
    case IL2CPP_TYPE_CLASS:
    {
        Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
        if (!klass)
        {
            utils::ExceptionUtil::RaiseExecutionEngineException("type not find");
        }
        if (klass == il2cpp_defaults.object_class)
        {
            ConvertBoxedValue(writer, reader, writeType);
        }
        else if (klass == il2cpp_defaults.systemtype_class)
        {
            ConvertSystemType(writer, reader, writeType);
        }
        else
        {
            TEMP_FORMAT(errMsg, "fixed arg type:%s.%s not support", klass->namespaze, klass->name);
            utils::ExceptionUtil::RaiseNotSupportedException(errMsg);
        }
        break;
    }
    case IL2CPP_TYPE_VALUETYPE:
    {
        Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
        if (writeType)
        {
            writer.WriteByte((byte)IL2CPP_TYPE_ENUM);
            WriteTypeIndex(writer, type);
        }
        ConvertFixedArg(writer, reader, &klass->element_class->byval_arg, false);
        break;
    }
    case IL2CPP_TYPE_SYSTEM_TYPE:
    {
        ConvertSystemType(writer, reader, true);
        break;
    }
    case IL2CPP_TYPE_BOXED_OBJECT:
    {
        uint8_t fieldOrPropType = reader.ReadByte();
        IL2CPP_ASSERT(fieldOrPropType == 0x51);
        ConvertBoxedValue(writer, reader, writeType);
        break;
    }
    case IL2CPP_TYPE_ENUM:
    {
        Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
        IL2CPP_ASSERT(klass->enumtype);
        if (writeType)
        {
            WriteTypeIndex(writer, type);
        }
        ConvertFixedArg(writer, reader, &klass->element_class->byval_arg, false);
        break;
    }
    default:
    {
        utils::ExceptionUtil::RaiseExecutionEngineException("not support fixed argument type");
    }
    }
}

void InterpreterImage::GetFieldDeclaringTypeIndexAndFieldIndexByName(Il2CppMetadataTypeHandle declaringTypeHandle, const char* name, int32_t& typeIndex,
                                                                     int32_t& fieldIndex)
{
    Il2CppClass* klass = il2cpp::vm::GlobalMetadata::GetTypeInfoFromHandle(declaringTypeHandle);
    FieldInfo* field = il2cpp::vm::Class::GetFieldFromName(klass, name);
    if (!field)
    {
        utils::ExceptionUtil::RaiseExecutionEngineException("GetFieldDeclaringTypeIndexAndFieldIndexByName can't find field");
    }
    if (field->parent == klass)
    {
        typeIndex = kTypeDefinitionIndexInvalid;
    }
    else
    {
        klass = field->parent;
        if (klass->generic_class)
        {
            utils::ExceptionUtil::RaiseExecutionEngineException(
                "GetFieldDeclaringTypeIndexAndFieldIndexByName doesn't support field of generic CustomAttribute");
        }
        typeIndex = interop::Il2CppApi::GetTypeDefinitionIndexFromTypeHandle(klass->typeMetadataHandle);
    }
    fieldIndex = (int32_t)(field - klass->fields);
}

void InterpreterImage::GetPropertyDeclaringTypeIndexAndPropertyIndexByName(Il2CppMetadataTypeHandle declaringTypeHandle, const char* name, int32_t& typeIndex,
                                                                           int32_t& fieldIndex)
{
    Il2CppClass* klass = il2cpp::vm::GlobalMetadata::GetTypeInfoFromHandle(declaringTypeHandle);
    const PropertyInfo* propertyInfo = il2cpp::vm::Class::GetPropertyFromName(klass, name);
    if (!propertyInfo)
    {
        utils::ExceptionUtil::RaiseExecutionEngineException("GetFieldDeclaringTypeIndexAndFieldIndexByName can't find field");
    }
    if (propertyInfo->parent == klass)
    {
        typeIndex = kTypeDefinitionIndexInvalid;
    }
    else
    {
        klass = propertyInfo->parent;
        if (klass->generic_class)
        {
            utils::ExceptionUtil::RaiseExecutionEngineException(
                "GetPropertyDeclaringTypeIndexAndPropertyIndexByName doesn't support field of generic CustomAttribute");
        }
        typeIndex = interop::Il2CppApi::GetTypeDefinitionIndexFromTypeHandle(klass->typeMetadataHandle);
    }
#if HYBRIDCLR_TUANJIE_VERSION
    fieldIndex = -1;
    for (int32_t i = 0; i < klass->property_count; i++)
    {
        if (klass->properties[i] == propertyInfo)
        {
            fieldIndex = i;
            break;
            ;
        }
    }
    IL2CPP_ASSERT(fieldIndex != -1);
#else
    fieldIndex = (int32_t)(propertyInfo - (const PropertyInfo*)klass->properties);
#endif
}

void InterpreterImage::ConvertILCustomAttributeData2Il2CppFormat(const MethodInfo* ctorMethod, BlobReader& reader)
{
    uint16_t prolog = reader.Read16();
    IL2CPP_ASSERT(prolog == 0x0001);
    IL2CPP_ASSERT(!ctorMethod->is_generic);

    _tempCtorArgBlob.Reset();
    for (uint16_t i = 0; i < ctorMethod->parameters_count; i++)
    {
        const Il2CppType* paramType = ctorMethod->parameters[i];
        ConvertFixedArg(_tempCtorArgBlob, reader, paramType, true);
    }

    uint16_t numNamed = reader.Read16();

    uint32_t fieldCount = 0;
    uint32_t propertyCount = 0;
    _tempFieldBlob.Reset();
    _tempPropertyBlob.Reset();

    const Il2CppMetadataTypeHandle declaringTypeHandle = MetadataUtil::GetUnderlyingTypeHandle(&ctorMethod->klass->byval_arg);
    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(declaringType, declaringTypeHandle);
    for (uint16_t idx = 0; idx < numNamed; idx++)
    {
        byte fieldOrPropTypeTag = reader.ReadByte();
        IL2CPP_ASSERT(fieldOrPropTypeTag == 0x53 || fieldOrPropTypeTag == 0x54);
        Il2CppType fieldOrPropType = {};
        ReadCustomAttributeFieldOrPropType(reader, fieldOrPropType);
        Il2CppString* fieldOrPropName = ReadSerString(reader);
        std::string stdStrName = il2cpp::utils::StringUtils::Utf16ToUtf8(fieldOrPropName->chars);
        const char* cstrName = stdStrName.c_str();
        int32_t fieldOrPropertyDeclaringTypeIndex = kTypeIndexInvalid;
        int32_t fieldOrPropertyIndex = 0;
        if (fieldOrPropTypeTag == 0x53)
        {
            ++fieldCount;
            ConvertFixedArg(_tempFieldBlob, reader, &fieldOrPropType, true);
            GetFieldDeclaringTypeIndexAndFieldIndexByName(declaringTypeHandle, cstrName, fieldOrPropertyDeclaringTypeIndex, fieldOrPropertyIndex);
            if (fieldOrPropertyDeclaringTypeIndex == kTypeDefinitionIndexInvalid)
            {
                _tempFieldBlob.WriteCompressedInt32(fieldOrPropertyIndex);
            }
            else
            {
                _tempFieldBlob.WriteCompressedInt32(-fieldOrPropertyIndex - 1);
                _tempFieldBlob.WriteCompressedUint32(fieldOrPropertyDeclaringTypeIndex);
            }
        }
        else
        {
            ++propertyCount;
            ConvertFixedArg(_tempPropertyBlob, reader, &fieldOrPropType, true);
            GetPropertyDeclaringTypeIndexAndPropertyIndexByName(declaringTypeHandle, cstrName, fieldOrPropertyDeclaringTypeIndex, fieldOrPropertyIndex);
            if (fieldOrPropertyDeclaringTypeIndex == kTypeDefinitionIndexInvalid)
            {
                _tempPropertyBlob.WriteCompressedInt32(fieldOrPropertyIndex);
            }
            else
            {
                _tempPropertyBlob.WriteCompressedInt32(-fieldOrPropertyIndex - 1);
                _tempPropertyBlob.WriteCompressedUint32(fieldOrPropertyDeclaringTypeIndex);
            }
        }
    }
    _il2cppFormatCustomDataBlob.WriteCompressedUint32(ctorMethod->parameters_count);
    _il2cppFormatCustomDataBlob.WriteCompressedUint32(fieldCount);
    _il2cppFormatCustomDataBlob.WriteCompressedUint32(propertyCount);
    _il2cppFormatCustomDataBlob.Write(_tempCtorArgBlob);
    _il2cppFormatCustomDataBlob.Write(_tempFieldBlob);
    _il2cppFormatCustomDataBlob.Write(_tempPropertyBlob);
}

void InterpreterImage::InitModuleRefs()
{
    const Table& moduleRefTb = _rawImage->GetTable(TableType::MODULEREF);
    _moduleRefs.reserve(moduleRefTb.rowNum);
    for (uint32_t rid = 1; rid <= moduleRefTb.rowNum; rid++)
    {
        TbModuleRef moduleRef = _rawImage->ReadModuleRef(rid);
        const char* moduleName = _rawImage->GetStringFromRawIndex(moduleRef.name);
        _moduleRefs.push_back(moduleName);
    }
}

void InterpreterImage::InitImplMaps()
{
    const Table& implMapTb = _rawImage->GetTable(TableType::IMPLMAP);
    _implMapInfos.reserve(implMapTb.rowNum);
    for (uint32_t rid = 1; rid <= implMapTb.rowNum; rid++)
    {
        TbImplMap implMap = _rawImage->ReadImplMap(rid);
        ImplMapInfo info = {};
        info.moduleName = _moduleRefs[TokenUtil::DecodeTokenRowIndex(implMap.importScope) - 1];
        info.importName = _rawImage->GetStringFromRawIndex(implMap.importName);
        info.mappingFlags = implMap.mappingFlags;
        uint32_t memberForwardedToken = hybridclr::metadata::TokenUtil::ConvertMemberForwardedToken2Token(implMap.memberForwarded);
        _implMapInfos.insert({memberForwardedToken, info});
    }
}

void InterpreterImage::InitMethodDefs0()
{
    const Table& typeDefTb = _rawImage->GetTable(TableType::TYPEDEF);
    const Table& methodTb = _rawImage->GetTable(TableType::METHOD);

    _methodDefines.resize(methodTb.rowNum);
    for (Il2CppMethodDefinition& md : _methodDefines)
    {
        md.genericContainerIndex = kGenericContainerIndexInvalid;
    }
}

void InterpreterImage::InitMethodDefs()
{
    const Table& typeDefTb = _rawImage->GetTable(TableType::TYPEDEF);
    const Table& methodTb = _rawImage->GetTable(TableType::METHOD);

    for (uint32_t i = 0, n = typeDefTb.rowNum; i < n; i++)
    {
        Il2CppTypeDefinition& typeDef = _typesDefines[i];
        uint32_t rawMethodStart = MetadataIndex::DecodeMetadataIndex(typeDef.methodStart);

        for (int m = 0; m < typeDef.method_count; m++)
        {
            Il2CppMethodDefinition& md = _methodDefines[rawMethodStart + m];
            md.declaringType = EncodeWithIndex(i);
        }
    }

    int32_t paramTableRowNum = _rawImage->GetTable(TableType::PARAM).rowNum;
    for (uint32_t index = 0; index < methodTb.rowNum; index++)
    {
        Il2CppMethodDefinition& md = _methodDefines[index];
        uint32_t rowIndex = index + 1;
        TbMethod methodData = _rawImage->ReadMethod(rowIndex);

        md.nameIndex = EncodeWithIndex(methodData.name);
        md.parameterStart = methodData.paramList - 1;
        // md.genericContainerIndex = kGenericContainerIndexInvalid;
        md.token = TokenUtil::EncodeToken(TableType::METHOD, rowIndex);
        md.flags = methodData.flags;
        md.iflags = methodData.implFlags;
        md.slot = kInvalidIl2CppMethodSlot;
        if (index > 0)
        {
            auto& last = _methodDefines[index - 1];
            last.parameterCount = md.parameterStart - last.parameterStart;
        }
        if (index == methodTb.rowNum - 1)
        {
            md.parameterCount = (int)paramTableRowNum - (int32_t)md.parameterStart;
        }

        // MethodBody& body = _methodBodies[index];
        // ReadMethodBody(md, methodData, body);
    }

    for (uint32_t i = 0, n = typeDefTb.rowNum; i < n; i++)
    {
        Il2CppTypeDefinition& typeDef = _typesDefines[i];
        Il2CppMetadataTypeHandle typeDefHandle = (Il2CppMetadataTypeHandle)&typeDef;
        uint32_t rawMethodStart = MetadataIndex::DecodeMetadataIndex(typeDef.methodStart);
        bool isInterface = MetadataUtil::IsInterface(typeDef.flags);
        uint16_t slotIdx = 0;
        for (int m = 0; m < typeDef.method_count; m++)
        {
            Il2CppMethodDefinition& md = _methodDefines[rawMethodStart + m];
            const char* methodName = _rawImage->GetStringFromRawIndex(MetadataIndex::DecodeMetadataIndex(md.nameIndex));
            if (!std::strcmp(methodName, ".cctor"))
            {
                typeDef.bitfield |= (1 << (interop::kBitHasStaticConstructor - 1));
            }
            if (!std::strcmp(methodName, "Finalize"))
            {
                typeDef.bitfield |= (1 << (interop::kBitHasFinalizer - 1));
            }
            if (isInterface && MetadataUtil::IsInstanceMethod(md) && MetadataUtil::IsVirtualMethod(md.flags))
            {
                md.slot = slotIdx++;
            }
            // TODO 可以考虑优化一下,将 signature在前一步存到暂时不用的 returnType里
            TbMethod methodData = _rawImage->ReadMethod(rawMethodStart + m + 1);

            BlobReader methodSigReader = _rawImage->GetBlobReaderByRawIndex(methodData.signature);
            uint32_t namedParamStart = md.parameterStart;
            uint32_t namedParamCount = md.parameterCount;

            uint32_t actualParamStart = (uint32_t)_params.size();
            ReadMethodDefSig(methodSigReader, GetGenericContainerByTypeHandle(typeDefHandle),
                             GetGenericContainerByRawIndex(MetadataIndex::DecodeMetadataIndex(md.genericContainerIndex)), md, _params);
            uint32_t actualParamCount = (uint32_t)_params.size() - actualParamStart;
            md.parameterStart = actualParamStart;
            md.parameterCount = actualParamCount;
            if (md.parameterCount >= 256)
            {
                TEMP_FORMAT(errMsg, "method:%s.%s parameter count:%d is too large",
                            _rawImage->GetStringFromRawIndex(MetadataIndex::DecodeMetadataIndex(typeDef.nameIndex)), methodName, md.parameterCount);
                utils::ExceptionUtil::RaiseExecutionEngineException(errMsg);
            }
            for (uint32_t paramRowIndex = namedParamStart + 1; paramRowIndex <= namedParamStart + namedParamCount; paramRowIndex++)
            {
                TbParam data = _rawImage->ReadParam(paramRowIndex);
                if (data.sequence > 0)
                {
                    int32_t actualParamIndex = actualParamStart + data.sequence - 1;
                    ParamDetail& paramDetail = _params[actualParamIndex];
                    Il2CppParameterDefinition& pd = paramDetail.paramDef;
                    IL2CPP_ASSERT(paramDetail.parameterIndex == data.sequence - 1);
                    pd.nameIndex = EncodeWithIndex(data.name);
                    pd.token = TokenUtil::EncodeToken(TableType::PARAM, paramRowIndex);
                    (*_paramRawIndex2ActualParamIndex)[paramRowIndex - 1] = actualParamIndex;
                    if (data.flags)
                    {
                        const Il2CppType* fieldType = il2cpp::vm::GlobalMetadata::GetIl2CppTypeFromIndex(pd.typeIndex);
                        Il2CppType newTempType = *fieldType;
                        newTempType.attrs = data.flags;
                        const Il2CppType* newType = MetadataPool::GetPooledIl2CppType(newTempType);
                        pd.typeIndex = AddIl2CppTypeCache(newType);
                    }
                }
                else
                {
                    // data.sequence == 0  is for returnType.
                    // used for parent of CustomeAttributes of ReturnType
                    // il2cpp not support ReturnType CustomAttributes. so we just ignore it.
#if SUPPORT_METHOD_RETURN_TYPE_CUSTOM_ATTRIBUTE
                    md.returnParameterToken = TokenUtil::EncodeToken(TableType::PARAM, paramRowIndex);
#endif
                }
            }
        }
    }
}

const il2cpp::utils::dynamic_array<MethodImpl> InterpreterImage::GetTypeMethodImplByTypeDefinition(Il2CppMetadataTypeHandle typeHandle)
{
    uint32_t index = GetTypeRawIndex(typeHandle);
    IL2CPP_ASSERT(index < (uint32_t)_typeDetails.size());
    TypeDefinitionDetail& tdd = _typeDetails[index];
    il2cpp::utils::dynamic_array<MethodImpl> methodImpls(tdd.methodImplCount);

    for (uint32_t i = 0; i < tdd.methodImplCount; i++)
    {
        uint32_t index = tdd.methodImplStart + i;
        TbMethodImpl data = _rawImage->ReadMethodImpl(index + 1);
        Il2CppMetadataTypeHandle typeHandle = GetTypeHandleFromRawIndex(data.classIdx - 1);
        Il2CppMetadataGenericContainerHandle gc = GetGenericContainerByTypeHandle(typeHandle);
        MethodImpl& impl = methodImpls[i];
        ReadMethodRefInfoFromToken(gc, nullptr, TokenUtil::DecodeMethodDefOrRefCodedIndexTableType(data.methodBody),
                                   TokenUtil::DecodeMethodDefOrRefCodedIndexRowIndex(data.methodBody), impl.body);
        ReadMethodRefInfoFromToken(gc, nullptr, TokenUtil::DecodeMethodDefOrRefCodedIndexTableType(data.methodDeclaration),
                                   TokenUtil::DecodeMethodDefOrRefCodedIndexRowIndex(data.methodDeclaration), impl.declaration);
    }
    return methodImpls;
}

void InterpreterImage::InitMethodImpls0()
{
    const Table& miTb = _rawImage->GetTable(TableType::METHODIMPL);
    for (uint32_t i = 0; i < miTb.rowNum; i++)
    {
        TbMethodImpl data = _rawImage->ReadMethodImpl(i + 1);
        uint32_t typeIndex = data.classIdx - 1;
        TypeDefinitionDetail& tdd = _typeDetails[typeIndex];
        Il2CppMetadataTypeHandle typeHandle = GetTypeHandleFromRawIndex(typeIndex);
        Il2CppMetadataGenericContainerHandle gc = GetGenericContainerByTypeHandle(typeHandle);
        if (tdd.methodImplCount == 0)
        {
            tdd.methodImplStart = i;
        }
        ++tdd.methodImplCount;
        // MethodImpl impl;
        // ReadMethodRefInfoFromToken(gc, nullptr, TokenUtil::DecodeMethodDefOrRefCodedIndexTableType(data.methodBody),
        // TokenUtil::DecodeMethodDefOrRefCodedIndexRowIndex(data.methodBody), impl.body); ReadMethodRefInfoFromToken(gc, nullptr,
        // TokenUtil::DecodeMethodDefOrRefCodedIndexTableType(data.methodDeclaration),
        // TokenUtil::DecodeMethodDefOrRefCodedIndexRowIndex(data.methodDeclaration), impl.declaration); tdd.methodImpls.push_back(impl);
    }
}

void InterpreterImage::InitProperties()
{
    const Table& propertyMapTb = _rawImage->GetTable(TableType::PROPERTYMAP);
    const Table& propertyTb = _rawImage->GetTable(TableType::PROPERTY);
    _propeties.reserve(propertyTb.rowNum);

    for (uint32_t rowIndex = 1; rowIndex <= propertyTb.rowNum; rowIndex++)
    {
        TbProperty data = _rawImage->ReadProperty(rowIndex);
        _propeties.push_back({_rawImage->GetStringFromRawIndex(data.name),
                              data.flags,
                              data.type,
                              0,
                              0,

                              nullptr,
                              {(StringIndex)EncodeWithIndex(data.name), kMethodIndexInvalid, kMethodIndexInvalid, (uint32_t)data.flags,
                               TokenUtil::EncodeToken(TableType::PROPERTY, rowIndex)}});
    }

    Il2CppTypeDefinition* last = nullptr;
    for (uint32_t rowIndex = 1; rowIndex <= propertyMapTb.rowNum; rowIndex++)
    {
        TbPropertyMap data = _rawImage->ReadPropertyMap(rowIndex);
        Il2CppTypeDefinition* typeDef = &_typesDefines[data.parent - 1];
        typeDef->propertyStart = EncodeWithIndex(data.propertyList); // start from 1
        if (last != nullptr)
        {
            last->property_count = data.propertyList - MetadataIndex::DecodeMetadataIndex(last->propertyStart);
        }
        last = typeDef;
    }
    if (last)
    {
        last->property_count = propertyTb.rowNum - MetadataIndex::DecodeMetadataIndex(last->propertyStart) + 1;
    }
    for (const Il2CppTypeDefinition& typeDef : _typesDefines)
    {
        if (typeDef.property_count == 0)
        {
            continue;
        }
        for (int32_t start = MetadataIndex::DecodeMetadataIndex(typeDef.propertyStart), i = 0; i < typeDef.property_count; i++)
        {
            _propeties[start + i - 1].declaringType = (Il2CppMetadataTypeHandle)&typeDef;
        }
    }
}

void InterpreterImage::InitEvents()
{
    const Table& eventMapTb = _rawImage->GetTable(TableType::EVENTMAP);
    const Table& eventTb = _rawImage->GetTable(TableType::EVENT);
    _events.reserve(eventTb.rowNum);

    for (uint32_t rowIndex = 1; rowIndex <= eventTb.rowNum; rowIndex++)
    {
        TbEvent data = _rawImage->ReadEvent(rowIndex);
        _events.push_back({_rawImage->GetStringFromRawIndex(data.name),
                           data.eventFlags,
                           data.eventType,
                           0,
                           0,
                           0,
                           nullptr,
                           {(StringIndex)EncodeWithIndex(data.name), kTypeIndexInvalid, kMethodIndexInvalid, kMethodIndexInvalid, kMethodIndexInvalid,
                            TokenUtil::EncodeToken(TableType::EVENT, rowIndex)}

        });
    }

    Il2CppTypeDefinition* last = nullptr;
    for (uint32_t rowIndex = 1; rowIndex <= eventMapTb.rowNum; rowIndex++)
    {
        TbEventMap data = _rawImage->ReadEventMap(rowIndex);
        Il2CppTypeDefinition* typeDef = &_typesDefines[data.parent - 1];
        typeDef->eventStart = EncodeWithIndex(data.eventList); // start from 1
        if (last != nullptr)
        {
            last->event_count = data.eventList - MetadataIndex::DecodeMetadataIndex(last->eventStart);
        }
        last = typeDef;
    }
    if (last)
    {
        last->event_count = eventTb.rowNum - MetadataIndex::DecodeMetadataIndex(last->eventStart) + 1;
    }
    for (const Il2CppTypeDefinition& typeDef : _typesDefines)
    {
        if (typeDef.event_count == 0)
        {
            continue;
        }
        for (int32_t start = MetadataIndex::DecodeMetadataIndex(typeDef.eventStart), i = 0; i < typeDef.event_count; i++)
        {
            EventDetail& ed = _events[start + i - 1];
            ed.declaringType = (Il2CppMetadataTypeHandle)&typeDef;
            ed.il2cppDefinition.typeIndex = typeDef.byvalTypeIndex;
        }
    }
}

void InterpreterImage::InitMethodSemantics()
{
    const Table& msTb = _rawImage->GetTable(TableType::METHODSEMANTICS);
    for (uint32_t rowIndex = 1; rowIndex <= msTb.rowNum; rowIndex++)
    {
        TbMethodSemantics data = _rawImage->ReadMethodSemantics(rowIndex);
        uint32_t method = data.method;
        uint16_t semantics = data.semantics;
        TableType tableType = TokenUtil::DecodeHasSemanticsCodedIndexTableType(data.association);
        uint32_t propertyOrEventIndex = TokenUtil::DecodeHasSemanticsCodedIndexRowIndex(data.association) - 1;
        if (semantics & (uint16_t)MethodSemanticsAttributes::Getter)
        {
            IL2CPP_ASSERT(tableType == TableType::PROPERTY);
            PropertyDetail& pd = _propeties[propertyOrEventIndex];
            pd.getterMethodIndex = method;
            const Il2CppTypeDefinition* typeDef = GetTypeDefinitionByTypeHandle(pd.declaringType);
            pd.il2cppDefinition.get = method - MetadataIndex::DecodeMetadataIndex(typeDef->methodStart) - 1;
        }
        if (semantics & (uint16_t)MethodSemanticsAttributes::Setter)
        {
            IL2CPP_ASSERT(tableType == TableType::PROPERTY);
            PropertyDetail& pd = _propeties[propertyOrEventIndex];
            pd.setterMethodIndex = method;
            const Il2CppTypeDefinition* typeDef = GetTypeDefinitionByTypeHandle(pd.declaringType);
            pd.il2cppDefinition.set = method - MetadataIndex::DecodeMetadataIndex(typeDef->methodStart) - 1;
        }
        if (semantics & (uint16_t)MethodSemanticsAttributes::AddOn)
        {
            IL2CPP_ASSERT(tableType == TableType::EVENT);
            EventDetail& ed = _events[propertyOrEventIndex];
            ed.addMethodIndex = method;
            const Il2CppTypeDefinition* typeDef = GetTypeDefinitionByTypeHandle(ed.declaringType);
            ed.il2cppDefinition.add = method - MetadataIndex::DecodeMetadataIndex(typeDef->methodStart) - 1;
        }
        if (semantics & (uint16_t)MethodSemanticsAttributes::RemoveOn)
        {
            IL2CPP_ASSERT(tableType == TableType::EVENT);
            EventDetail& ed = _events[propertyOrEventIndex];
            ed.removeMethodIndex = method;
            const Il2CppTypeDefinition* typeDef = GetTypeDefinitionByTypeHandle(ed.declaringType);
            ed.il2cppDefinition.remove = method - MetadataIndex::DecodeMetadataIndex(typeDef->methodStart) - 1;
        }
        if (semantics & (uint16_t)MethodSemanticsAttributes::Fire)
        {
            IL2CPP_ASSERT(tableType == TableType::EVENT);
            EventDetail& ed = _events[propertyOrEventIndex];
            ed.fireMethodIndex = method;
            const Il2CppTypeDefinition* typeDef = GetTypeDefinitionByTypeHandle(ed.declaringType);
            ed.il2cppDefinition.raise = method - MetadataIndex::DecodeMetadataIndex(typeDef->methodStart) - 1;
        }
    }
}

struct EnclosingClassInfo
{
    uint32_t enclosingTypeIndex; // rowIndex - 1
    std::vector<uint32_t> nestedTypeIndexs;
};

void InterpreterImage::InitNestedClass()
{
    const Table& nestedClassTb = _rawImage->GetTable(TableType::NESTEDCLASS);
    _nestedTypeDefineIndexs.reserve(nestedClassTb.rowNum);
    std::vector<EnclosingClassInfo> enclosingTypes;

    for (uint32_t i = 0; i < nestedClassTb.rowNum; i++)
    {
        TbNestedClass data = _rawImage->ReadNestedClass(i + 1);
        Il2CppTypeDefinition& nestedType = _typesDefines[data.nestedClass - 1];
        Il2CppTypeDefinition& enclosingType = _typesDefines[data.enclosingClass - 1];
        if (enclosingType.nested_type_count == 0)
        {
            // 此行代码不能删，用于标识 enclosingTypes的index
            enclosingType.nestedTypesStart = (uint32_t)enclosingTypes.size();
            enclosingTypes.push_back({data.enclosingClass - 1});
        }
        ++enclosingType.nested_type_count;
        enclosingTypes[enclosingType.nestedTypesStart].nestedTypeIndexs.push_back(data.nestedClass - 1);
        //_nestedTypeDefineIndexs.push_back(data.nestedClass - 1);
        nestedType.declaringTypeIndex = enclosingType.byvalTypeIndex;
    }

    for (auto& enclosingType : enclosingTypes)
    {
        Il2CppTypeDefinition& enclosingTypeDef = _typesDefines[enclosingType.enclosingTypeIndex];
        IL2CPP_ASSERT(enclosingType.nestedTypeIndexs.size() == (size_t)enclosingTypeDef.nested_type_count);
        enclosingTypeDef.nestedTypesStart = (NestedTypeIndex)_nestedTypeDefineIndexs.size();
        enclosingTypeDef.nested_type_count = (uint16_t)enclosingType.nestedTypeIndexs.size();
        _nestedTypeDefineIndexs.insert(_nestedTypeDefineIndexs.end(), enclosingType.nestedTypeIndexs.begin(), enclosingType.nestedTypeIndexs.end());
    }
}

void InterpreterImage::InitClassLayouts0()
{
    const Table& classLayoutTb = _rawImage->GetTable(TableType::CLASSLAYOUT);
    for (uint32_t i = 0; i < classLayoutTb.rowNum; i++)
    {
        TbClassLayout data = _rawImage->ReadClassLayout(i + 1);
        _classLayouts[data.parent - 1] = data;
        if (data.classSize > 0)
        {
            Il2CppTypeDefinitionSizes& typeSizes = _typeDetails[data.parent - 1].typeSizes;
            typeSizes.instance_size = data.classSize + sizeof(Il2CppObject);
        }
    }
}

void InterpreterImage::InitClassLayouts()
{
    ClassFieldLayoutCalculator calculator(this);
    for (size_t i = 0; i < _typesDefines.size(); i++)
    {
        const Il2CppType* il2cppType = _types[i];
        calculator.CalcClassNotStaticFields(il2cppType);
    }

    for (size_t i = 0; i < _typeDetails.size(); i++)
    {
        TypeDefinitionDetail& type = _typeDetails[i];
        Il2CppTypeDefinition& typeDef = _typesDefines[i];
        const Il2CppType* il2cppType = _types[i];
        calculator.CalcClassStaticFields(il2cppType);
        ClassLayoutInfo* layout = calculator.GetClassLayoutInfo(il2cppType);

        auto& sizes = type.typeSizes;
        sizes.native_size = layout->nativeSize;
        if (typeDef.genericContainerIndex == kGenericContainerIndexInvalid)
        {
            sizes.static_fields_size = layout->staticFieldsSize;
            sizes.thread_static_fields_size = layout->threadStaticFieldsSize;
        }
        else
        {
            sizes.static_fields_size = 0;
            sizes.thread_static_fields_size = 0;
        }
        if (sizes.instance_size == 0)
        {
            sizes.instance_size = layout->instanceSize;
        }
        int32_t fieldStart = MetadataIndex::DecodeMetadataIndex(typeDef.fieldStart);
        for (int32_t i = 0, end = typeDef.field_count; i < end; i++)
        {
            FieldDetail& fd = _fieldDetails[fieldStart + i];
            FieldLayout& fieldLayout = layout->fields[i];
            if (fd.offset == 0)
            {
                fd.offset = fieldLayout.offset;
            }
            else if (fd.offset == THREAD_LOCAL_STATIC_MASK)
            {
                fd.offset = fieldLayout.offset;
            }
            else
            {
                IL2CPP_ASSERT(fd.offset == fieldLayout.offset);
            }
        }
    }
}

uint32_t InterpreterImage::AddIl2CppTypeCache(const Il2CppType* type)
{
    auto it = _type2Indexs.find(type);
    if (it != _type2Indexs.end())
    {
        return it->second;
    }
    uint32_t encodeIndex = EncodeWithIndex((uint32_t)_types.size());
    _types.push_back(type);
    _type2Indexs.insert({type, encodeIndex});
    return encodeIndex;
}

uint32_t InterpreterImage::AddIl2CppGenericContainers(Il2CppGenericContainer& geneContainer)
{
    uint32_t index = (uint32_t)_genericContainers.size();
    _genericContainers.push_back(geneContainer);
    return EncodeWithIndex(index);
}

void InterpreterImage::InitClass()
{
    const Table& typeDefTb = _rawImage->GetTable(TableType::TYPEDEF);
    _classList.resize(typeDefTb.rowNum);
}

Il2CppClass* InterpreterImage::GetTypeInfoFromTypeDefinitionRawIndex(uint32_t index, bool cacheOnly)
{
    if (_classList.empty() && cacheOnly)
    {
        return nullptr;
    }
    IL2CPP_ASSERT(index < _classList.size());
    Il2CppClass* klass = _classList[index];
    if (klass || cacheOnly)
    {
        return klass;
    }
    il2cpp::os::FastAutoLock lock(&il2cpp::vm::g_MetadataLock);
    klass = _classList[index];
    if (klass)
    {
        return klass;
    }
    klass = interop::Il2CppApi::CreateTypeInfoFromTypeDefinitionIndex(EncodeWithIndex(index));
    IL2CPP_ASSERT(klass->interfaces_count <= klass->interface_offsets_count || _typesDefines[index].interfaceOffsetsStart == 0);
    il2cpp::os::Atomic::FullMemoryBarrier();
    _classList[index] = klass;
    return klass;
}

Il2CppClass* InterpreterImage::GetTypeInfoFromTypeHandle(Il2CppMetadataTypeHandle typeHandle)
{
    uint32_t index = GetTypeRawIndex(typeHandle);
    return GetTypeInfoFromTypeDefinitionRawIndex(index, false);
}

Il2CppClass* InterpreterImage::GetTypeInfoFromTypeHandle_OnlyCached(Il2CppMetadataTypeHandle typeHandle)
{
    uint32_t index = GetTypeRawIndex(typeHandle);
    return GetTypeInfoFromTypeDefinitionRawIndex(index, true);
}

const Il2CppType* InterpreterImage::GetInterfaceFromGlobalIndex(TypeInterfaceIndex globalOffset)
{
    IL2CPP_ASSERT((uint32_t)globalOffset < (uint32_t)_interfaceDefines.size());

    TypeIndex typeIndex = _interfaceDefines[globalOffset];
    if (typeIndex == kTypeIndexInvalid)
    {
        uint32_t rowIndex = globalOffset + 1;
        TbInterfaceImpl data = _rawImage->ReadInterfaceImpl(rowIndex);
        Il2CppMetadataTypeHandle typeHandle = GetTypeHandleFromRawIndex(data.classIdx - 1);
        const Il2CppType* intType =
            ReadTypeFromToken(GetGenericContainerByTypeHandle(typeHandle), nullptr, TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexTableType(data.interfaceIdx),
                              TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexRowIndex(data.interfaceIdx));
        _interfaceDefines[globalOffset] = typeIndex = MetadataIndex::DecodeMetadataIndex(AddIl2CppTypeCache(intType));
    }

    return _types[typeIndex];
}

const Il2CppType* InterpreterImage::GetInterfaceFromOffset(Il2CppMetadataTypeHandle typeHandle, TypeInterfaceIndex offset)
{
    const Il2CppTypeDefinition* typeDef = GetTypeDefinitionByTypeHandle(typeHandle);
    uint32_t globalOffset = typeDef->interfacesStart + offset;
    return GetInterfaceFromGlobalIndex(globalOffset);
}

Il2CppInterfaceOffsetInfo InterpreterImage::GetInterfaceOffsetInfo(Il2CppMetadataTypeHandle typeHandle, TypeInterfaceOffsetIndex offsetInType)
{
    const Il2CppTypeDefinition* typeDef = GetTypeDefinitionByTypeHandle(typeHandle);
    uint32_t globalIndex = MetadataIndex::DecodeMetadataIndex((uint32_t)(typeDef->interfaceOffsetsStart + offsetInType));
    IL2CPP_ASSERT(globalIndex < (uint32_t)_interfaceOffsets.size());

    InterfaceOffsetInfo& offsetPair = _interfaceOffsets[globalIndex];
    return {offsetPair.type, (int32_t)offsetPair.offset};
}

Il2CppClass* InterpreterImage::GetNestedTypeFromOffset(Il2CppMetadataTypeHandle typeHandle, TypeNestedTypeIndex offsetInType)
{
    const Il2CppTypeDefinition* typeDef = GetTypeDefinitionByTypeHandle(typeHandle);
    uint32_t globalIndex = typeDef->nestedTypesStart + offsetInType;
    IL2CPP_ASSERT(globalIndex < (uint32_t)_nestedTypeDefineIndexs.size());
    uint32_t typeDefIndex = _nestedTypeDefineIndexs[globalIndex];
    IL2CPP_ASSERT(typeDefIndex < (uint32_t)_typesDefines.size());
    return il2cpp::vm::GlobalMetadata::GetTypeInfoFromHandle((Il2CppMetadataTypeHandle)&_typesDefines[typeDefIndex]);
}

Il2CppMetadataTypeHandle InterpreterImage::GetNestedTypes(Il2CppMetadataTypeHandle typeHandle, void** iter)
{
    if (_nestedTypeDefineIndexs.empty())
    {
        return nullptr;
    }
    const Il2CppTypeDefinition* typeDef = GetTypeDefinitionByTypeHandle(typeHandle);
    const TypeDefinitionIndex* nestedTypeIndices = (const TypeDefinitionIndex*)(&_nestedTypeDefineIndexs[typeDef->nestedTypesStart]);

    if (!*iter)
    {
        if (typeDef->nested_type_count == 0)
            return NULL;

        *iter = (void*)(nestedTypeIndices);
        return GetTypeHandleFromRawIndex(nestedTypeIndices[0]);
    }

    TypeDefinitionIndex* nestedTypeAddress = (TypeDefinitionIndex*)*iter;
    nestedTypeAddress++;
    ptrdiff_t index = nestedTypeAddress - nestedTypeIndices;

    if (index < typeDef->nested_type_count)
    {
        *iter = nestedTypeAddress;
        return GetTypeHandleFromRawIndex(*nestedTypeAddress);
    }

    return NULL;
}

const Il2CppAssembly* InterpreterImage::GetReferencedAssembly(int32_t referencedAssemblyTableIndex)
{
    auto& table = _rawImage->GetTable(TableType::ASSEMBLYREF);
    IL2CPP_ASSERT((uint32_t)referencedAssemblyTableIndex < table.rowNum);

    TbAssemblyRef assRef = _rawImage->ReadAssemblyRef(referencedAssemblyTableIndex + 1);
    const char* refAssName = _rawImage->GetStringFromRawIndex(assRef.name);
    const Il2CppAssembly* il2cppAssRef = il2cpp::vm::Assembly::GetLoadedAssembly(refAssName);
    if (!il2cppAssRef)
    {
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetDllNotFoundException(refAssName));
    }
    return il2cppAssRef;
}

void InterpreterImage::ReadFieldRefInfoFromFieldDefToken(uint32_t rowIndex, FieldRefInfo& ret)
{
    IL2CPP_ASSERT(rowIndex > 0);
    const FieldDetail& fd = GetFieldDetailFromRawIndex(rowIndex - 1);
    uint32_t rawTypeDefIndex = MetadataIndex::DecodeMetadataIndex(fd.typeDefIndex);
    Il2CppTypeDefinition& typeDef = _typesDefines[rawTypeDefIndex];
    ret.containerType = GetIl2CppTypeFromRawTypeDefIndex(rawTypeDefIndex);
    ret.fieldIndex = rowIndex - 1 - MetadataIndex::DecodeMetadataIndex(typeDef.fieldStart);
}

void InterpreterImage::GetClassAndMethodGenericContainerFromGenericContainerIndex(GenericContainerIndex idx, Il2CppMetadataGenericContainerHandle& klassGc,
                                                                                  Il2CppMetadataGenericContainerHandle& methodGc)
{
    Il2CppMetadataGenericContainerHandle gcHandle = GetGenericContainerByRawIndex(MetadataIndex::DecodeMetadataIndex(idx));
    IL2CPP_ASSERT(gcHandle);
    HYBRIDCLR_DECODE_GENERIC_CONTAINER_FROM_HANDLE(gc, gcHandle);
    if (gc->is_method)
    {
        Il2CppMetadataMethodDefinitionHandle methodHandle = GetMethodHandleFromRawIndex(MetadataIndex::DecodeMetadataIndex(gc->ownerIndex));
        HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef, methodHandle);
        klassGc = GetGenericContainerByTypeDefRawIndex(MetadataIndex::DecodeMetadataIndex(methodDef->declaringType));
        methodGc = GetGenericContainerByRawIndex(MetadataIndex::DecodeMetadataIndex(methodDef->genericContainerIndex));
    }
    else
    {
        klassGc = gcHandle;
        methodGc = nullptr;
    }
}

void InterpreterImage::InitGenericParamConstraintDefs()
{
    const Table& tb = _rawImage->GetTable(TableType::GENERICPARAMCONSTRAINT);
    _genericConstraints.resize(tb.rowNum, kTypeIndexInvalid);
    for (uint32_t i = 0; i < tb.rowNum; i++)
    {
        uint32_t rowIndex = i + 1;
        TbGenericParamConstraint data = _rawImage->ReadGenericParamConstraint(rowIndex);
        Il2CppGenericParameter& genericParam = _genericParams[data.owner - 1];

        if (genericParam.constraintsCount == 0)
        {
            genericParam.constraintsStart = EncodeWithIndex(i);
        }
        ++genericParam.constraintsCount;
        //_genericConstraints[i] == kTypeIndexInvalid;

        // Il2CppType paramCons = {};

        // Il2CppMetadataGenericContainerHandle klassGc;
        // Il2CppMetadataGenericContainerHandle methodGc;
        // GetClassAndMethodGenericContainerFromGenericContainerIndex(genericParam.ownerIndex, klassGc, methodGc);

        // ReadTypeFromToken(klassGc, methodGc, TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexTableType(data.constraint),
        // TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexRowIndex(data.constraint), paramCons); _genericConstraints[i] =
        // MetadataIndex::DecodeMetadataIndex(AddIl2CppTypeCache(paramCons));
    }
}

void InterpreterImage::InitGenericParamDefs0()
{
    const Table& tb = _rawImage->GetTable(TableType::GENERICPARAM);
    _genericParams.resize(tb.rowNum);
}

void InterpreterImage::InitGenericParamDefs()
{
    const Table& tb = _rawImage->GetTable(TableType::GENERICPARAM);
    for (uint32_t i = 0; i < tb.rowNum; i++)
    {
        uint32_t rowIndex = i + 1;
        TbGenericParam data = _rawImage->ReadGenericParam(rowIndex);
        Il2CppGenericParameter& paramDef = _genericParams[i];
        paramDef.num = data.number;
        paramDef.flags = data.flags;
        paramDef.nameIndex = EncodeWithIndex(data.name);
        // constraintsStart 和 constrantsCount init at InitGenericParamConstrains() latter

        TableType ownerType = TokenUtil::DecodeTypeOrMethodDefCodedIndexTableType(data.owner);
        uint32_t ownerIndex = TokenUtil::DecodeTypeOrMethodDefCodedIndexRowIndex(data.owner);
        IL2CPP_ASSERT(ownerIndex > 0);
        Il2CppMetadataGenericContainerHandle genericContainerHandle;
        int32_t interIndex = ownerIndex - 1;
        if (ownerType == TableType::TYPEDEF)
        {
            Il2CppTypeDefinition& typeDef = _typesDefines[interIndex];
            if (typeDef.genericContainerIndex == kGenericContainerIndexInvalid)
            {
                Il2CppGenericContainer c = {};
                c.ownerIndex = EncodeWithIndex(interIndex);
                c.is_method = false;
                typeDef.genericContainerIndex = AddIl2CppGenericContainers(c);
            }
            genericContainerHandle =
                (Il2CppMetadataGenericContainerHandle)&_genericContainers[MetadataIndex::DecodeMetadataIndex(typeDef.genericContainerIndex)];
            paramDef.ownerIndex = typeDef.genericContainerIndex;
        }
        else
        {
            Il2CppMethodDefinition& methodDef = _methodDefines[interIndex];
            if (methodDef.genericContainerIndex == kGenericContainerIndexInvalid)
            {
                Il2CppGenericContainer c = {};
                c.ownerIndex = EncodeWithIndex(interIndex);
                c.is_method = true;
                methodDef.genericContainerIndex = AddIl2CppGenericContainers(c);
            }
            genericContainerHandle =
                (Il2CppMetadataGenericContainerHandle)&_genericContainers[MetadataIndex::DecodeMetadataIndex(methodDef.genericContainerIndex)];
            paramDef.ownerIndex = methodDef.genericContainerIndex;
        }
        Il2CppGenericContainer& genericContainer = GetGenericContainerByHandle(genericContainerHandle);
        if (genericContainer.type_argc == 0)
        {
            genericContainer.genericParameterStart = EncodeWithIndex(i);
        }
        ++genericContainer.type_argc;
    }
}

void InterpreterImage::InitInterfaces()
{
    const Table& table = _rawImage->GetTable(TableType::INTERFACEIMPL);

    // interface中只包含直接继承的interface,不包括来自父类的
    // 此interface只在CastClass及Type.GetInterfaces()反射函数中
    // 发挥作用，不在callvir中发挥作用。
    // interfaceOffsets中包含了水平展开的所有interface(包括父类的)
    _interfaceDefines.resize(table.rowNum, kTypeIndexInvalid);
    uint32_t lastClassIdx = 0;
    for (uint32_t i = 0; i < table.rowNum; i++)
    {
        uint32_t rowIndex = i + 1;
        TbInterfaceImpl data = _rawImage->ReadInterfaceImpl(rowIndex);

        Il2CppTypeDefinition& typeDef = _typesDefines[data.classIdx - 1];
        // Il2CppType intType = {};
        // ReadTypeFromToken(GetGenericContainerByTypeDefinition(&typeDef), nullptr,
        //	TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexTableType(data.interfaceIdx), TokenUtil::DecodeTypeDefOrRefOrSpecCodedIndexRowIndex(data.interfaceIdx),
        // intType); _interfaceDefines[i] = MetadataIndex::DecodeMetadataIndex(AddIl2CppTypeCache(intType));
        if (typeDef.interfaces_count == 0)
        {
            typeDef.interfacesStart = (InterfacesIndex)i;
        }
        else
        {
            // 必须连续
            IL2CPP_ASSERT(data.classIdx == lastClassIdx);
        }
        ++typeDef.interfaces_count;
        lastClassIdx = data.classIdx;
    }
}

void InterpreterImage::ComputeVTable(TypeDefinitionDetail* tdd)
{
    Il2CppTypeDefinition& typeDef = GetTypeDefinitionByTypeDetail(tdd);
    if (MetadataUtil::IsInterface(typeDef.flags) || typeDef.interfaceOffsetsStart != 0)
    {
        return;
    }

    const Il2CppType* parentType = MetadataUtil::GetParentIl2CppTypeFromTypeHandle((Il2CppMetadataTypeHandle)&typeDef);
    if (parentType != nullptr)
    {
        Il2CppMetadataTypeHandle parentTypeHandle = MetadataUtil::GetUnderlyingTypeHandle(parentType);
        if (MetadataUtil::IsInterpreterTypeHandle(parentTypeHandle))
        {
            const Il2CppTypeDefinition* parentTypeDef = GetTypeDefinitionByTypeHandle(parentTypeHandle);
            if (MetadataIndex::DecodeImageIndex(parentTypeDef->byvalTypeIndex) == this->GetIndex() && parentTypeDef->interfaceOffsetsStart == 0)
            {
                ComputeVTable(&_typeDetails[GetTypeRawIndex(parentTypeHandle)]);
            }
        }
    }

    const Il2CppType* type = GetIl2CppTypeFromRawIndex(MetadataIndex::DecodeMetadataIndex(typeDef.byvalTypeIndex));
    VTableSetUp* typeTree = VTableSetUp::BuildByType(_cacheTrees, type);

    uint32_t offsetsStart = (uint32_t)_interfaceOffsets.size();

    auto& vms = typeTree->GetVirtualMethodImpls();
    if (vms.empty())
    {
        tdd->vtable = nullptr;
        tdd->vtableCount = 0;
    }
    else
    {
        tdd->vtable = (VirtualMethodImpl*)HYBRIDCLR_METADATA_CALLOC(vms.size(), sizeof(VirtualMethodImpl));
        tdd->vtableCount = (uint32_t)vms.size();
        std::memcpy(tdd->vtable, &vms[0], vms.size() * sizeof(VirtualMethodImpl));
    }

    auto& interfaceOffsetInfos = typeTree->GetInterfaceOffsetInfos();
    for (auto ioi : interfaceOffsetInfos)
    {
        _interfaceOffsets.push_back({ioi.type, ioi.offset});
    }

    typeDef.vtableStart = EncodeWithIndex(0);
    typeDef.vtable_count = (uint16_t)vms.size();
    typeDef.interfaceOffsetsStart = EncodeWithIndex(offsetsStart);
    typeDef.interface_offsets_count = (uint16_t)interfaceOffsetInfos.size();

    Il2CppClass* klass = _classList[GetTypeRawIndex((Il2CppMetadataTypeHandle)&typeDef)];
    IL2CPP_ASSERT(!klass);
}

void InterpreterImage::InitVTables()
{
    const Table& typeDefTb = _rawImage->GetTable(TableType::TYPEDEF);

    for (TypeDefinitionDetail& td : _typeDetails)
    {
        ComputeVTable(&td);
    }

    for (auto& e : _cacheTrees)
    {
        e.second->~VTableSetUp();
        HYBRIDCLR_FREE(e.second);
    }
    Il2CppType2TypeDeclaringTreeMap temp;
    _cacheTrees.swap(temp);
}

// index => MethodDefinition -> DeclaringClass -> index - klass->methodStart -> MethodInfo*
const MethodInfo* InterpreterImage::GetMethodInfoFromMethodDefinitionRawIndex(uint32_t index)
{
    IL2CPP_ASSERT((size_t)index <= _methodDefines.size());
    Il2CppMetadataMethodDefinitionHandle methodHandle = GetMethodHandleFromRawIndex(index);
    const Il2CppMethodDefinition* methodDef = GetMethodDefinitionByMethodHandle(methodHandle);
    Il2CppMetadataTypeHandle typeHandle = GetTypeHandleFromRawIndex(MetadataIndex::DecodeMetadataIndex(methodDef->declaringType));
    const Il2CppTypeDefinition* typeDef = GetTypeDefinitionByTypeHandle(typeHandle);
    int32_t indexInClass = index - MetadataIndex::DecodeMetadataIndex(typeDef->methodStart);
    IL2CPP_ASSERT(indexInClass >= 0 && indexInClass < typeDef->method_count);
    Il2CppClass* klass = GetTypeInfoFromTypeHandle(typeHandle);
    il2cpp::vm::Class::SetupMethods(klass);
    return klass->methods[indexInClass];
}

const MethodInfo* InterpreterImage::GetMethodInfoFromMethodHandle(Il2CppMetadataMethodDefinitionHandle methodHandle)
{
    uint32_t rawIndex = (uint32_t)((const Il2CppMethodDefinition*)methodHandle - &_methodDefines[0]);
    IL2CPP_ASSERT(rawIndex < (uint32_t)_methodDefines.size());
    return GetMethodInfoFromMethodDefinitionRawIndex(rawIndex);
}

// typeDef vTableSlot -> type virtual method index -> MethodDefinition*
Il2CppMetadataMethodDefinitionHandle InterpreterImage::GetMethodHandleFromVTableSlot(Il2CppMetadataTypeHandle typeHandle, int32_t vTableSlot)
{
    uint32_t typeDefIndex = GetTypeRawIndex(typeHandle);
    IL2CPP_ASSERT(typeDefIndex < (uint32_t)_typeDetails.size());
    TypeDefinitionDetail& td = _typeDetails[typeDefIndex];

    IL2CPP_ASSERT(vTableSlot >= 0 && vTableSlot < (int32_t)td.vtableCount);
    VirtualMethodImpl& vmi = td.vtable[vTableSlot];
    return vmi.method;
}

const MethodInfo* InterpreterImage::GetMethodInfoFromVTableSlot(Il2CppMetadataTypeHandle typeHandle, int32_t vTableSlot)
{
    uint32_t typeDefIndex = GetTypeRawIndex(typeHandle);
    IL2CPP_ASSERT(typeDefIndex < (uint32_t)_typeDetails.size());
    TypeDefinitionDetail& td = _typeDetails[typeDefIndex];

    IL2CPP_ASSERT(vTableSlot >= 0 && vTableSlot < (int32_t)td.vtableCount);
    VirtualMethodImpl& vmi = td.vtable[vTableSlot];

    Il2CppMetadataMethodDefinitionHandle methodHandle = vmi.method;
    if (methodHandle)
    {
        if (vmi.type->type != IL2CPP_TYPE_GENERICINST)
        {
            return il2cpp::vm::GlobalMetadata::GetMethodInfoFromMethodHandle(methodHandle);
        }
        else
        {
            return MemberResolve::GetMethodInfoFromMethodDef(vmi.type, methodHandle);
        }
    }
    return nullptr;
}

Il2CppMethodPointer InterpreterImage::GetAdjustorThunk(uint32_t token)
{
    uint32_t methodIndex = TokenUtil::DecodeTokenRowIndex(token) - 1;
    IL2CPP_ASSERT(methodIndex < (uint32_t)_methodDefines.size());
    Il2CppMethodDefinition& methodDef = _methodDefines[methodIndex];
    return MetadataUtil::IsInstanceMethod(methodDef) ? interp::MethodBridge::GetAdjustThunkMethodPointer((Il2CppMetadataMethodDefinitionHandle)&methodDef)
                                                     : nullptr;
}

Il2CppMethodPointer InterpreterImage::GetMethodPointer(uint32_t token)
{
    uint32_t methodIndex = TokenUtil::DecodeTokenRowIndex(token) - 1;
    return interp::MethodBridge::GetMethodPointer(GetMethodHandleFromRawIndex(methodIndex));
}

InvokerMethod InterpreterImage::GetMethodInvoker(uint32_t token)
{
    uint32_t methodIndex = TokenUtil::DecodeTokenRowIndex(token) - 1;
    return interp::MethodBridge::GetMethodInvoker(GetMethodHandleFromRawIndex(methodIndex));
}

Il2CppString* InterpreterImage::ReadSerString(BlobReader& reader)
{
    byte b = reader.PeekByte();
    if (b == 0xFF)
    {
        reader.SkipByte();
        return nullptr;
    }
    else if (b == 0)
    {
        reader.SkipByte();
        return il2cpp::vm::String::Empty();
    }
    else
    {
        uint32_t len = reader.ReadCompressedUint32();
        return il2cpp::vm::String::NewLen((char*)reader.GetAndSkipCurBytes(len), len);
    }
}

bool InterpreterImage::ReadUTF8SerString(BlobReader& reader, std::string& s)
{
    byte b = reader.PeekByte();
    if (b == 0xFF)
    {
        reader.SkipByte();
        return false;
    }
    else if (b == 0)
    {
        reader.SkipByte();
        s.clear();
        return true;
    }
    else
    {
        uint32_t len = reader.ReadCompressedUint32();
        char* chars = (char*)reader.GetDataOfReadPosition();
        reader.SkipBytes(len);
        s.assign(chars, len);
        return true;
    }
}

Il2CppReflectionType* InterpreterImage::ReadSystemType(BlobReader& reader)
{
    Il2CppString* fullName = ReadSerString(reader);
    if (!fullName)
    {
        return nullptr;
    }
    Il2CppReflectionType* type = interop::Il2CppApi::GetReflectionTypeFromName(fullName);
    if (!type)
    {
        std::string stdTypeName = il2cpp::utils::StringUtils::Utf16ToUtf8(fullName->chars);
        TEMP_FORMAT(errMsg, "CustomAttribute fixed arg type:System.Type fullName:'%s' not find", stdTypeName.c_str());
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetTypeLoadException(errMsg));
    }
    return type;
}

Il2CppObject* InterpreterImage::ReadBoxedValue(BlobReader& reader)
{
    uint64_t obj = 0;
    Il2CppType kind = {};
    ReadCustomAttributeFieldOrPropType(reader, kind);
    ReadFixedArg(reader, &kind, &obj);
    Il2CppClass* valueType = il2cpp::vm::Class::FromIl2CppType(&kind);
    return il2cpp::vm::Object::Box(valueType, &obj);
}

void InterpreterImage::ReadFixedArg(BlobReader& reader, const Il2CppType* argType, void* data)
{
    switch (argType->type)
    {
    case IL2CPP_TYPE_BOOLEAN:
    {
        *(byte*)data = reader.ReadByte();
        break;
    }
    case IL2CPP_TYPE_CHAR:
    {
        *(uint16_t*)data = reader.Read16();
        break;
    }
    case IL2CPP_TYPE_I1:
    case IL2CPP_TYPE_U1:
    {
        *(byte*)data = reader.ReadByte();
        break;
    }
    case IL2CPP_TYPE_I2:
    case IL2CPP_TYPE_U2:
    {
        *(uint16_t*)data = reader.Read16();
        break;
    }
    case IL2CPP_TYPE_I4:
    case IL2CPP_TYPE_U4:
    {
        *(uint32_t*)data = reader.Read32();
        break;
    }
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
    {
        *(uint64_t*)data = reader.Read64();
        break;
    }
    case IL2CPP_TYPE_R4:
    {
        *(float*)data = reader.ReadFloat();
        break;
    }
    case IL2CPP_TYPE_R8:
    {
        *(double*)data = reader.ReadDouble();
        break;
    }
    case IL2CPP_TYPE_SZARRAY:
    {
        uint32_t numElem = reader.Read32();
        if (numElem != (uint32_t)-1)
        {
            Il2CppClass* arrKlass = il2cpp::vm::Class::FromIl2CppType(argType);
            Il2CppArray* arr = il2cpp::vm::Array::New(il2cpp::vm::Class::GetElementClass(arrKlass), numElem);
            for (uint16_t i = 0; i < numElem; i++)
            {
                ReadFixedArg(reader, argType->data.type, GET_ARRAY_ELEMENT_ADDRESS(arr, i, arr->klass->element_size));
            }
            *(void**)data = arr;
        }
        else
        {
            *(void**)data = nullptr;
        }
        interop::Il2CppApi::SetWriteBarrier((void**)data);
        break;
    }
    case IL2CPP_TYPE_STRING:
    {
        *(Il2CppString**)data = ReadSerString(reader);
        interop::Il2CppApi::SetWriteBarrier((void**)data);
        break;
    }
    case IL2CPP_TYPE_OBJECT:
    {
        *(Il2CppObject**)data = ReadBoxedValue(reader);
        interop::Il2CppApi::SetWriteBarrier((void**)data);
        break;
    }
    case IL2CPP_TYPE_CLASS:
    {
        Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(argType);
        if (!klass)
        {
            utils::ExceptionUtil::RaiseExecutionEngineException("type not find");
        }
        if (klass == il2cpp_defaults.object_class)
        {
            *(Il2CppObject**)data = ReadBoxedValue(reader);
        }
        else if (klass == il2cpp_defaults.systemtype_class)
        {
            *(Il2CppReflectionType**)data = ReadSystemType(reader);
        }
        else
        {
            TEMP_FORMAT(errMsg, "fixed arg type:%s.%s not support", klass->namespaze, klass->name);
            utils::ExceptionUtil::RaiseNotSupportedException(errMsg);
        }
        interop::Il2CppApi::SetWriteBarrier((void**)data);
        break;
    }
    case IL2CPP_TYPE_VALUETYPE:
    {
        Il2CppClass* valueType = il2cpp::vm::Class::FromIl2CppType(argType);
        IL2CPP_ASSERT(valueType->enumtype);
        ReadFixedArg(reader, &valueType->element_class->byval_arg, data);
        break;
    }
    case IL2CPP_TYPE_SYSTEM_TYPE:
    {
        *(Il2CppReflectionType**)data = ReadSystemType(reader);
        interop::Il2CppApi::SetWriteBarrier((void**)data);
        break;
    }
    case IL2CPP_TYPE_BOXED_OBJECT:
    {
        uint8_t fieldOrPropType = reader.ReadByte();
        IL2CPP_ASSERT(fieldOrPropType == 0x51);
        *(Il2CppObject**)data = ReadBoxedValue(reader);
        interop::Il2CppApi::SetWriteBarrier((void**)data);
        break;
    }
    case IL2CPP_TYPE_ENUM:
    {
        Il2CppClass* valueType = il2cpp::vm::Class::FromIl2CppType(argType);
        IL2CPP_ASSERT(valueType->enumtype);
        ReadFixedArg(reader, &valueType->element_class->byval_arg, data);
        break;
    }
    default:
    {
        utils::ExceptionUtil::RaiseExecutionEngineException("not support fixed argument type");
    }
    }
}

void InterpreterImage::ReadCustomAttributeFieldOrPropType(BlobReader& reader, Il2CppType& type)
{
    type.type = (Il2CppTypeEnum)reader.ReadByte();

    switch (type.type)
    {
    case IL2CPP_TYPE_BOOLEAN:
    case IL2CPP_TYPE_CHAR:
    case IL2CPP_TYPE_I1:
    case IL2CPP_TYPE_U1:
    case IL2CPP_TYPE_I2:
    case IL2CPP_TYPE_U2:
    case IL2CPP_TYPE_I4:
    case IL2CPP_TYPE_U4:
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
    case IL2CPP_TYPE_R4:
    case IL2CPP_TYPE_R8:
    case IL2CPP_TYPE_STRING:
    {
        break;
    }
    case IL2CPP_TYPE_SZARRAY:
    {
        Il2CppType eleType = {};
        ReadCustomAttributeFieldOrPropType(reader, eleType);
        type.data.type = MetadataPool::GetPooledIl2CppType(eleType);
        break;
    }
    case IL2CPP_TYPE_ENUM:
    {
        Il2CppString* enumTypeName = ReadSerString(reader);

        Il2CppReflectionType* enumType = interop::Il2CppApi::GetReflectionTypeFromName(enumTypeName);
        if (!enumType)
        {
            std::string stdStrName = il2cpp::utils::StringUtils::Utf16ToUtf8(enumTypeName->chars);
            TEMP_FORMAT(errMsg, "ReadCustomAttributeFieldOrPropType enum:'%s' not exists", stdStrName.c_str());
            utils::ExceptionUtil::RaiseExecutionEngineException(errMsg);
        }
        type = *enumType->type;
        break;
    }
    case IL2CPP_TYPE_SYSTEM_TYPE:
    {
        type = il2cpp_defaults.systemtype_class->byval_arg;
        break;
    }
    case IL2CPP_TYPE_BOXED_OBJECT:
    {
        type = il2cpp_defaults.object_class->byval_arg;
        break;
    }
    default:
    {
        TEMP_FORMAT(errMsg, "ReadCustomAttributeFieldOrPropType. image:%s unknown type:%d", GetIl2CppImage()->name, (int)type.type);
        utils::ExceptionUtil::RaiseBadImageFormatException(errMsg);
    }
    }
}

void InterpreterImage::ReadMethodDefSig(BlobReader& reader, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                        Il2CppMetadataGenericContainerHandle methodGenericContainer, Il2CppMethodDefinition& methodDef,
                                        std::vector<ParamDetail>& paramArr)
{
    uint8_t rawSigFlags = reader.ReadByte();

    if (rawSigFlags & (uint8_t)MethodSigFlags::GENERIC)
    {
        // IL2CPP_ASSERT(false);
        uint32_t genParamCount = reader.ReadCompressedUint32();
#if IL2CPP_DEBUG
        Il2CppMetadataGenericContainerHandle gcHandle = GetGenericContainerByRawIndex(MetadataIndex::DecodeMetadataIndex(methodDef.genericContainerIndex));
        Il2CppGenericContainer* gc = (Il2CppGenericContainer*)gcHandle;
        IL2CPP_ASSERT(gc->type_argc == genParamCount);
#endif
    }
    uint32_t paramCount = reader.ReadCompressedUint32();
    // IL2CPP_ASSERT(paramCount >= methodDef.parameterCount);

    const Il2CppType* returnType = ReadType(reader, klassGenericContainer, methodGenericContainer);
    methodDef.returnType = AddIl2CppTypeCache(returnType);

    int readParamNum = 0;
    for (; reader.NonEmpty();)
    {
        ParamDetail curParam = {};
        const Il2CppType* type = ReadType(reader, klassGenericContainer, methodGenericContainer);
        curParam.parameterIndex = readParamNum++;
        curParam.paramDef.typeIndex = AddIl2CppTypeCache(type);
        paramArr.push_back(curParam);
    }
    IL2CPP_ASSERT(readParamNum == (int)paramCount);
}

const Il2CppType* InterpreterImage::GetModuleIl2CppType(uint32_t moduleRowIndex, uint32_t typeNamespace, uint32_t typeName, bool raiseExceptionIfNotFound)
{
    IL2CPP_ASSERT(moduleRowIndex == 1);
    uint32_t encodedNamespaceIndex = EncodeWithIndex(typeNamespace);
    uint32_t encodedNameIndex = EncodeWithIndex(typeName);
    for (size_t i = 0; i < _typesDefines.size(); i++)
    {
        Il2CppTypeDefinition& typeDef = _typesDefines[i];
        if (typeDef.namespaceIndex == encodedNamespaceIndex && typeDef.nameIndex == encodedNameIndex)
        {
            return GetIl2CppTypeFromRawTypeDefIndex((uint32_t)i);
        }
    }
    if (!raiseExceptionIfNotFound)
    {
        return nullptr;
    }
    const char* typeNameStr = _rawImage->GetStringFromRawIndex(typeName);
    const char* typeNamespaceStr = _rawImage->GetStringFromRawIndex(typeNamespace);
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetTypeLoadException(utils::StringUtil::CStringToStringView(typeNamespaceStr),
                                                                             utils::StringUtil::CStringToStringView(typeNameStr),
                                                                             utils::StringUtil::CStringToStringView(_il2cppImage->nameNoExt)));
    return nullptr;
}

Il2CppMetadataTypeHandle InterpreterImage::GetAssemblyExportedTypeHandleFromRawIndex(AssemblyTypeIndex index)
{
    TbExportedType rowExportedType = _rawImage->ReadExportedType(index + 1);
    TableType tableType;
    uint32_t rowIndex;
    TokenUtil::DecodeImplementationCodedIndex(rowExportedType.implementation, tableType, rowIndex);
    const char* namespaze = _rawImage->GetStringFromRawIndex(rowExportedType.typeNamespace);
    const char* name = _rawImage->GetStringFromRawIndex(rowExportedType.typeName);
    switch (tableType)
    {
    case TableType::FILE:
        utils::ExceptionUtil::RaiseNotSupportedException("file not support");
        break;
    case TableType::ASSEMBLYREF:
    {
        const Il2CppAssembly* assembly = GetReferencedAssembly(rowIndex - 1);
        return interop::Il2CppApi::TypeHandleFromName(assembly->image, namespaze, name);
    }
    case TableType::EXPORTEDTYPE:
    {
        Il2CppMetadataTypeHandle typeHandle = GetAssemblyExportedTypeHandleFromRawIndex(rowIndex - 1);
        if (typeHandle == nullptr)
        {
            TEMP_FORMAT(errMsg, "exported type not find. namespace:%s name:%s", namespaze, name);
            utils::ExceptionUtil::RaiseExecutionEngineException(errMsg);
        }
        void* iter = nullptr;
        while (Il2CppMetadataTypeHandle nestedTypeHandle = interop::Il2CppApi::GetNestedTypes(typeHandle, &iter))
        {
            HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(nestedTypeDef, nestedTypeHandle);
            const char* nestedTypeName = interop::Il2CppApi::GetCStringFromIndex(nestedTypeDef->nameIndex);
            if (strcmp(nestedTypeName, name) == 0)
            {
                return nestedTypeHandle;
            }
        }
        TEMP_FORMAT(errMsg2, "nested type not find.name:%s", name);
        utils::ExceptionUtil::RaiseExecutionEngineException(errMsg2);
        break;
    }
    default:
        utils::ExceptionUtil::RaiseNotSupportedException("not support table type");
        break;
    }
}
} // namespace metadata
} // namespace hybridclr