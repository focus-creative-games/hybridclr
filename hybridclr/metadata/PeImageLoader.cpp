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

#include "PeImageLoader.h"

#include <cstring>
#include <algorithm>

#include "Coff.h"
#include "ImageBounds.h"
#include "../utils/ByteOrder.h"

namespace hybridclr
{
namespace metadata
{

const int kOptionalHeaderSize32 = 224;
const int kOptionalHeaderSize64 = 240;
const int kCliHeaderOffset32 = 208;
const int kCliHeaderOffset64 = 224;

bool PeImageLoader::Load(ICliMetaReader& image, const void* imageData, size_t length)
{
    image.SetImageData(imageData, length);
    image.ClearSections();
    // SetImageData also transfers ownership on failure; do not truncate size_t to uint32_t.
    if (!imageData || length > UINT32_MAX)
        return false;
    uint32_t entryPointToken = 0;
    uint32_t metadataRva = 0;
    uint32_t metadataSize = 0;
    if (!ParseCLIHeader(image, entryPointToken, metadataRva, metadataSize))
    {
        return false;
    }
    image.SetEntryPointToken(entryPointToken);
    return image.LoadMetadata(metadataRva, metadataSize);
}

bool PeImageLoader::ParseCLIHeader(ICliMetaReader& image, uint32_t& entryPointToken, uint32_t& metadataRva, uint32_t& metadataSize)
{
    const byte* imageData = image.GetImageData();
    const size_t imageLength = image.GetImageLength();
    if (!imageData || !IsImageRangeValid(imageLength, 0, 0x40) || imageData[0] != 'M' || imageData[1] != 'Z')
        return false;

    const uint32_t lfanew = utils::ByteOrder::GetU4LittleEndian(imageData + 0x3c);
    if (!IsImageRangeValid(imageLength, lfanew, 4 + sizeof(PEHeader)) ||
        std::memcmp(imageData + lfanew, "PE\0\0", 4) != 0)
        return false;

    PEHeader peHeader;
    std::memcpy(&peHeader, imageData + lfanew + 4, sizeof(peHeader));
    if (peHeader.optionalHeadersize != kOptionalHeaderSize32 && peHeader.optionalHeadersize != kOptionalHeaderSize64)
        return false;
    const bool is32BitFormat = peHeader.optionalHeadersize == kOptionalHeaderSize32;
    const size_t optionalOffset = (size_t)lfanew + 4 + sizeof(PEHeader);
    if (!IsImageRangeValid(imageLength, optionalOffset, peHeader.optionalHeadersize))
        return false;
    const byte* optionalHeader = imageData + optionalOffset;
    if (utils::ByteOrder::GetU2LittleEndian(optionalHeader) != (is32BitFormat ? 0x10b : 0x20b))
        return false;
    const uint32_t directoryCount = utils::ByteOrder::GetU4LittleEndian(optionalHeader + (is32BitFormat ? 92 : 108));
    if (directoryCount < 15 || directoryCount > 16)
        return false;

    const size_t sectionOffset = optionalOffset + peHeader.optionalHeadersize;
    if (!IsImageRangeValid(imageLength, sectionOffset, (size_t)peHeader.sections * sizeof(PESectionHeader)))
        return false;
    // Keep file-backed RVA ranges only: virtual zero-fill bytes are not present in a DLL file.
    for (uint16_t i = 0; i < peHeader.sections; ++i)
    {
        PESectionHeader section;
        std::memcpy(&section, imageData + sectionOffset + (size_t)i * sizeof(section), sizeof(section));
        if (!IsImageRangeValid(imageLength, section.ptrRawData, section.sizeOfRawData) ||
            section.virtualSize > UINT32_MAX - section.virtualAddress)
            return false;
        const uint32_t mappedSize = std::min(section.virtualSize ? section.virtualSize : section.sizeOfRawData, section.sizeOfRawData);
        if (mappedSize > UINT32_MAX - section.virtualAddress)
            return false;
        image.AddSection({section.virtualAddress, section.virtualAddress + mappedSize, section.ptrRawData - section.virtualAddress});
    }
    auto translateRange = [&](uint32_t rva, uint32_t size, uint32_t& offset) -> bool {
        if (size == 0 || !image.TranslateRVAToImageOffset(rva, offset) || !IsImageRangeValid(imageLength, offset, size))
            return false;
        for (uint16_t i = 0; i < peHeader.sections; ++i)
        {
            PESectionHeader section;
            std::memcpy(&section, imageData + sectionOffset + (size_t)i * sizeof(section), sizeof(section));
            const uint32_t mappedSize = std::min(section.virtualSize ? section.virtualSize : section.sizeOfRawData, section.sizeOfRawData);
            if (rva >= section.virtualAddress && IsImageRangeValid(mappedSize, rva - section.virtualAddress, size) &&
                offset == (size_t)section.ptrRawData + (rva - section.virtualAddress))
                return true;
        }
        return false;
    };

    PEDirEntry cliEntry;
    std::memcpy(&cliEntry, optionalHeader + (is32BitFormat ? kCliHeaderOffset32 : kCliHeaderOffset64), sizeof(cliEntry));
    uint32_t cliOffset;
    if (cliEntry.size < sizeof(CLIHeader) || !translateRange(cliEntry.rva, cliEntry.size, cliOffset))
        return false;
    CLIHeader cliHeader;
    std::memcpy(&cliHeader, imageData + cliOffset, sizeof(cliHeader));
    if (cliHeader.cb < sizeof(CLIHeader) || cliHeader.cb > cliEntry.size)
        return false;
    uint32_t metadataOffset;
    if (!translateRange(cliHeader.metaData.rva, cliHeader.metaData.size, metadataOffset))
        return false;
    entryPointToken = cliHeader.entryPointToken;
    metadataRva = cliHeader.metaData.rva;
    metadataSize = cliHeader.metaData.size;
    return true;
}

} // namespace metadata
} // namespace hybridclr
