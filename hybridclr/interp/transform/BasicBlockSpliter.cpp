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

#include "BasicBlockSpliter.h"

#include <climits>

#include "../../metadata/Opcodes.h"
#include "../../metadata/TokenUtil.h"
#include "../../metadata/MetadataIndex.h"
#include "../../metadata/MetadataUtil.h"
#include "../../metadata/MemberResolve.h"
#include "../../utils/ByteOrder.h"
#include "../../utils/ExceptionUtil.h"

using namespace hybridclr::metadata;

namespace hybridclr
{
namespace interp
{

void BasicBlockSpliter::SplitNormal(const byte* ilcodeStart, uint32_t codeSize)
{
    const byte* codeEnd = ilcodeStart + codeSize;
    const byte* ip = ilcodeStart;

    bool prefixPending = false;
    while (ip < codeEnd)
    {
        const uint32_t instructionOffset = (uint32_t)(ip - ilcodeStart);
        if (!prefixPending)
            _instructionStarts[instructionOffset / 8] |= (uint8_t)(1u << (instructionOffset % 8));
        const OpCodeInfo* oc = DecodeOpCodeInfo(ip, codeEnd);
        if (!oc)
            utils::ExceptionUtil::RaiseBadImageFormatException("invalid or truncated IL opcode");
        const uint32_t opCodeSize = GetOpCodeSize(ip, codeEnd, oc);
        if (opCodeSize == 0)
            utils::ExceptionUtil::RaiseBadImageFormatException("truncated IL operand or switch table");
        const byte* nextIp = ip + opCodeSize;
        int32_t nextOffset = (int32_t)(nextIp - ilcodeStart);
        auto branchTarget = [&](int32_t delta) -> uint32_t {
            const int64_t target = (int64_t)nextOffset + delta;
            if (target < 0 || target >= codeSize)
                utils::ExceptionUtil::RaiseBadImageFormatException("IL branch target outside method body");
            return (uint32_t)target;
        };
        switch (oc->id)
        {
        case OpcodeEnum::UNALIGNED_:
        case OpcodeEnum::VOLATILE_:
        case OpcodeEnum::TAIL_:
        case OpcodeEnum::CONSTRAINED_:
        case OpcodeEnum::NO_:
        case OpcodeEnum::READONLY_:
            prefixPending = true;
            break;
        default:
            prefixPending = false;
            break;
        }
        if (nextIp == codeEnd && !prefixPending && oc->flow != FlowType::Branch &&
            oc->flow != FlowType::Return && oc->flow != FlowType::Throw && oc->id != OpcodeEnum::JMP)
            utils::ExceptionUtil::RaiseBadImageFormatException("IL control flow falls past method body");

        switch (oc->inlineType)
        {
        case ArgType::None:
        case ArgType::Data:
        {
            break;
        }
        case ArgType::StaticBranch:
        {
            _splitOffsets.insert(nextOffset);
            break;
        }
        case ArgType::BranchTarget:
        {
            int32_t offset;
            switch (oc->inlineParam)
            {
            case 1:
            {
                offset = utils::ByteOrder::GetI1(ip + 1);
                break;
            }
            case 4:
            {
                offset = utils::ByteOrder::GetI4LittleEndian(ip + 1);
                break;
            }
            default:
            {
                utils::ExceptionUtil::RaiseBadImageFormatException("invalid BranchTarget param");
                offset = -1;
            }
            }
            const uint32_t target = branchTarget(offset);
            // don't split 0 offset br
            if (offset != 0 || (oc->baseOpValue == OpcodeValue::LEAVE || oc->baseOpValue == OpcodeValue::LEAVE_S))
            {
                _splitOffsets.insert(nextOffset);
                _splitOffsets.insert(target);
            }
            break;
        }
        case ArgType::Switch:
        {
            uint32_t caseNum = utils::ByteOrder::GetI4LittleEndian(ip + 1);
            bool splitAny = false;
            for (uint32_t caseIdx = 0; caseIdx < caseNum; caseIdx++)
            {
                int32_t caseOffset = utils::ByteOrder::GetI4LittleEndian(ip + 5 + caseIdx * 4);
                const uint32_t target = branchTarget(caseOffset);
                if (caseOffset != 0)
                {
                    _splitOffsets.insert(target);
                    splitAny = true;
                }
            }
            if (splitAny)
            {
                _splitOffsets.insert(nextOffset);
            }
            break;
        }
        default:
        {
            utils::ExceptionUtil::RaiseBadImageFormatException("unknown inline type");
            nextOffset = -1;
        }
        }
        ip = nextIp;
    }
    if (prefixPending)
        utils::ExceptionUtil::RaiseBadImageFormatException("IL prefix has no following instruction");
}

void BasicBlockSpliter::SplitExceptionHandles(const byte* ilcodeStart, uint32_t codeSize, const std::vector<metadata::ExceptionClause>& exceptionClauses)
{
    auto checkRange = [&](uint32_t start, uint32_t length) {
        if (start >= codeSize || length == 0 || length > codeSize - start)
            utils::ExceptionUtil::RaiseBadImageFormatException("invalid IL exception region range");
        if (!IsInstructionStart(start) || (start + length != codeSize && !IsInstructionStart(start + length)))
            utils::ExceptionUtil::RaiseBadImageFormatException("IL exception region is not on an instruction boundary");
    };
    for (const auto& eh : exceptionClauses)
    {
        checkRange(eh.tryOffset, eh.tryLength);
        checkRange(eh.handlerOffsets, eh.handlerLength);
        if (eh.flags != CorILExceptionClauseType::Exception && eh.flags != CorILExceptionClauseType::Filter &&
            eh.flags != CorILExceptionClauseType::Finally && eh.flags != CorILExceptionClauseType::Fault)
            utils::ExceptionUtil::RaiseBadImageFormatException("invalid IL exception clause kind");
        if (eh.tryOffset < eh.handlerOffsets + eh.handlerLength && eh.handlerOffsets < eh.tryOffset + eh.tryLength)
            utils::ExceptionUtil::RaiseBadImageFormatException("IL exception handler overlaps its protected region");
        _splitOffsets.insert(eh.tryOffset);
        _splitOffsets.insert(eh.tryOffset + eh.tryLength);
        _splitOffsets.insert(eh.handlerOffsets);
        _splitOffsets.insert(eh.handlerOffsets + eh.handlerLength);
        if (eh.flags == CorILExceptionClauseType::Filter)
        {
            const uint32_t filter = eh.classTokenOrFilterOffset;
            if (!IsInstructionStart(filter) || filter < eh.tryOffset + eh.tryLength || filter >= eh.handlerOffsets)
                utils::ExceptionUtil::RaiseBadImageFormatException("invalid IL exception filter range");
            _splitOffsets.insert(filter);
        }
    }
}

void BasicBlockSpliter::SplitBasicBlocks()
{
    const byte* ilcodeStart = _body.ilcodes;
    const uint32_t codeSize = _body.codeSize;
    // Later transform paths use signed 32-bit instruction offsets.
    if (!ilcodeStart || codeSize == 0 || codeSize > INT32_MAX)
        utils::ExceptionUtil::RaiseBadImageFormatException("invalid IL method body size");
    _splitOffsets.clear();
    _instructionStarts.assign(codeSize / 8 + (codeSize % 8 != 0), 0);
    SplitNormal(ilcodeStart, codeSize);
    SplitExceptionHandles(ilcodeStart, codeSize, _body.exceptionClauses);
    _splitOffsets.insert(codeSize); // Layout sentinel; never a legal branch/handler entry.
    for (uint32_t offset : _splitOffsets)
    {
        if (offset != codeSize && !IsInstructionStart(offset))
            utils::ExceptionUtil::RaiseBadImageFormatException("IL branch target is not an instruction boundary");
    }
}
} // namespace interp
} // namespace hybridclr
