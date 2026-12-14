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
#include <cstddef>
#include "../CommonDef.h"
#include "../utils/AtomicUtil.h"
#include "../metadata/MetadataDef.h"
#include "os/Atomic.h"

namespace hybridclr
{
namespace interp
{
enum class PrefixFlags
{
    None = 0,
    Constrained = 0x1,
    No = 0x2,
    ReadOnly = 0x4,
    Tail = 0x8,
    Unaligned = 0x10,
    Volatile = 0x20,
};

enum class LocationDataType : uint8_t
{
    I1,
    U1,
    I2,
    U2,
    U8,
    S_N,
};

enum class ArgOrLocOrFieldReduceType : uint8_t
{
    I1,
    U1,
    I2,
    U2,
    I4,
    I8,
    R4,
    R8,
    Ref,
    S,
    StructContainsRef,
};

#if HYBRIDCLR_ARCH_64
#define NATIVE_INT_ARG_OR_LOC_OR_FIELD_REDUCE_TYPE ArgOrLocOrFieldReduceType::I8
#define ARCH_ARGUMENT(x32, x64) x64
#else
#define NATIVE_INT_ARG_OR_LOC_OR_FIELD_REDUCE_TYPE ArgOrLocOrFieldReduceType::I4
#define ARCH_ARGUMENT(x32, x64) x32
#endif

enum class EvalStackReduceDataType : uint8_t
{
    I4,
    I8,
    R4,
    R8,
    RefOrPtr,
    Other,
};

#if HYBRIDCLR_ARCH_64
#define NATIVE_INT_OP opI8
constexpr EvalStackReduceDataType NATIVE_INT_REDUCE_TYPE = EvalStackReduceDataType::I8;
#else
#define NATIVE_INT_OP opI4
constexpr EvalStackReduceDataType NATIVE_INT_REDUCE_TYPE = EvalStackReduceDataType::I4;
#endif

union StackObject
{
    uint64_t __u64;
    void* ptr; // can't adjust position. will raise native_invoke init args bugs.
    bool b;
    int8_t i8;
    uint8_t u8;
    int16_t i16;
    uint16_t u16;
    int32_t i32;
    uint32_t u32;
    int64_t i64;
    uint64_t u64;
    float f4;
    double f8;
    Il2CppObject* obj;
    Il2CppString* str;
    Il2CppObject** ptrObj;
};

static_assert(sizeof(StackObject) == 8, "require 8 bytes");

struct ArgOrLocOrFieldDescInfo
{
    ArgOrLocOrFieldReduceType type;
    int32_t byteSize;
};

enum class ExceptionFlowType
{
    Exception,
    Catch,
    Leave,
    Filter,
    Unwind,
};

struct InterpMethodInfo;

struct ExceptionFlowInfo
{
    ExceptionFlowType exFlowType;
    int32_t throwOffset;
    Il2CppException* ex;
    uint32_t nextExClauseIndex;
    int32_t leaveTarget;
    uint32_t handlerIndex;
};

using InstructionWord = uint32_t;
constexpr size_t kInstructionGranularity = sizeof(uint32_t);
// Standard instructions store the opcode in a uint16_t before any operands.
IL2CPP_FORCE_INLINE uint16_t ReadInstructionOpcode(const InstructionWord* ip)
{
    return static_cast<uint16_t>(utils::AtomicUtil::LoadRelaxed(reinterpret_cast<const int16_t*>(ip)));
}

// Localloc lives in a separate bump arena (not the eval object stack).
// Mark is captured lazily on first AllocLoc in the frame, then restored on leave.
struct LocallocFrameMark
{
    void* chunk; // LocallocChunk*
    size_t usedInChunk;
};

// Rare per-frame state (exception flow + localloc). nullptr on InterpFrame means none.
struct InterpFrameExtra
{
    ExceptionFlowInfo* exFlowBase;
    int32_t exFlowCount;
    int32_t exFlowCapaticy;
    uint8_t locallocSaved;
    LocallocFrameMark oldLocallocMark;
};

struct InterpMethodInfo;

struct InterpFrame
{
    const MethodInfo* method;
    // Body captured at Enter. LOAD_PREV_FRAME / EH must use this, not method->interpData (may Replace).
    const InterpMethodInfo* imi;
    StackObject* stackBasePtr;
    int32_t oldStackTop;
    void* ret;
    InstructionWord* ip;
    InterpFrameExtra* extra;

