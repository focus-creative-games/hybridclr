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
#include <algorithm>
#include <cstring>
#include <vector>

#include "ICliMetaReader.h"
#include "CliMetaVariant.gen.h"
#include "MetadataIndex.h"
#include "../utils/ByteOrder.h"

namespace hybridclr
{
namespace metadata
{

// Standard ECMA metadata implementation of ICliMetaReader.
class CliMetaImage : public ICliMetaReader
{
  public:
    CliMetaImage()
        : _imageData(nullptr), _imageLength(0), _ptrRawDataEnd(nullptr), _streamStringHeap{}, _streamUS{}, _streamBlobHeap{}, _streamGuidHeap{},
          _streamTables{}, _4byteStringIndex(false), _4byteGUIDIndex(false), _4byteBlobIndex(false), _entryPointToken(0)
    {
    }

    ~CliMetaImage() override
    {
        if (_imageData)
        {
            HYBRIDCLR_FREE((void*)_imageData);
            _imageData = nullptr;
        }
    }

    void SetImageData(const void* imageData, size_t length) override
    {
        _imageData = (const byte*)imageData;
        _imageLength = length <= UINT32_MAX ? (uint32_t)length : 0;
        _ptrRawDataEnd = _imageData ? _imageData + _imageLength : nullptr;
    }

    void SetSections(std::vector<SectionHeader> sections)
    {
        _sections = std::move(sections);
    }

    void ClearSections() override
    {
        _sections.clear();
    }

    void AddSection(const SectionHeader& section) override
    {
        _sections.push_back(section);
    }

    void SetEntryPointToken(uint32_t token) override
    {
        _entryPointToken = token;
    }

    bool LoadMetadata(uint32_t metadataRva, uint32_t metadataSize) override;

    bool PostLoadStreams()
    {
        return true;
    }

    bool PostLoadTables()
    {
        return true;
    }

    Il2CppString* GetUserStringBlogByIndex(uint32_t index) const override
    {
        IL2CPP_ASSERT(index >= 0 && (uint32_t)index < _streamUS.size);
        const byte* str = _streamUS.data + index;
        uint32_t lengthSize;
        uint32_t stringLength = BlobReader::ReadCompressedUint32(str, lengthSize);
        return CreateUserString((const char*)(str + lengthSize), stringLength);
    }

    const char* GetStringFromRawIndex(StringIndex index) const override
    {
        IL2CPP_ASSERT(MetadataIndex::DecodeImageIndex(index) == 0);
        IL2CPP_ASSERT(index >= 0 && (uint32_t)index < _streamStringHeap.size);
        return (const char*)(_streamStringHeap.data + index);
    }

    const byte* GetBlobFromRawIndex(StringIndex index) const override
    {
        IL2CPP_ASSERT(MetadataIndex::DecodeImageIndex(index) == 0);
        IL2CPP_ASSERT(index == 0 || (index > 0 && (size_t)index < _streamBlobHeap.size));
        return _streamBlobHeap.data + index;
    }

    const uint8_t* GetFieldOrParameterDefalutValueByRawIndex(uint32_t index) const override
    {
        return _imageData + index;
    }

    static BlobReader DecodeBlob(const byte* buf)
    {
        uint32_t sizeLength;
        uint32_t length = BlobReader::ReadCompressedUint32(buf, sizeLength);
        return BlobReader(buf + sizeLength, length);
    }

    BlobReader GetBlobReaderByRawIndex(uint32_t rawIndex) const override
    {
        IL2CPP_ASSERT(MetadataIndex::DecodeImageIndex(rawIndex) == 0);
        const byte* buf = _streamBlobHeap.data + rawIndex;
        return DecodeBlob(buf);
    }

    uint32_t GetImageOffsetOfBlob(Il2CppTypeEnum type, uint32_t index) const override
    {
        if (type != IL2CPP_TYPE_STRING)
        {
            return (uint32_t)(GetBlobReaderByRawIndex(index).GetData() - _imageData);
        }
        else
        {
            return (uint32_t)(_streamBlobHeap.data + index - _imageData);
        }
    }

    const byte* GetDataPtrByImageOffset(uint32_t imageOffset) const override
    {
        IL2CPP_ASSERT(imageOffset < _imageLength);
        return _imageData + imageOffset;
    }

    const byte* GetImageData() const override
    {
        return _imageData;
    }

    uint32_t GetImageLength() const override
    {
        return _imageLength;
    }

    uint32_t GetEntryPointToken() const override
    {
        return _entryPointToken;
    }

    const Table& GetTable(TableType type) const override
    {
        return _tables[(int)type];
    }

    uint32_t GetTableRowNum(TableType tableIndex) const override
    {
        return _tables[(int)tableIndex].rowNum;
    }

    bool TranslateRVAToImageOffset(uint32_t rvaOffset, uint32_t& imageOffset) const override
    {
        for (const SectionHeader& sh : _sections)
        {
            if (sh.virtualAddressBegin <= rvaOffset && rvaOffset < sh.virtualAddressEnd)
            {
                imageOffset = sh.ptrRawDataRelatedToVirtualAddress + rvaOffset;
                return true;
            }
        }
        return false;
    }

