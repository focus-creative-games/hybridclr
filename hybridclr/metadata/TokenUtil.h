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
#include "MetadataDef.h"

namespace hybridclr
{
namespace metadata
{

class TokenUtil
{
  public:
    static inline TableType DecodeTokenTableType(uint32_t index)
    {
        return TableType(index >> 24);
    }

    static inline uint32_t DecodeTokenRowIndex(uint32_t index)
    {
        return index & 0xFFFFFF;
    }

    static inline SigType DecodeSigType(uint8_t rawSigType)
    {
        return (SigType)(rawSigType & kSigMask);
    }

    static inline uint8_t DecodeSigFlags(uint8_t rawSigType)
    {
        return (uint8_t)(rawSigType & 0xF0);
    }

    static inline uint32_t EncodeToken(TableType type, uint32_t index)
    {
        return ((uint32_t)type << 24) | index;
    }

    static inline void DecodeToken(uint32_t token, TableType& type, uint32_t& rowIndex)
    {
        type = (TableType)(token >> 24);
        rowIndex = token & 0xFFFFFF;
    }

    static inline Il2CppTypeEnum GetElementType(Il2CppTypeEnum encodeType)
    {
        return (Il2CppTypeEnum)((uint8_t)encodeType & 0x3f);
    }

    static inline TableType DecodeTypeDefOrRefOrSpecCodedIndexTableType(uint32_t encodedToken)
    {
        switch (encodedToken & 0x3)
        {
        case 0:
            return TableType::TYPEDEF;
        case 1:
            return TableType::TYPEREF;
        case 2:
            return TableType::TYPESPEC;
        default:
            IL2CPP_ASSERT(false);
            return (TableType)-1;
        }
    }

    static inline uint32_t DecodeTypeDefOrRefOrSpecCodedIndexRowIndex(uint32_t encodedToken)
    {
        return encodedToken >> 2;
    }

    static inline uint32_t EncodeTypeDefOrRefOrSpecCodedIndex(TableType type, uint32_t rowIndex)
    {
        uint32_t tableBits;
        switch (type)
        {
        case TableType::TYPEDEF:
            tableBits = 0;
            break;
        case TableType::TYPEREF:
            tableBits = 1;
            break;
        case TableType::TYPESPEC:
            tableBits = 2;
            break;
        default:
            IL2CPP_ASSERT(0);
            tableBits = 0;
            break;
        }
        return (rowIndex << 2) | tableBits;
    }

    static inline uint32_t ConvertTypeDefOrRefOrSpecToken2CodedIndex(uint32_t token)
    {
        TableType type;
        uint32_t rowIndex;
        DecodeToken(token, type, rowIndex);

        uint32_t tableBits;
        switch (type)
        {
        case TableType::TYPEDEF:
            tableBits = 0;
            break;
        case TableType::TYPEREF:
            tableBits = 1;
            break;
        case TableType::TYPESPEC:
            tableBits = 2;
            break;
        default:
            IL2CPP_ASSERT(0);
            tableBits = 0;
            break;
        }
        return (rowIndex << 2) | tableBits;
    }

    static inline void DecodeResolutionScopeCodedIndex(uint32_t encodedToken, TableType& tokenType, uint32_t& rawIndex)
    {
        switch (encodedToken & 0x3)
        {
        case 0:
            tokenType = TableType::MODULE;
            break;
        case 1:
            tokenType = TableType::MODULEREF;
            break;
        case 2:
            tokenType = TableType::ASSEMBLYREF;
            break;
        case 3:
            tokenType = TableType::TYPEREF;
            break;
        }
        rawIndex = encodedToken >> 2;
    }

    static inline TableType DecodeTypeOrMethodDefCodedIndexTableType(uint32_t encodeIndex)
    {
        switch (encodeIndex & 0x1)
        {
        case 0:
            return TableType::TYPEDEF;
        case 1:
            return TableType::METHOD;
        }
        IL2CPP_ASSERT(false);
        return (TableType)-1;
    }

    static inline uint32_t DecodeTypeOrMethodDefCodedIndexRowIndex(uint32_t encodeIndex)
    {
        return encodeIndex >> 1;
    }

    static inline TableType DecodeMethodDefOrRefCodedIndexTableType(uint32_t token)
    {
        switch (token & 0x1)
        {
        case 0:
            return TableType::METHOD;
        case 1:
            return TableType::MEMBERREF;
        }
        return (TableType)-1;
    }

    static inline uint32_t DecodeMethodDefOrRefCodedIndexRowIndex(uint32_t token)
    {
        return token >> 1;
    }

    static inline uint32_t EncodeMethodDefOrRefCodedIndex(TableType type, uint32_t rowIndex)
    {
        IL2CPP_ASSERT(type == TableType::METHOD || type == TableType::MEMBERREF);
        return (rowIndex << 1) | (type != TableType::METHOD);
    }

    static inline uint32_t ConvertMethodDefOrRefToken2CodedIndex(uint32_t token)
    {
        TableType type;
        uint32_t rowIndex;
        DecodeToken(token, type, rowIndex);
        return EncodeMethodDefOrRefCodedIndex(type, rowIndex);
    }

    static inline TableType DecodeMemberRefParentType(uint32_t token)
    {
        switch (token & 0x7)
        {
        case 0:
            return TableType::TYPEDEF;
        case 1:
            return TableType::TYPEREF;
        case 2:
            return TableType::MODULEREF;
        case 3:
            return TableType::METHOD;
        case 4:
            return TableType::TYPESPEC;
        default:
            IL2CPP_ASSERT(false);
            return (TableType)-1;
        }
    }

    static inline uint32_t DecodeMemberRefParentRowIndex(uint32_t token)
    {
        return token >> 3;
    }