    ExceptionFlowInfo* GetCurExFlow() const
    {
        const InterpFrameExtra* e = extra;
        return e && e->exFlowCount > 0 ? e->exFlowBase + e->exFlowCount - 1 : nullptr;
    }

    ExceptionFlowInfo* GetPrevExFlow() const
    {
        const InterpFrameExtra* e = extra;
        return e && e->exFlowCount > 1 ? e->exFlowBase + e->exFlowCount - 2 : nullptr;
    }
};

struct InterpExceptionClause
{
    metadata::CorILExceptionClauseType flags;
    int32_t tryBeginOffset;
    int32_t tryEndOffset;
    int32_t handlerBeginOffset;
    int32_t handlerEndOffset;
    int32_t filterBeginOffset;
    Il2CppClass* exKlass;
};

struct MethodArgDesc
{
    bool passbyValWhenInvoke;
    LocationDataType type;
    uint16_t stackObjectSize;
};

// The compiled method and its payloads share a single process-lifetime allocation.
struct alignas(4) InterpMethodInfo
{
    bool initLocals;
    uint8_t argCount;
    uint16_t retStackObjectSize;
    uint16_t resolveCount;
    uint16_t exClauseCount;
    uint16_t argStackObjectSize;
    uint16_t maxStackSize;
    uint16_t evalStackBaseOffset;
    uint32_t codeLength;
    // Byte offsets from this header. Zero denotes an absent section.
    uint32_t argsOffset;
    uint32_t resolveOffset;
    uint32_t ownedOffset;
    uint32_t exClausesOffset;
#if HYBRIDCLR_INTERNAL_PROFILER
    uint32_t slabBytes;
#endif

    IL2CPP_FORCE_INLINE static constexpr size_t HeaderByteSize()
    {
        return sizeof(InterpMethodInfo);
    }

    IL2CPP_FORCE_INLINE static size_t Align4(size_t v)
    {
        return (v + 3u) & ~size_t(3);
    }

    IL2CPP_FORCE_INLINE static size_t AlignUp(size_t v, size_t a)
    {
        return (v + a - 1) & ~(a - 1);
    }

    // M1 section layout after header. Offsets 0 mean absent.
    struct SectionLayout
    {
        size_t codesOff;
        size_t argsOff;
        size_t resolveOff;
        size_t ownedOff;
        size_t exOff;
        size_t totalBytes;
    };

    IL2CPP_FORCE_INLINE static SectionLayout ComputeSectionLayout(size_t headerSize, size_t codeBytes, size_t argCount, size_t resolveCount, size_t ownedBytes,
                                                                  size_t exClauseCount)
    {
        SectionLayout L = {};
        size_t cursor = headerSize;
        cursor = Align4(cursor);
        L.codesOff = codeBytes ? cursor : 0;
        if (codeBytes)
            cursor += codeBytes;

        cursor = AlignUp(cursor, alignof(MethodArgDesc));
        const size_t argsBytes = argCount * sizeof(MethodArgDesc);
        L.argsOff = argsBytes ? cursor : 0;
        if (argsBytes)
            cursor += argsBytes;

        cursor = AlignUp(cursor, alignof(void*));
        const size_t resolveBytes = resolveCount * sizeof(void*);
        L.resolveOff = resolveBytes ? cursor : 0;
        if (resolveBytes)
            cursor += resolveBytes;

        cursor = Align4(cursor);
        L.ownedOff = ownedBytes ? cursor : 0;
        if (ownedBytes)
            cursor += ownedBytes;

        cursor = AlignUp(cursor, alignof(InterpExceptionClause));
        const size_t exBytes = exClauseCount * sizeof(InterpExceptionClause);
        L.exOff = exBytes ? cursor : 0;
        if (exBytes)
            cursor += exBytes;

        L.totalBytes = cursor;
        return L;
    }

