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
#include "../CommonDef.h"

#include "vm/String.h"

#include "MetadataDef.h"
#include "BlobReader.h"

namespace hybridclr
{
namespace metadata
{

enum class LoadImageErrorCode
{
    OK = 0,
    BAD_IMAGE,
    NOT_IMPLEMENT,
    AOT_ASSEMBLY_NOT_FIND,
    HOMOLOGOUS_ONLY_SUPPORT_AOT_ASSEMBLY,
    HOMOLOGOUS_ASSEMBLY_HAS_BEEN_LOADED,
    INVALID_HOMOLOGOUS_MODE,
    PDB_BAD_FILE,
    UNKNOWN_IMAGE_FORMAT,
    UNSUPPORT_FORMAT_VERSION,
    UNMATCH_FORMAT_VARIANT,
};

// Logical metadata reader. Image / PdbSymbolStore depend on this, not CliMetaImage.
class ICliMetaReader
{
  public:
    virtual ~ICliMetaReader() = default;

    // --- load / container setup (PE or PDB loader) ---
    virtual void SetImageData(const void* imageData, size_t length) = 0;
    virtual void ClearSections() = 0;
    virtual void AddSection(const SectionHeader& section) = 0;
    virtual void SetEntryPointToken(uint32_t token) = 0;
    virtual bool LoadMetadata(uint32_t metadataRva, uint32_t metadataSize) = 0;

    virtual const byte* GetImageData() const = 0;
    virtual uint32_t GetImageLength() const = 0;
    virtual uint32_t GetEntryPointToken() const = 0;
    virtual const byte* GetDataPtrByImageOffset(uint32_t imageOffset) const = 0;
    virtual bool TranslateRVAToImageOffset(uint32_t rvaOffset, uint32_t& imageOffset) const = 0;

    // --- heaps / tables ---
    virtual Il2CppString* GetUserStringBlogByIndex(uint32_t index) const = 0;
    virtual const char* GetStringFromRawIndex(StringIndex index) const = 0;
    virtual const byte* GetBlobFromRawIndex(StringIndex index) const = 0;
    virtual BlobReader GetBlobReaderByRawIndex(uint32_t rawIndex) const = 0;
    virtual const uint8_t* GetFieldOrParameterDefalutValueByRawIndex(uint32_t index) const = 0;
    virtual uint32_t GetImageOffsetOfBlob(Il2CppTypeEnum type, uint32_t index) const = 0;

    virtual const Table& GetTable(TableType type) const = 0;
    virtual uint32_t GetTableRowNum(TableType tableIndex) const = 0;

    // --- row readers (logical Tb*; physical layout is implementation-defined) ---
    //!!!{{ICLI_META_READ_DECLS
#include "ICliMetaReader_Reads.gen.h"
    //!!!}}ICLI_META_READ_DECLS
};

} // namespace metadata
} // namespace hybridclr
