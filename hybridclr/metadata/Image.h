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
#include <vector>
#include <unordered_map>
#include <tuple>

#include "vm/GlobalMetadataFileInternals.h"
#include "gc/GarbageCollector.h"
#include "gc/Allocator.h"
#include "gc/AppendOnlyGCHashMap.h"
#include "utils/Il2CppHashMap.h"
#include "utils/HashUtils.h"

#include "ICliMetaReader.h"
#include "VTableSetup.h"
#include "TokenUtil.h"
#include "MetadataIndex.h"
#include "MetadataUtil.h"
#include "MemberResolve.h"
#include "PdbSymbolStore.h"
#include "../interop/Il2CppApi.h"

namespace hybridclr
{
namespace metadata
{

typedef std::tuple<uint32_t, const Il2CppGenericContext*> TokenGenericContextType;

struct TokenGenericContextTypeHash
{
    size_t operator()(const TokenGenericContextType x) const noexcept
    {
        return std::get<0>(x) * 0x9e3779b9 + (size_t)std::get<1>(x);
    }
};

struct TokenGenericContextTypeEqual
{
    bool operator()(const TokenGenericContextType a, const TokenGenericContextType b) const
    {
        return std::get<0>(a) == std::get<0>(b) && std::get<1>(a) == std::get<1>(b);
    }
};

typedef Il2CppHashMap<std::tuple<uint32_t, const Il2CppGenericContext*>, void*, TokenGenericContextTypeHash, TokenGenericContextTypeEqual>
    Token2RuntimeHandleMap;

class Image
{
  public:
    ICliMetaReader& GetMetaReader()
    {
        return *_rawImage;
    }

    LoadImageErrorCode InitRawImage(const void* imageData, size_t length);

    PdbSymbolStore* GetPDBImage() const
    {
        return _pdbImage;
    }

    LoadImageErrorCode LoadPDB(const void* pdbBytes, size_t pdbLength)
    {
        _pdbImage = new PdbSymbolStore();
        if (!_pdbImage->Load(pdbBytes, pdbLength))
        {
            delete _pdbImage;
            _pdbImage = nullptr;
            return LoadImageErrorCode::PDB_BAD_FILE;
        }
        return LoadImageErrorCode::OK;
    }

    // misc
    bool IsValueTypeFromToken(TableType tableType, uint32_t rowIndex);
    bool IsThreadStaticCtorToken(TableType tableType, uint32_t rowIndex);
    void ReadMemberRefParentFromToken(Il2CppMetadataGenericContainerHandle klassGenericContainer, Il2CppMetadataGenericContainerHandle methodGenericContainer,
                                      TableType tableType, uint32_t rowIndex, ResolveMemberRefParent& ret);
    const Il2CppType* ReadTypeFromMemberRefParent(Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                                  Il2CppMetadataGenericContainerHandle methodGenericContainer, TableType tableType, uint32_t rowIndex);

    const Il2CppType* GetIl2CppType(uint32_t assemblyRefIndex, uint32_t typeNamespace, uint32_t typeName, bool raiseExceptionIfNotFound);
    static Il2CppClass* FindNetStandardExportedType(const char* namespaceStr, const char* nameStr);
    // type
    const Il2CppType* ReadType(BlobReader& reader, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                               Il2CppMetadataGenericContainerHandle methodGenericContainer);

    const Il2CppType* ReadTypeFromTypeDef(uint32_t rowIndex);
    const Il2CppType* ReadTypeFromTypeRef(uint32_t rowIndex);
    const Il2CppType* ReadTypeFromTypeSpec(Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                           Il2CppMetadataGenericContainerHandle methodGenericContainer, uint32_t rowIndex);
    const Il2CppType* ReadTypeFromToken(Il2CppMetadataGenericContainerHandle klassGenericContainer, Il2CppMetadataGenericContainerHandle methodGenericContainer,
                                        TableType tableType, uint32_t rowIndex);

    virtual const Il2CppType* ReadTypeFromResolutionScope(uint32_t scope, uint32_t typeNamespace, uint32_t typeName);

    const Il2CppType* ReadArrayType(BlobReader& reader, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                    Il2CppMetadataGenericContainerHandle methodGenericContainer);
    const Il2CppGenericClass* ReadGenericClass(BlobReader& reader, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                               Il2CppMetadataGenericContainerHandle methodGenericContainer);

    // signature
    void ReadMemberRefSig(Il2CppMetadataGenericContainerHandle klassGenericContainer, TbMemberRef& data, ResolveMemberRefSig& signature);
    void ReadFieldRefSig(BlobReader& reader, Il2CppMetadataGenericContainerHandle klassGenericContainer, FieldRefSig& field);
    void ReadMethodRefSig(BlobReader& reader, MethodRefSig& method);
    const Il2CppGenericInst* ReadMethodSpecInstantiation(uint32_t signatureIdx, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                                         Il2CppMetadataGenericContainerHandle methodGenericContainer);
    void ReadLocalVarSig(BlobReader& reader, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                         Il2CppMetadataGenericContainerHandle methodGenericContainer, il2cpp::utils::dynamic_array<const Il2CppType*>& vars);
    void ReadStandAloneSig(uint32_t signatureIdx, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                           Il2CppMetadataGenericContainerHandle methodGenericContainer, ResolveStandAloneMethodSig& sig);

