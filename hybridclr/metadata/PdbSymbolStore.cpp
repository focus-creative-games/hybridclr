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

#include "PdbSymbolStore.h"

#include <algorithm>
#include <memory>
#include <string>

#include "vm/MetadataLock.h"

#include "../interp/InterpreterDefs.h"
#include "../interp/InterpMethodInfoPublish.h"

#include "BlobReader.h"
#include "CliMetaImage.h"
#include "TokenUtil.h"
#include "MetadataIndex.h"
#include "MetadataUtil.h"
#include "MemberResolve.h"
#include "../utils/StringUtil.h"

namespace hybridclr
{
namespace metadata
{
namespace
{
template<typename T>
struct PdbDataDeleter
{
    void operator()(T* data) const
    {
        data->~T();
        HYBRIDCLR_FREE(data);
    }
};
} // namespace

constexpr uint32_t kHiddenLine = 0xfeefee;

PdbSymbolStore::PdbSymbolStore() : _cliMeta(nullptr)
{
}

PdbSymbolStore::~PdbSymbolStore()
{
    if (_cliMeta)
    {
        delete _cliMeta;
        _cliMeta = nullptr;
    }
}

bool PdbSymbolStore::Load(const void* pdbBytes, size_t pdbLength)
{
    if (_cliMeta)
    {
        delete _cliMeta;
        _cliMeta = nullptr;
    }
    _cliMeta = new CliMetaImage();
    _cliMeta->SetImageData(pdbBytes, pdbLength);
    _cliMeta->ClearSections();
    _cliMeta->AddSection({0, (uint32_t)pdbLength, 0});
    _cliMeta->SetEntryPointToken(0);
    return _cliMeta->LoadMetadata(0, (uint32_t)pdbLength);
}

uint32_t PdbSymbolStore::FindILOffsetByIROffset(const il2cpp::utils::dynamic_array<ILMapper>& ilMapper, uint32_t irOffset)
{
    auto it =
        std::upper_bound(ilMapper.begin(), ilMapper.end(), irOffset, [](uint32_t irOffset, const ILMapper& mapper) { return irOffset < mapper.irOffset; });
    if (it != ilMapper.begin())
    {
        auto next = it;
        if (next != ilMapper.end())
        {
            IL2CPP_ASSERT(next->irOffset > irOffset);
        }
        --it;
        IL2CPP_ASSERT(it->irOffset <= irOffset);
        return it->ilOffset;
    }
    return 0;
}

const PdbSymbolStore::SymbolSequencePoint* PdbSymbolStore::FindSequencePoint(const il2cpp::utils::dynamic_array<SymbolSequencePoint>& sequencePoints,
                                                                             uint32_t ilOffset)
{
    auto it = std::upper_bound(sequencePoints.begin(), sequencePoints.end(), ilOffset,
                               [](uint32_t ilOffset, const SymbolSequencePoint& ssp) { return ilOffset < ssp.ilOffset; });
    if (it != sequencePoints.begin())
    {
        auto next = it;
        if (next != sequencePoints.end())
        {
            IL2CPP_ASSERT(next->ilOffset > ilOffset);
        }
        --it;
        IL2CPP_ASSERT(it->ilOffset <= ilOffset);
        return &(*it);
    }
    return nullptr;
}

const PdbSymbolStore::SymbolDocumentData* PdbSymbolStore::GetDocument(uint32_t documentToken)
{
    const Table& tableMeta = _cliMeta->GetTable(TableType::DOCUMENT);
    uint32_t rowIndex = TokenUtil::DecodeTokenRowIndex(documentToken);
    if (rowIndex == 0 || rowIndex > tableMeta.rowNum)
    {
        return nullptr;
    }

    auto it = _documents.find(documentToken);
    if (it != _documents.end())
    {
        return it->second;
    }

    TbDocument document = _cliMeta->ReadDocument(rowIndex);
    SymbolDocumentData* documentData = new (HYBRIDCLR_MALLOC_ZERO(sizeof(SymbolDocumentData))) SymbolDocumentData();
    BlobReader reader = _cliMeta->GetBlobReaderByRawIndex(document.name);

    char sep = (char)reader.ReadByte();
    std::string sourceFileNames;
    bool first = true;
    while (reader.NonEmpty())
    {
        if (sep && !first)
        {
            sourceFileNames.push_back(sep);
        }
        uint32_t sourceFileNameIndex = reader.ReadCompressedUint32();
        if (sourceFileNameIndex > 0)
        {
            BlobReader sourceFileNameReader = _cliMeta->GetBlobReaderByRawIndex(sourceFileNameIndex);
            sourceFileNames.append((const char*)sourceFileNameReader.GetData(), sourceFileNameReader.GetLength());
        }
        first = false;
    }
    documentData->sourceFiles = utils::StringUtil::CopyString(sourceFileNames.c_str());

    _documents.add(documentToken, documentData);
    return documentData;
}

void PdbSymbolStore::SetupStackFrameInfo(const MethodInfo* method, const void* ip, Il2CppStackFrameInfo& stackFrame)
{
    const hybridclr::interp::InterpMethodInfo* imi = hybridclr::interp::InterpMethodInfoPublish::Load(method);
    if (!imi)
        return;
    SetupStackFrameInfo(method, imi, ip, stackFrame);
}

void PdbSymbolStore::SetupStackFrameInfo(const MethodInfo* method, const hybridclr::interp::InterpMethodInfo* imi, const void* ip,
                                         Il2CppStackFrameInfo& stackFrame)
{
    if (!imi)
        return;
    il2cpp::os::FastAutoLock lock(&il2cpp::vm::g_MetadataLock);
    auto it = _methodInfos.find(imi);
    if (it == _methodInfos.end())
    {
        return;
    }
    const SymbolMethodInfoData* methodInfoData = it->second;
    const SymbolMethodDefData* methodData = methodInfoData->methodData;
    const hybridclr::interp::InstructionWord* codes = imi->GetCodes();
    const uint32_t codeLen = imi->GetCodeLength();
    IL2CPP_ASSERT(codes && ip >= (const void*)codes && (const byte*)ip < (const byte*)codes + codeLen);
    const byte* actualIp = (const byte*)ip;

    uint32_t irOffset = (uint32_t)((uintptr_t)actualIp - (uintptr_t)codes);
    uint32_t ilOffset = FindILOffsetByIROffset(methodInfoData->ilMapper, irOffset);
    if (ilOffset > 0)
    {
        --ilOffset;
    }
    stackFrame.ilOffset = ilOffset;

    const SymbolSequencePoint* ssp = FindSequencePoint(methodData->sequencePoints, ilOffset);
    if (!ssp)
    {
        stackFrame.sourceCodeLineNumber = 0;
        return;
    }

    stackFrame.sourceCodeLineNumber = ssp->line;

    stackFrame.filePath = GetDocumentName(ssp->document);
}

void PdbSymbolStore::SetMethodDebugInfo(const MethodInfo* method, const hybridclr::interp::InterpMethodInfo* imi,
                                        const il2cpp::utils::dynamic_array<ILMapper>& ilMapper)
{
    IL2CPP_ASSERT(method && imi);
    SymbolMethodDefData* methodData = GetMethodDataFromCache(method->token);
    if (!methodData)
    {
        return;
    }

    auto it = _methodInfos.find(imi);
    if (it != _methodInfos.end())
    {
        // Same imi re-registered (unusual); refresh map in place.
        il2cpp::utils::dynamic_array<ILMapper> replacement;
        replacement = ilMapper;
        it->second->ilMapper.swap(replacement);
        it->second->methodData = methodData;
        return;
    }

    SymbolMethodInfoData* methodInfoData = new (HYBRIDCLR_MALLOC_ZERO(sizeof(SymbolMethodInfoData))) SymbolMethodInfoData();
    std::unique_ptr<SymbolMethodInfoData, PdbDataDeleter<SymbolMethodInfoData>> owner(methodInfoData);
    methodInfoData->methodData = methodData;
    methodInfoData->ilMapper = ilMapper;
    _methodInfos.add(imi, methodInfoData);
    owner.release();
}

// Retain the range query for future debugger support. Stack-trace mapping
// uses FindSequencePoint independently.
// bool PdbSymbolStore::HasVisibleSequencePoint(uint32_t methodToken, uint32_t begin, uint32_t end)
// {
//     const SymbolMethodDefData* method = GetMethodDataFromCache(methodToken);
//     if (!method || method->sequencePoints.empty())
//         return false;
//     const auto& points = method->sequencePoints;
//     auto point = std::lower_bound(points.begin(), points.end(), begin,
//                                  [](const SymbolSequencePoint& candidate, uint32_t offset) { return candidate.ilOffset < offset; });
//     for (; point != points.end() && point->ilOffset < end; ++point)
//     {
//         if (point->line != kHiddenLine)
//             return true;
//     }
//     return false;
// }

PdbSymbolStore::SymbolMethodDefData* PdbSymbolStore::GetMethodDataFromCache(uint32_t methodToken)
{
    const Table& tableMeta = _cliMeta->GetTable(TableType::METHODDEBUGINFORMATION);
    uint32_t rowIndex = hybridclr::metadata::TokenUtil::DecodeTokenRowIndex(methodToken);
    if (rowIndex == 0 || rowIndex > tableMeta.rowNum)
    {
        return nullptr;
    }

    auto it = _methods.find(methodToken);
    if (it != _methods.end())
    {
        return it->second;
    }

    SymbolMethodDefData* methodData = new (HYBRIDCLR_MALLOC_ZERO(sizeof(SymbolMethodDefData))) SymbolMethodDefData();
    std::unique_ptr<SymbolMethodDefData, PdbDataDeleter<SymbolMethodDefData>> owner(methodData);

    TbMethodDebugInformation smb = _cliMeta->ReadMethodDebugInformation(rowIndex);
    methodData->document = smb.document;
    if (smb.sequencePoints > 0)
    {
        auto& sequencePoints = methodData->sequencePoints;
        BlobReader reader = _cliMeta->GetBlobReaderByRawIndex(smb.sequencePoints);
        uint32_t localSignature = reader.ReadCompressedUint32();
        (void)localSignature;
        uint32_t document = smb.document ? smb.document : reader.ReadCompressedUint32();
        int32_t prevStartLine = -1;
        int32_t prevStartColumn = -1;
        while (reader.NonEmpty())
        {
            uint32_t deltaIlOffset = reader.ReadCompressedUint32();
            if (deltaIlOffset == 0 && !sequencePoints.empty())
            {
                document = reader.ReadCompressedUint32();
                continue;
            }
            uint32_t deltaLines = reader.ReadCompressedUint32();
            int32_t deltaColumns = deltaLines == 0 ? reader.ReadCompressedUint32() : reader.ReadCompressedInt32();

            uint32_t ilOffset = sequencePoints.empty() ? deltaIlOffset : sequencePoints.back().ilOffset + deltaIlOffset;

            SymbolSequencePoint ssp = {};
            ssp.document = document;
            ssp.ilOffset = ilOffset;
            if (deltaLines == 0 && deltaColumns == 0)
            {
                ssp.line = ssp.endLine = kHiddenLine;
                ssp.column = ssp.endColumn = 0;
            }
            else
            {
                if (prevStartColumn < 0)
                {
                    prevStartLine = reader.ReadCompressedUint32();
                    prevStartColumn = reader.ReadCompressedUint32();
                }
                else
                {
                    prevStartLine += reader.ReadCompressedInt32();
                    prevStartColumn += reader.ReadCompressedInt32();
                }
                ssp.line = prevStartLine;
                ssp.endLine = prevStartLine + deltaLines;
                ssp.column = prevStartColumn;
                ssp.endColumn = prevStartColumn + deltaColumns;
            }
            sequencePoints.push_back(ssp);
        }
    }

    _methods.add(methodToken, methodData);
    return owner.release();
}
} // namespace metadata
} // namespace hybridclr
