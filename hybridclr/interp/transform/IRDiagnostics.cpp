#include "IRDiagnostics.h"
#include "MethodIR.h"
#include "../../metadata/MetadataUtil.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <new>
#include <string>

#include "vm/Method.h"

namespace hybridclr
{
namespace interp
{

namespace
{

uint8_t OperandBits(const ParamMetaInfo& param)
{
    switch (param.cppType)
    {
    case ParamCppType::Int8:
    case ParamCppType::UInt8:
        return 8;
    case ParamCppType::Int16:
    case ParamCppType::UInt16:
        return 16;
    default:
        return 32;
    }
}

uint32_t ReadOperand(const InstructionWord* code, const ParamMetaInfo& param, uint8_t bits)
{

    const auto* field = reinterpret_cast<const uint8_t*>(code) + param.offset;
    if (bits == 8)
    {
        return *field;
    }
    if (bits == 16)
    {
        uint16_t value;
        std::memcpy(&value, field, sizeof(value));
        return value;
    }
    uint32_t value;
    std::memcpy(&value, field, sizeof(value));
    return value;
}

int64_t SignedOperand(uint32_t value, uint8_t bits)
{
    const int64_t sign = int64_t{1} << (bits - 1);
    return (value & sign) ? static_cast<int64_t>(value) - (sign << 1) : value;
}

void WriteTarget(FILE* file, uint32_t offset, int64_t displacement)
{
    const int64_t target = offset + displacement * static_cast<int64_t>(kInstructionGranularity);
    std::fprintf(file, "\tbranch=%lld", static_cast<long long>(target));
}

void WriteSwitchTargets(FILE* file, const InterpMethodInfo& imi, uint32_t offset, uint32_t tableOffset)
{
    const uint32_t ownedBytes = imi.GetOwnedBytes();
    if (tableOffset > ownedBytes || ownedBytes - tableOffset < sizeof(uint32_t))
    {
        std::fputs("\tinvalid=switch-table", file);
        return;
    }
    const auto* table = imi.GetOwnedDatas() + tableOffset;
    uint32_t count;
    std::memcpy(&count, table, sizeof(count));
    if (count > (ownedBytes - tableOffset) / sizeof(uint32_t) - 1)
    {
        std::fputs("\tinvalid=switch-count", file);
        return;
    }
    for (uint32_t i = 0; i < count; ++i)
    {
        int32_t displacement;
        std::memcpy(&displacement, table + (i + 1) * sizeof(displacement), sizeof(displacement));
        WriteTarget(file, offset, displacement);
    }
}

void WriteInstruction(FILE* file, const InterpMethodInfo& imi, const InstructionWord* code, const InstructionData& inst)
{
    const uint32_t offset = inst.GetIrOffset();
    const uint32_t opcode = ReadInstructionOpcode(code);
    // Only index generated metadata once we have verified the opcode from the encoded word.
    if (opcode != static_cast<uint32_t>(inst.GetOpcode()))
    {
        std::fprintf(file, "invalid\t%u\topcode-mismatch\n", offset);
        return;
    }
    const auto& meta = ir::g_instructionMetaInfos[opcode];
    if (meta.instructionSize > imi.GetCodeLength() - offset)
    {
        std::fprintf(file, "invalid\t%u\tinstruction-size\n", offset);
        return;
    }
    std::fprintf(file, "ins\t%u\t%u\t%u\t%u", offset, inst.GetIlOffset(), opcode, static_cast<unsigned>(meta.instructionSize));
    static const bool dumpCallArgs = std::getenv("HYBRIDCLR_IR_DUMP_CALL_ARGS") != nullptr;
    using Op = ir::OpcodeEnum;
    const auto op = inst.GetOpcode();
    const bool indexed = dumpCallArgs && (op == Op::CallNativeStatic_void || op == Op::CallNativeStatic_ret ||
                                         op == Op::CallNativeStatic_ret_expand ||
                                         op == Op::CallNativeInstance_void || op == Op::CallNativeInstance_ret ||
                                         op == Op::CallNativeInstance_ret_expand);
    uint32_t methodIndex = UINT32_MAX, tableIndex = UINT32_MAX;
    for (uint8_t i = 0; i < meta.paramCount; ++i)
    {
        const auto& param = ir::g_paramMetaInfos[meta.paramIndexStart + i];
        const uint8_t bits = OperandBits(param);
        const uint32_t value = ReadOperand(code, param, bits);
        if (indexed && param.kind == ParamKind::ResolvedData)
        {
            if (param.argIndex == 1) { methodIndex = value; }
            if (param.argIndex == 2) { tableIndex = value; }
        }
        const bool isSigned = param.kind == ParamKind::Target || param.cppType == ParamCppType::Int8 ||
                              param.cppType == ParamCppType::Int16 || param.cppType == ParamCppType::Int32;
        const int64_t operand = isSigned ? SignedOperand(value, bits) : value;
        std::fprintf(file, "\t%u=%lld", static_cast<unsigned>(param.kind), static_cast<long long>(operand));
        if (param.kind == ParamKind::Target)
        {
            WriteTarget(file, offset, operand);
        }
        else if (param.kind == ParamKind::Targets)
        {
            WriteSwitchTargets(file, imi, offset, value);
        }
    }
    if (indexed && methodIndex < imi.GetResolveCount() && tableIndex < imi.GetResolveCount())
    {
        const auto* target = static_cast<const MethodInfo*>(imi.GetResolvedDataAt(static_cast<uint16_t>(methodIndex)));
        const auto* slots = static_cast<const uint16_t*>(imi.GetResolvedDataAt(static_cast<uint16_t>(tableIndex)));
        const size_t count = metadata::MetadataUtil::GetActualArgumentNum(target);
        for (size_t i = 0; i < count; ++i)
        {
            std::fprintf(file, "\tcallarg=%u", static_cast<unsigned>(slots[i]));
        }
    }
    std::fputc('\n', file);
}

std::string ReadEnvironment(const char* key)
{
    const char* value = std::getenv(key);
    return value ? value : "";
}

} // namespace

void IRDiagnostics::Dump(const MethodInfo* method, const InterpMethodInfo& imi,
                         const BasicBlock* entry)
{
    try
    {
        // Cache the startup configuration and keep it independent of environment storage.
        static const std::string filter = ReadEnvironment("HYBRIDCLR_IR_DUMP_FILTER");
        static const std::string path = ReadEnvironment("HYBRIDCLR_IR_DUMP_PATH");
        if (filter.empty() || path.empty())
        {
            return;
        }

        const std::string name = il2cpp::vm::Method::GetFullName(method);
        if (name.find(filter) == std::string::npos)
        {
            return;
        }

        static std::mutex dumpMutex;
        const std::lock_guard<std::mutex> lock(dumpMutex);
        std::unique_ptr<FILE, decltype(&std::fclose)> file(std::fopen(path.c_str(), "a"), &std::fclose);
        if (!file)
        {
            std::fprintf(stderr, "HybridCLR: cannot open IR dump %s\n", path.c_str());
            return;
        }
        std::fprintf(file.get(), "method\t2\t%s\t%08x\t%s\t%u\t%u\t%u\n",
            method->klass->image->name, method->token, name.c_str(),
            imi.GetCodeLength(), imi.GetMaxStackSize(), imi.GetResolveCount());

        const InstructionWord* code = imi.GetCodes();
        for (const BasicBlock* block = entry; block; block = block->nextBlock)
        {
            for (const InstructionData* inst : block->insts)
            {
                const uint32_t offset = inst->GetIrOffset();
                if (code && offset < imi.GetCodeLength())
                {
                    WriteInstruction(file.get(), imi, code + offset / kInstructionGranularity, *inst);
                }
                else
                {
                    std::fprintf(file.get(), "invalid\t%u\tcode-offset\n", offset);
                }
            }
        }
        std::fputs("end\n", file.get());
    }
    catch (const std::bad_alloc&)
    {
        // An unavailable dump must not change method execution.
    }
}

} // namespace interp
} // namespace hybridclr