    // resolve from token
    void ReadResolveMemberRefFromMemberRef(Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                           Il2CppMetadataGenericContainerHandle methodGenericContainer, uint32_t rowIndex, ResolveMemberRef& ret);
    void ReadMethodRefInfoFromToken(Il2CppMetadataGenericContainerHandle klassGenericContainer, Il2CppMetadataGenericContainerHandle methodGenericContainer,
                                    TableType tableType, uint32_t rowIndex, MethodRefInfo& ret);
    void ReadMethodRefInfoFromMemberRef(Il2CppMetadataGenericContainerHandle klassGenericContainer, Il2CppMetadataGenericContainerHandle methodGenericContainer,
                                        uint32_t rowIndex, MethodRefInfo& ret);
    const MethodInfo* ResolveMethodInfo(const Il2CppType* type, const char* resolveMethodName, const MethodRefSig& resolveSig,
                                        const Il2CppGenericInst* genericInstantiation, const Il2CppGenericContext* genericContext);

    const void* ReadRuntimeHandleFromMemberRef(Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                               Il2CppMetadataGenericContainerHandle methodGenericContainer, const Il2CppGenericContext* genericContext,
                                               uint32_t rowIndex);

    void ReadFieldRefInfoFromMemberRef(Il2CppMetadataGenericContainerHandle klassGenericContainer, Il2CppMetadataGenericContainerHandle methodGenericContainer,
                                       uint32_t rowIndex, FieldRefInfo& ret);
    void ReadMethodBody(const Il2CppMethodDefinition& methodDef, const TbMethod& methodData, MethodBody& body);

    Il2CppString* GetIl2CppUserStringFromRawIndex(StringIndex index);
    Il2CppClass* GetClassFromToken(Token2RuntimeHandleMap& tokenCache, uint32_t token, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                   Il2CppMetadataGenericContainerHandle methodGenericContainer, const Il2CppGenericContext* genericContext);
    const FieldInfo* GetFieldInfoFromFieldRef(const Il2CppType& type, TypeFieldIndex fieldIndex);
    const void* GetRuntimeHandleFromToken(Token2RuntimeHandleMap& tokenCache, uint32_t token, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                          Il2CppMetadataGenericContainerHandle methodGenericContainer, const Il2CppGenericContext* genericContext);
    const MethodInfo* FindImplMethod(Il2CppClass* klass, const MethodInfo* matchMethod);
    const FieldInfo* GetFieldInfoFromToken(Token2RuntimeHandleMap& tokenCache, uint32_t token, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                           Il2CppMetadataGenericContainerHandle methodGenericContainer, const Il2CppGenericContext* genericContext);
    const MethodInfo* ReadMethodInfoFromToken(Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                              Il2CppMetadataGenericContainerHandle methodGenericContainer, const Il2CppGenericContext* genericContext,
                                              const Il2CppGenericInst* genericInst, TableType tableType, uint32_t rowIndex);
    const MethodInfo* GetMethodInfoFromToken(Token2RuntimeHandleMap& tokenCache, uint32_t token, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                             Il2CppMetadataGenericContainerHandle methodGenericContainer, const Il2CppGenericContext* genericContext);
    const MethodInfo* GetMethodInfo(const Il2CppType* containerType, Il2CppMetadataMethodDefinitionHandle methodHandle, const Il2CppGenericInst* instantiation,
                                    const Il2CppGenericContext* genericContext);
    void GetStandAloneMethodSigFromToken(uint32_t token, Il2CppMetadataGenericContainerHandle klassGenericContainer,
                                         Il2CppMetadataGenericContainerHandle methodGenericContainer, const Il2CppGenericContext* genericContext,
                                         ResolveStandAloneMethodSig& methodSig);
    void ReadFieldRefInfoFromToken(Il2CppMetadataGenericContainerHandle klassGenericContainer, Il2CppMetadataGenericContainerHandle methodGenericContainer,
                                   TableType tableType, uint32_t rowIndex, FieldRefInfo& ret);

    virtual const Il2CppType* GetModuleIl2CppType(uint32_t moduleRowIndex, uint32_t typeNamespace, uint32_t typeName, bool raiseExceptionIfNotFound) = 0;
    virtual const Il2CppType* GetIl2CppTypeFromRawTypeDefIndex(uint32_t index) = 0;
    virtual Il2CppMetadataGenericContainerHandle GetGenericContainerByRawIndex(uint32_t index) = 0;
    virtual Il2CppMetadataGenericContainerHandle GetGenericContainerByTypeDefRawIndex(int32_t typeDefIndex) = 0;
    virtual Il2CppMetadataMethodDefinitionHandle GetMethodHandleFromRawIndex(uint32_t index) = 0;

    virtual MethodBody* GetMethodBody(uint32_t token) = 0;
    virtual void ReadFieldRefInfoFromFieldDefToken(uint32_t rowIndex, FieldRefInfo& ret) = 0;
    virtual void InitRuntimeMetadatas() = 0;

  protected:
    Image() : _rawImage(nullptr), _pdbImage(nullptr)
    {
    }

    virtual ~Image()
    {
        if (_rawImage)
        {
            delete _rawImage;
            _rawImage = nullptr;
        }
        if (_pdbImage)
        {
            delete _pdbImage;
            _pdbImage = nullptr;
        }
    }

    const Il2CppAssembly* GetLoadedAssembly(const char* assemblyName)
    {
        return interop::Il2CppApi::FindAssemblyByName(assemblyName);
    }

    ICliMetaReader* _rawImage;
    PdbSymbolStore* _pdbImage;
    il2cpp::gc::AppendOnlyGCHashMap<uint32_t, Il2CppString*, il2cpp::utils::PassThroughHash<uint32_t>> _il2cppStringCache;
};
} // namespace metadata
} // namespace hybridclr