    IL2CPP_FORCE_INLINE uint32_t GetCodeLength() const { return codeLength; }
    IL2CPP_FORCE_INLINE uint32_t GetArgCount() const { return argCount; }
    IL2CPP_FORCE_INLINE uint32_t GetArgStackObjectSize() const { return argStackObjectSize; }
    IL2CPP_FORCE_INLINE uint32_t GetMaxStackSize() const { return maxStackSize; }
    IL2CPP_FORCE_INLINE uint32_t GetLocalStackObjectSize() const { return maxStackSize - argStackObjectSize; }
    IL2CPP_FORCE_INLINE uint32_t GetEvalStackBaseOffset() const { return evalStackBaseOffset; }
    IL2CPP_FORCE_INLINE uint32_t GetRetStackObjectSize() const { return retStackObjectSize; }
    IL2CPP_FORCE_INLINE uint32_t GetExClauseCount() const { return exClauseCount; }
    IL2CPP_FORCE_INLINE uint32_t GetResolveCount() const { return resolveCount; }
    IL2CPP_FORCE_INLINE bool GetInitLocals() const { return initLocals; }

    IL2CPP_FORCE_INLINE InstructionWord* GetCodeStart() const
    {
        // Executable code starts immediately after the aligned header.
        return reinterpret_cast<InstructionWord*>(reinterpret_cast<uint8_t*>(const_cast<InterpMethodInfo*>(this)) + Align4(HeaderByteSize()));
    }

    IL2CPP_FORCE_INLINE InstructionWord* GetCodes() const
    {
        return GetCodeLength() != 0 ? GetCodeStart() : nullptr;
    }

    IL2CPP_FORCE_INLINE MethodArgDesc* GetArgs() const
    {
        return argsOffset ? reinterpret_cast<MethodArgDesc*>(reinterpret_cast<uint8_t*>(const_cast<InterpMethodInfo*>(this)) + argsOffset) : nullptr;
    }

    IL2CPP_FORCE_INLINE void** GetResolveDatas() const
    {
        const auto* base = reinterpret_cast<const uint8_t*>(this);
        const uint32_t offset = resolveOffset;
        return offset ? reinterpret_cast<void**>(const_cast<uint8_t*>(base) + offset) : nullptr;
    }

    IL2CPP_FORCE_INLINE void* GetResolvedDataAt(uint16_t index) const
    {
        const auto* base = reinterpret_cast<const uint8_t*>(this);
        const uint32_t offset = resolveOffset;
        IL2CPP_ASSERT(offset && index < GetResolveCount());
        return reinterpret_cast<void* const*>(base + offset)[index];
    }

    IL2CPP_FORCE_INLINE uint8_t* GetOwnedDatas() const
    {
        const uint32_t off = ownedOffset;
        return off ? reinterpret_cast<uint8_t*>(const_cast<InterpMethodInfo*>(this)) + off : nullptr;
    }

    IL2CPP_FORCE_INLINE const InterpExceptionClause* GetExClauses() const
    {
        if (exClauseCount == 0)
            return nullptr;
        const uint32_t off = exClausesOffset;
        return off ? reinterpret_cast<const InterpExceptionClause*>(reinterpret_cast<const uint8_t*>(this) + off) : nullptr;
    }

    IL2CPP_FORCE_INLINE void SetSlabBytes(uint32_t n)
    {
#if HYBRIDCLR_INTERNAL_PROFILER
        slabBytes = n;
#else
        (void)n;
#endif
    }

