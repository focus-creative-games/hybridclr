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

#include "CliMetaImage.h"
#include "ImageBounds.h"

namespace hybridclr
{
namespace metadata
{

bool CliMetaImage::ValidateVariantFingerprint() const
{
    // Standard ECMA: TableStreamHeader::reserved must be 0.
    const TableStreamHeader* ptrTableHeader = (const TableStreamHeader*)_streamTables.data;
    if (ptrTableHeader == nullptr || _streamTables.size < 24)
    {
        return false;
    }
    if (ptrTableHeader->reserved != 0)
    {
        return false;
    }
    return true;
}

bool CliMetaImage::LoadMetadata(uint32_t metadataRva, uint32_t metadataSize)
{
    if (!LoadStreamHeaders(metadataRva, metadataSize))
    {
        return false;
    }
    if (!PostLoadStreams())
    {
        return false;
    }

    if (!ValidateStreams())
    {
        return false;
    }
    if (!LoadTables())
    {
        return false;
    }
    if (!PostLoadTables())
    {
        return false;
    }
    return true;
}

bool CliMetaImage::LoadStreamHeaders(uint32_t metadataRva, uint32_t metadataSize)
{
    _streamTables = {};
    _streamStringHeap = {};
    _streamUS = {};
    _streamGuidHeap = {};
    _streamBlobHeap = {};
    uint32_t metaOffset;
    if (!_imageData || !TranslateRVAToImageOffset(metadataRva, metaOffset) ||
        !IsImageRangeValid(_imageLength, metaOffset, metadataSize) || metadataSize < 16)
        return false;
    const byte* metadata = _imageData + metaOffset;
    if (utils::ByteOrder::GetU4LittleEndian(metadata) != 0x424A5342)
        return false;
    const uint32_t versionLength = utils::ByteOrder::GetU4LittleEndian(metadata + 12);
    if (!IsImageRangeValid(metadataSize, 16, versionLength))
        return false;
    size_t cursor = 16 + (size_t)versionLength;
    if (!IsImageRangeValid(metadataSize, cursor, 4))
        return false;
    const uint16_t streamCount = utils::ByteOrder::GetU2LittleEndian(metadata + cursor + 2);
    cursor += 4;
    for (uint16_t i = 0; i < streamCount; ++i)
    {
        if (!IsImageRangeValid(metadataSize, cursor, 8))
            return false;
        const uint32_t offset = utils::ByteOrder::GetU4LittleEndian(metadata + cursor);
        const uint32_t size = utils::ByteOrder::GetU4LittleEndian(metadata + cursor + 4);
        if (!IsImageRangeValid(metadataSize, offset, size))
            return false;
        cursor += 8;
        // Stream names include a terminator and have a maximum encoded size of 32 bytes.
        const size_t nameLimit = std::min((size_t)metadataSize - cursor, (size_t)32);
        const char* name = (const char*)(metadata + cursor);
        const char* terminator = (const char*)std::memchr(name, 0, nameLimit);
        if (!terminator)
            return false;
        const size_t paddedNameSize = ((size_t)(terminator - name) + 1 + 3) & ~(size_t)3;
        if (!IsImageRangeValid(metadataSize, cursor, paddedNameSize))
            return false;
        cursor += paddedNameSize;

        CliStream ignored{};
        CliStream* stream;
        if (!std::strcmp(name, "#~"))
            stream = &_streamTables;
        else if (!std::strcmp(name, "#Strings"))
            stream = &_streamStringHeap;
        else if (!std::strcmp(name, "#US"))
            stream = &_streamUS;
        else if (!std::strcmp(name, "#GUID"))
        {
            if (size % 16 != 0)
                return false;
            stream = &_streamGuidHeap;
        }
        else if (!std::strcmp(name, "#Blob"))
            stream = &_streamBlobHeap;
        else if (!std::strcmp(name, "#-") || !std::strcmp(name, "#Pdb"))
            stream = &ignored;
        else
            return false;
        if (stream->data)
            return false;
        *stream = {name, metadata + offset, size};
    }
    return true;
}

namespace
{
bool ValidateLengthPrefixedHeap(const CliStream& stream)
{
    uint32_t offset = 0;
    while (offset < stream.size)
    {
        const byte* data = stream.data + offset;
        const uint32_t prefixSize = data[0] < 0x80 ? 1 : data[0] < 0xc0 ? 2 : data[0] < 0xe0 ? 4 : 0;
        if (prefixSize == 0 || !IsImageRangeValid(stream.size, offset, prefixSize))
            return false;
        uint32_t lengthSize;
        const uint32_t length = BlobReader::ReadCompressedUint32(data, lengthSize);
        offset += lengthSize;
        if (!IsImageRangeValid(stream.size, offset, length))
            return false;
        offset += length;
    }
    return true;
}
} // namespace

bool CliMetaImage::ValidateStreams() const
{
    // A final NUL bounds every string starting at a valid heap index.
    if (_streamStringHeap.size && _streamStringHeap.data[_streamStringHeap.size - 1] != 0)
        return false;
    return ValidateLengthPrefixedHeap(_streamUS) && ValidateLengthPrefixedHeap(_streamBlobHeap);
}

bool CliMetaImage::LoadTables()
{
    if (!_streamTables.data || _streamTables.size < 24)
        return false;
    TableStreamHeader header{};
    std::memcpy(&header, _streamTables.data, 24);
    const TableStreamHeader* ptrTableHeader = &header;
    if (ptrTableHeader->majorVersion != 2 || ptrTableHeader->minorVersion != 0)
    {
        return false;
    }
    if (!ValidateVariantFingerprint())
    {
        return false;
    }
    if ((ptrTableHeader->heapSizes & ~0x7))
    {
        return false;
    }
    _4byteStringIndex = ptrTableHeader->heapSizes & 0x1;
    _4byteGUIDIndex = ptrTableHeader->heapSizes & 0x2;
    _4byteBlobIndex = ptrTableHeader->heapSizes & 0x4;

    uint64_t validMask = ((uint64_t)1 << TABLE_NUM) - 1;
    const uint64_t unusedMask = ((uint64_t)1 << (int)TableType::UNUSED8) |
        ((uint64_t)1 << (int)TableType::UNUSED9) | ((uint64_t)1 << (int)TableType::UNUSED10);
    if (ptrTableHeader->valid & (~validMask | unusedMask))
    {
        return false;
    }

    uint32_t validTableNum = utils::ByteOrder::GetNotZeroBitCount(ptrTableHeader->valid);
    if (!IsImageRangeValid(_streamTables.size, 24, 4 * validTableNum))
        return false;
    const byte* tableRowNums = _streamTables.data + 24;
    const byte* tableDataBegin = _streamTables.data + 24 + 4 * validTableNum;

    {
        int curValidTableIndex = 0;
        for (int i = 0; i <= MAX_TABLE_INDEX; i++)
        {
            uint64_t mask = (uint64_t)1 << i;
            _tables[i] = {};
            if (ptrTableHeader->valid & mask)
            {
                uint32_t rowNum = utils::ByteOrder::GetU4LittleEndian(tableRowNums + 4 * curValidTableIndex);
                _tables[i].rowNum = rowNum;
                ++curValidTableIndex;
            }
        }
    }

    // Row sizes from ComputTableRowMetaDataSize (ECMA layout). No ColumnId→offset schema table.
    int curValidTableIndex = 0;
    size_t tableOffset = (size_t)(tableDataBegin - _streamTables.data);
    for (int i = 0; i <= MAX_TABLE_INDEX; i++)
    {
        uint64_t mask = (uint64_t)1 << i;
        bool sorted = ptrTableHeader->sorted & mask;
        if (ptrTableHeader->valid & mask)
        {
            uint32_t rowNum = utils::ByteOrder::GetU4LittleEndian(tableRowNums + 4 * curValidTableIndex);
            uint32_t metaDataRowSize = ComputTableRowMetaDataSize((TableType)i);
            // Check division before multiplication, including malicious UINT32_MAX row counts.
            if (metaDataRowSize == 0 || rowNum > (_streamTables.size - tableOffset) / metaDataRowSize)
                return false;
            _tables[i] = {_streamTables.data + tableOffset, metaDataRowSize, rowNum, true, sorted};
            tableOffset += (size_t)metaDataRowSize * rowNum;
            ++curValidTableIndex;
        }
        else
        {
            _tables[i] = {nullptr, 0, 0, false, sorted};
        }
    }

    return true;
}

} // namespace metadata
} // namespace hybridclr