    bool LoadStreamHeaders(uint32_t metadataRva, uint32_t metadataSize);
    bool ValidateStreams() const;
    bool LoadTables();

    uint32_t ComputStringIndexByte() const
    {
        return _4byteStringIndex ? 4 : 2;
    }

    uint32_t ComputGUIDIndexByte() const
    {
        return _4byteGUIDIndex ? 4 : 2;
    }

    uint32_t ComputBlobIndexByte() const
    {
        return _4byteBlobIndex ? 4 : 2;
    }

    uint32_t ComputTableIndexByte(TableType tableIndex) const
    {
        return _tables[(int)tableIndex].rowNum < 65536 ? 2 : 4;
    }

    uint32_t ComputIndexByte(uint32_t maxRowNum, uint32_t tagBitNum) const
    {
        return maxRowNum < (65536u >> tagBitNum) ? 2 : 4;
    }

    uint32_t ComputTableIndexByte(TableType t1, TableType t2, uint32_t tagBitNum) const
    {
        uint32_t n = GetTableRowNum(t1);
        n = std::max(n, GetTableRowNum(t2));
        return ComputIndexByte(n, tagBitNum);
    }

    uint32_t ComputTableIndexByte(TableType t1, TableType t2, TableType t3, uint32_t tagBitNum) const
    {
        uint32_t n = GetTableRowNum(t1);
        n = std::max(n, GetTableRowNum(t2));
        n = std::max(n, GetTableRowNum(t3));
        return ComputIndexByte(n, tagBitNum);
    }

    uint32_t ComputTableIndexByte(TableType t1, TableType t2, TableType t3, TableType t4, uint32_t tagBitNum) const
    {
        uint32_t n = GetTableRowNum(t1);
        n = std::max(n, GetTableRowNum(t2));
        n = std::max(n, GetTableRowNum(t3));
        n = std::max(n, GetTableRowNum(t4));
        return ComputIndexByte(n, tagBitNum);
    }

    uint32_t ComputTableIndexByte(TableType t1, TableType t2, TableType t3, TableType t4, TableType t5, uint32_t tagBitNum) const
    {
        uint32_t n = GetTableRowNum(t1);
        n = std::max(n, GetTableRowNum(t2));
        n = std::max(n, GetTableRowNum(t3));
        n = std::max(n, GetTableRowNum(t4));
        n = std::max(n, GetTableRowNum(t5));
        return ComputIndexByte(n, tagBitNum);
    }

    uint32_t ComputTableIndexByte(const TableType* ts, int num, uint32_t tagBitNum) const
    {
        uint32_t n = 0;
        for (int i = 0; i < num; i++)
        {
            n = std::max(n, GetTableRowNum(ts[i]));
        }
        return ComputIndexByte(n, tagBitNum);
    }

    //!!!{{CLI_META_READ_DECLS
#include "CliMetaImage_Reads.gen.h"
    //!!!}}CLI_META_READ_DECLS

  protected:
    const byte* GetTableRowPtr(TableType type, uint32_t rawIndex) const
    {
        auto& tb = _tables[(int)type];
        IL2CPP_ASSERT(rawIndex > 0 && rawIndex <= tb.rowNum);
        return tb.data + tb.rowMetaDataSize * (rawIndex - 1);
    }

    uint32_t ReadColumn(const byte* data, uint32_t offset, uint32_t size) const
    {
        const byte* dataPtr = data + offset;
        switch (size)
        {
        case 1:
            return *dataPtr;
        case 2:
            return utils::ByteOrder::GetU2LittleEndian(dataPtr);
        case 4:
            return utils::ByteOrder::GetU4LittleEndian(dataPtr);
        default:
            IL2CPP_ASSERT(false);
            return 0;
        }
    }

    static Il2CppString* CreateUserString(const char* str, uint32_t length)
    {
        if (length == 0)
        {
            return il2cpp::vm::String::Empty();
        }
        else
        {
            IL2CPP_ASSERT(length % 2 == 1);
            UserStringEncoding charEncoding = (UserStringEncoding)str[length - 1];
            (void)charEncoding;
            return il2cpp::vm::String::NewUtf16((const Il2CppChar*)str, (length - 1) / 2);
        }
    }

    bool ValidateVariantFingerprint() const;

    const byte* _imageData;
    uint32_t _imageLength;
    const byte* _ptrRawDataEnd;

    std::vector<SectionHeader> _sections;

    uint32_t _entryPointToken;

    CliStream _streamStringHeap;
    CliStream _streamUS;
    CliStream _streamBlobHeap;
    CliStream _streamGuidHeap;
    CliStream _streamTables;

    bool _4byteStringIndex;
    bool _4byteGUIDIndex;
    bool _4byteBlobIndex;

    Table _tables[TABLE_NUM];
};
} // namespace metadata
} // namespace hybridclr