    static inline TableType DecodeFieldDefOrDefType(uint32_t encodeIndex)
    {
        switch (encodeIndex & 0x1)
        {
        case 0:
            return TableType::FIELD;
        case 1:
            return TableType::MEMBERREF;
        }
        return (TableType)-1;
    }

    static inline uint32_t DecodeFieldDefOrDefTypeRowIndex(uint32_t encodeIndex)
    {
        return encodeIndex >> 1;
    }

    static inline uint32_t EncodeFieldDefOrRefCodedIndex(TableType type, uint32_t rowIndex)
    {
        IL2CPP_ASSERT(type == TableType::FIELD || type == TableType::MEMBERREF);
        return (rowIndex << 1) | (type != TableType::FIELD);
    }

    static inline uint32_t ConvertFieldDefOrRefToken2CodedIndex(uint32_t token)
    {
        TableType type;
        uint32_t rowIndex;
        DecodeToken(token, type, rowIndex);
        return EncodeFieldDefOrRefCodedIndex(type, rowIndex);
    }

    static inline TableType DecodeMemberRefParentCodedIndexTableType(uint32_t encodeIndex)
    {
        switch ((encodeIndex & 0x7))
        {
        case 0:
            return TableType::TYPEDEF;
        case 1:
            return TableType::TYPEREF;
        case 2:
            return TableType::MODULEREF;
        case 3:
            return TableType::METHOD;
        case 4:
            return TableType::TYPESPEC;
        default:
            IL2CPP_ASSERT(false);
            return (TableType)-1;
        }
    }

    static inline uint32_t DecodeMemberRefParentCodedIndexRowIndex(uint32_t encodeIndex)
    {
        return encodeIndex >> 3;
    }

    static inline TableType DecodeHasCustomAttributeCodedIndexTableType(uint32_t codedIndex)
    {
        switch (codedIndex & 0x1f)
        {
        case 0:
            return TableType::METHOD;
        case 1:
            return TableType::FIELD;
        case 2:
            return TableType::TYPEREF;
        case 3:
            return TableType::TYPEDEF;
        case 4:
            return TableType::PARAM;
        case 5:
            return TableType::INTERFACEIMPL;
        case 6:
            return TableType::MEMBERREF;
        case 7:
            return TableType::MODULE;
        case 8:
            return TableType::DECLSECURITY;
        case 9:
            return TableType::PROPERTY;
        case 10:
            return TableType::EVENT;
        case 11:
            return TableType::STANDALONESIG;
        case 12:
            return TableType::MODULEREF;
        case 13:
            return TableType::TYPESPEC;
        case 14:
            return TableType::ASSEMBLY;
        case 15:
            return TableType::ASSEMBLYREF;
        case 16:
            return TableType::FILE;
        case 17:
            return TableType::EXPORTEDTYPE;
        case 18:
            return TableType::MANIFESTRESOURCE;
        case 19:
            return TableType::GENERICPARAM;
        case 20:
            return TableType::GENERICPARAMCONSTRAINT;
        case 21:
            return TableType::METHODSPEC;
        default:
            IL2CPP_ASSERT(false);
            return (TableType)-1;
        }
    }

    static inline uint32_t DecodeHasCustomAttributeCodedIndexRowIndex(uint32_t codedIndex)
    {
        return codedIndex >> 5;
    }

    static inline TableType DecodeCustomAttributeTypeCodedIndexTableType(uint32_t codeIndex)
    {
        switch (codeIndex & 0x7)
        {
        case 2:
            return TableType::METHOD;
        case 3:
            return TableType::MEMBERREF;
        default:
            IL2CPP_ASSERT(false);
            return (TableType)-1;
        }
    }

    static inline uint32_t DecodeCustomAttributeTypeCodedIndexRowIndex(uint32_t codedIndex)
    {
        return codedIndex >> 3;
    }

    static inline uint32_t ConvertMemberForwardedToken2Token(uint32_t memberForwardedToken)
    {
        TableType tableType = memberForwardedToken & 0x1 ? TableType::METHOD : TableType::FIELD;
        uint32_t rowIndex = memberForwardedToken >> 1;
        return EncodeToken(tableType, rowIndex);
    }

    static inline TableType DecodeHasConstantType(uint32_t token)
    {
        switch (token & 0x3)
        {
        case 0:
            return TableType::FIELD;
        case 1:
            return TableType::PARAM;
        case 2:
            return TableType::PROPERTY;
        default:
            IL2CPP_ASSERT(false);
            return (TableType)-1;
            break;
        }
    }

    static inline uint32_t DecodeHashConstantIndex(uint32_t token)
    {
        return token >> 2;
    }

    static inline TableType DecodeHasSemanticsCodedIndexTableType(uint32_t codedIndex)
    {
        switch (codedIndex & 0x1)
        {
        case 0:
            return TableType::EVENT;
        case 1:
            return TableType::PROPERTY;
        }
        return (TableType)-1;
    }

    static inline uint32_t DecodeHasSemanticsCodedIndexRowIndex(uint32_t codedIndex)
    {
        return codedIndex >> 1;
    }

    static inline void DecodeImplementationCodedIndex(uint32_t codedIndex, TableType& tableType, uint32_t& rowIndex)
    {
        rowIndex = codedIndex >> 2;
        switch (codedIndex & 0x3)
        {
        case 0:
            tableType = TableType::FILE;
            break;
        case 1:
            tableType = TableType::ASSEMBLYREF;
            break;
        case 2:
            tableType = TableType::EXPORTEDTYPE;
            break;
        case 3:
        {
            IL2CPP_ASSERT(false);
            tableType = (TableType)-1;
            break;
        }
        default:
            IL2CPP_ASSERT(false);
            break;
        }
    }
};

} // namespace metadata
} // namespace hybridclr
