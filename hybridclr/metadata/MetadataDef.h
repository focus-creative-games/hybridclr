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
#include "il2cpp-config.h"

#include "Coff.h"
#include "Tables.h"
#include "il2cpp-metadata.h"

namespace hybridclr
{
namespace metadata
{

enum class CorILMethodFormat : uint8_t
{
    Tiny = 0x2,
    Fat = 0x3,
    MoreSects = 0x8,
    InitLocals = 0x10,
};

enum class CorILSecion : uint8_t
{
    EHTable = 0x1,
    OptILTable = 0x2,
    FatFormat = 0x40,
    MoreSects = 0x80,
};

enum class CorILExceptionClauseType
{
    Exception = 0,
    Filter = 1,
    Finally = 2,
    Fault = 4,
};

struct CorILMethodFatHeader
{
    uint16_t flags : 12;
    uint16_t size : 4;
    uint16_t maxStack;
    uint32_t codeSize;
    uint32_t localVarSigToken;
};

struct CorILEHSmall
{
    uint16_t flags;
    uint16_t tryOffset;
    uint8_t tryLength;
    uint8_t handlerOffset0;
    uint8_t handlerOffset1;
    uint8_t handlerLength;
    uint32_t classTokenOrFilterOffset;
};

static_assert(sizeof(CorILEHSmall) == 12, "sizeof(CorILEHSmall) != 12");

struct CorILEHFat
{
    uint32_t flags;
    uint32_t tryOffset;
    uint32_t tryLength;
    uint32_t handlerOffset;
    uint32_t handlerLength;
    uint32_t classTokenOrFilterOffset;
};

static_assert(sizeof(CorILEHFat) == 24, "sizeof(CorILEHFat) != 24");

struct CorILEHSectionHeaderSmall
{
    uint8_t kind;
    uint8_t dataSize;
    uint16_t reserved;
    CorILEHSmall clauses[0];
};

#pragma pack(push, 1)

struct CorILEHSectionHeaderFat
{
    uint8_t kind;
    uint8_t dataSize0;
    uint8_t dataSize1;
    uint8_t dataSize2;
    CorILEHFat clauses[0];
};

#pragma pack(pop)

const int MAX_TABLE_INDEX = 0x37;
const int TABLE_NUM = MAX_TABLE_INDEX + 1;

class TagBits
{
  public:
    static const uint32_t TypeDefOrRef = 2;
    static const uint32_t HasConstant = 2;
    static const uint32_t HasCustomAttribute = 5;
    static const uint32_t HasFieldMarshal = 1;
    static const uint32_t HasDeclSecurity = 2;
    static const uint32_t MemberRefParent = 3;
    static const uint32_t HasSemantics = 1;
    static const uint32_t MethodDefOrRef = 1;
    static const uint32_t MemberForwarded = 1;
    static const uint32_t Implementation = 2;
    static const uint32_t CustomAttributeType = 3;
    static const uint32_t ResoulutionScope = 2;
    static const uint32_t TypeOrMethodDef = 1;
    static const uint32_t HasCustomDebugInformation = 5;
};

const TableType HasCustomAttributeAssociateTables[] = {
    TableType::METHOD,           TableType::FIELD,        TableType::TYPEREF,
    TableType::TYPEDEF,          TableType::PARAM,        TableType::INTERFACEIMPL,
    TableType::MEMBERREF,        TableType::MODULE,       TableType::DECLSECURITY,
    TableType::PROPERTY,         TableType::EVENT,        TableType::STANDALONESIG,
    TableType::MODULEREF,        TableType::TYPESPEC,     TableType::ASSEMBLY,
    TableType::ASSEMBLYREF,      TableType::FILE,         TableType::EXPORTEDTYPE,
    TableType::MANIFESTRESOURCE, TableType::GENERICPARAM, TableType::GENERICPARAMCONSTRAINT,
    TableType::METHODSPEC,
};

const TableType HasCustomDebugInformation[] = {
    TableType::METHOD,           TableType::FIELD,         TableType::TYPEREF,
    TableType::TYPEDEF,          TableType::PARAM,         TableType::INTERFACEIMPL,
    TableType::MEMBERREF,        TableType::MODULE,        TableType::DECLSECURITY,
    TableType::PROPERTY,         TableType::EVENT,         TableType::STANDALONESIG,
    TableType::MODULEREF,        TableType::TYPESPEC,      TableType::ASSEMBLY,
    TableType::ASSEMBLYREF,      TableType::FILE,          TableType::EXPORTEDTYPE,
    TableType::MANIFESTRESOURCE, TableType::GENERICPARAM,  TableType::GENERICPARAMCONSTRAINT,
    TableType::METHODSPEC,       TableType::DOCUMENT,      TableType::LOCALSCOPE,
    TableType::LOCALVARIABLE,    TableType::LOCALCONSTANT, TableType::IMPORTSCOPE,
};

struct SectionHeader
{
    uint32_t virtualAddressBegin;
    uint32_t virtualAddressEnd;
    uint32_t ptrRawDataRelatedToVirtualAddress;
};

struct ColumnOffsetSize
{
    uint32_t size;
    uint16_t offset;
};

enum class SigType
{
    DEFAULT = 0,
    C = 1,
    ST_STDCALL = 2,
    ST_THISCALL = 3,
    ST_FASTCALL = 4,
    VARARG = 5,
    FIELD = 6,
    LOCAL_VAR = 7,
    PROPERTY_NOT_THIS = 8,
    GENERIC = 0x10,
    SENTINEL = 0x41,
};

const uint32_t kSigMask = 0x0F;

enum class MethodSigFlags
{
    HAS_THIS = 0x20,
    EXPLICITTHIS = 0x40,
    DEFAULT = 0x0,
    VARARG = 0x5,
    GENERIC = 0x10,
};

enum class UserStringEncoding
{
    ASCII = 0,
    Unicode = 1,
};

struct ExceptionClause
{
    CorILExceptionClauseType flags;
    uint32_t tryOffset;
    uint32_t tryLength;
    uint32_t handlerOffsets;
    uint32_t handlerLength;
    uint32_t classTokenOrFilterOffset;
};

struct MethodBody
{
    uint32_t flags;
    uint32_t codeSize;
    const uint8_t* ilcodes;
    uint32_t maxStack;
    uint32_t localVarSigToken;
    std::vector<ExceptionClause> exceptionClauses;
    // optional data sections
};

struct MethodRefInfo
{
    const Il2CppType* containerType; // maybe generic
    Il2CppMetadataMethodDefinitionHandle methodHandle;
    const Il2CppGenericInst* instantiation;
};

struct MethodImpl
{
    MethodRefInfo body;
    MethodRefInfo declaration;
};

struct MethodDefSig
{
    const Il2CppType* classType;
    const char* name;
    uint32_t flags;
    uint32_t genericParamCount;
    const Il2CppType* returnType;
    il2cpp::utils::dynamic_array<const Il2CppType*> params;
};

struct MethodRefSig
{
    uint32_t flags;
    uint32_t genericParamCount;
    const Il2CppType* returnType;
    il2cpp::utils::dynamic_array<const Il2CppType*> params;
};

struct FieldRefSig
{
    const Il2CppType* type;
};

struct FieldRefInfo
{
    const Il2CppType* containerType; // maybe generic
    TypeFieldIndex fieldIndex; // field index in container type
};

struct ResolveModuleRef
{
};

struct ResolveMethodDef
{
    Il2CppMetadataMethodDefinitionHandle methodHandle;
};

struct ResolveMemberRefParent
{
    TableType parentType;
    const Il2CppType* type; // TYPEREF, TYPEDEF,TYPESPEC
    ResolveModuleRef moduleRef;
    ResolveMethodDef methodDef;
};

struct ResolveMemberRefSig
{
    TableType memberType; // FIELDPTR OR METHODPTR
    MethodRefSig method;
    FieldRefSig field;
};

struct ResolveMemberRef
{
    ResolveMemberRefParent parent;
    const char* name;
    ResolveMemberRefSig signature;
};

struct MemberRefInfo
{
    TableType memberType;
    MethodRefInfo method;
    FieldRefInfo field;
};

struct ResolveStandAloneMethodSig
{
    int32_t flags;
    const Il2CppType* returnType;
    il2cpp::utils::dynamic_array<const Il2CppType*> params;
};

enum class MethodSemanticsAttributes
{
    Setter = 0x1,
    Getter = 0x2,
    Other = 0x4,
    AddOn = 0x8,
    RemoveOn = 0x10,
    Fire = 0x20,
};

} // namespace metadata
} // namespace hybridclr