    IL2CPP_FORCE_INLINE uint32_t GetSlabBytes() const
    {
#if HYBRIDCLR_INTERNAL_PROFILER
        return slabBytes;
#else
        return 0;
#endif
    }

    // Slab section sizes for profiler gauges (computed from layout — no extra header fields).
    IL2CPP_FORCE_INLINE uint32_t GetHeaderBytes() const
    {
        return (uint32_t)HeaderByteSize();
    }

    IL2CPP_FORCE_INLINE uint32_t GetArgsBytes() const
    {
        return (uint32_t)(GetArgCount() * sizeof(MethodArgDesc));
    }

    IL2CPP_FORCE_INLINE uint32_t GetResolveBytes() const
    {
        return (uint32_t)(GetResolveCount() * sizeof(void*));
    }

    IL2CPP_FORCE_INLINE uint32_t GetExBytes() const
    {
        return (uint32_t)(GetExClauseCount() * sizeof(InterpExceptionClause));
    }

    // Owned payload span in the slab (may include align pad before exClauses).
    IL2CPP_FORCE_INLINE uint32_t GetOwnedBytes() const
    {
        const uint32_t off = ownedOffset;
        if (off == 0)
            return 0;
        return exClausesOffset - off;
    }
};

enum class ParamCppType : uint8_t
{
    Int8,
    UInt8,
    Int16,
    UInt16,
    Int32,
    UInt32,
};

enum class ParamKind : uint8_t
{
    Size,
    ShortSize,
    Stack,
    Const,
    ResolvedData,
    AotInvokerIdx, // MethodBridge managed2Native bridge id (raw u32, not resolveDatas)
    FieldOffset,
    Target,
    Targets,
};

struct ParamMetaInfo
{
    ParamCppType cppType;
    ParamKind kind;
    uint8_t offset;   // byte offset (standard) or bit offset (compact)
    uint8_t bits;     // field width in bits (compact bitfields / standard type width)
    uint8_t argIndex; // InstructionData::_args index
};

enum class InstructionFlags : uint8_t
{
    None = 0x0,
    CompactLayout = 0x1,
    ContainsTarget = 0x2,
    NoFallthrough = 0x4, // The next instruction is unreachable by sequential execution.
    NoFrameWrite = 0x8,
    WritesFrameArg1 = 0x10,
    WritesFrameArg2 = 0x20,
    WritesFrameArg3 = 0x40,
};

enum class InstructionKind : uint8_t
{
    Other,
    StackCopy,
    LoadConstantBits,
    ReturnValue,
    ReturnVoid,
    TestBranchI4,
    TestBranchI8,
    IntegerBinary,
    IntegerCompare,
    IntegerCompareBranch,
    ChecksFieldReceiver,    // The handler null-checks its receiver in argument 0 first.
    ChecksStaticFieldClass, // The handler initializes the class in argument 0 first.
    Count,
};

struct InstructionMetaInfo
{
    uint16_t paramIndexStart;
    uint8_t paramCount;
    uint8_t instructionSize;
    uint16_t opcode;
    InstructionFlags flags;
    InstructionKind kind;

    bool HasFlag(InstructionFlags flag) const
    {
        return (static_cast<uint8_t>(flags) & static_cast<uint8_t>(flag)) != 0;
    }
};

static_assert(sizeof(InstructionMetaInfo) == 8, "Instruction metadata must occupy eight bytes");

// Address-mode family for shrink/expand. 0xFFFF = absent.
// Indexed by OpcodeEnum; all members of a family share the same triple.
struct OpcodeVariantInfo
{
    uint16_t shortOpcode;
    uint16_t standardOpcode;
    uint16_t longOpcode;
};

constexpr uint16_t kInvalidOpcodeValue = 0xFFFFu;

inline bool IsValidOpcodeValue(uint16_t value)
{
    return value != kInvalidOpcodeValue;
}

} // namespace interp
} // namespace hybridclr
