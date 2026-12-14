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

#include <unordered_map>
#include <cstring>
#include <cstdint>

#include "utils/dynamic_array.h"
#include "utils/HashUtils.h"
#include "vm/GlobalMetadataFileInternals.h"

#include "../InterpreterDefs.h"
#include "../TemporaryMemoryArena.h"
#include "../IROpcodeDefs.h"

#include "../../metadata/TokenUtil.h"
#include "../../metadata/MetadataIndex.h"
#include "../../metadata/MetadataUtil.h"
#include "../../metadata/MemberResolve.h"
#include "../../metadata/Image.h"
#include "../../utils/Span.h"
#include "../../RuntimeConfig.h"

namespace hybridclr
{
namespace interp
{

enum class CondBranchKind : uint8_t
{
    Beq,
    Bge,
    Bgt,
    Ble,
    Blt,
    BneUn,
    BgeUn,
    BgtUn,
    BleUn,
    BltUn,
};

enum class BinArithOpKind : uint8_t
{
    Add,
    Sub,
    Mul,
    Div,
    DivUn,
    Rem,
    RemUn,
    AddOvf,
    AddOvfUn,
    SubOvf,
    SubOvfUn,
    MulOvf,
    MulOvfUn,
};

enum class BinBitOpKind : uint8_t
{
    And,
    Or,
    Xor,
};

enum class BitShiftOpKind : uint8_t
{
    Shl,
    Shr,
    ShrUn,
};

enum class BinCompareOpKind : uint8_t
{
    Ceq,
    Cgt,
    CgtUn,
    Clt,
    CltUn,
};

enum class ConvOpKind : uint8_t
{
    ConvI1,
    ConvU1,
    ConvI2,
    ConvU2,
    ConvI4,
    ConvU4,
    ConvI8,
    ConvU8,
    ConvR4,
    ConvR8,
    ConvI,
    ConvU,
    ConvOvfI1,
    ConvOvfU1,
    ConvOvfI2,
    ConvOvfU2,
    ConvOvfI4,
    ConvOvfU4,
    ConvOvfI8,
    ConvOvfU8,
    ConvOvfI,
    ConvOvfU,
    ConvOvfI1Un,
    ConvOvfU1Un,
    ConvOvfI2Un,
    ConvOvfU2Un,
    ConvOvfI4Un,
    ConvOvfU4Un,
    ConvOvfI8Un,
    ConvOvfU8Un,
    ConvOvfIUn,
    ConvOvfUUn,
};

enum class LdIndKind : uint8_t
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
};

enum class StIndKind : uint8_t
{
    I1,
    I2,
    I4,
    I8,
    I,
    R4,
    R8,
    Ref,
};

enum class LdElemKind : uint8_t
{
    I1,
    U1,
    I2,
    U2,
    I4,
    I8,
    I,
    R4,
    R8,
    Ref,
};

enum class StElemKind : uint8_t
{
    I1,
    I2,
    I4,
    I8,
    I,
    R4,
    R8,
    Ref,
};

struct BasicBlock;
struct EvalStackVariable;

struct TargetsInfo
{
    BasicBlock** targets;
    size_t count;
};

struct ArgIdxsInfo
{
    EvalStackVariable** vars;
    uint32_t count;
    bool forceAtLeastOneSlot;
};

union InstArgData
{
  private:
    uint64_t dummy;
    int32_t i32;
    uint32_t u32;
    int64_t i64;
    uint64_t u64;
    size_t size;
    float f32;
    double f64;
    void* ptr;
    Il2CppObject* obj;
    Il2CppString* str;
    Il2CppClass* klass;
    MethodInfo* methodInfo;
    Il2CppMethodPointer methodPointer;
    BasicBlock* target;
    TargetsInfo* targets;
    const EvalStackVariable* variable;
    ArgIdxsInfo* argIdxs;

  public:
    void SetI32(int32_t value)
    {
        i32 = value;
    }

    int32_t GetI32() const
    {
        return i32;
    }

    void SetU32(uint32_t value)
    {
        u32 = value;
    }

    uint32_t GetU32() const
    {
        return u32;
    }

    void SetI64(int64_t value)
    {
        i64 = value;
    }

    int64_t GetI64() const
    {
        return i64;
    }

    void SetU64(uint64_t value)
    {
        u64 = value;
    }

    uint64_t GetU64() const
    {
        return u64;
    }

    void SetSize(size_t value)
    {
        size = value;
    }

    size_t GetSize() const
    {
        return size;
    }

    void SetF32(float value)
    {
        f32 = value;
    }

    float GetF32() const
    {
        return f32;
    }

    void SetF64(double value)
    {
        f64 = value;
    }

    double GetF64() const
    {
        return f64;
    }

    void SetPtr(void* value)
    {
        ptr = value;
    }

    void* GetPtr() const
    {
        return ptr;
    }

    void SetObj(Il2CppObject* value)
    {
        obj = value;
    }

    Il2CppObject* GetObj() const
    {
        return obj;
    }

    void SetStr(Il2CppString* value)
    {
        str = value;
    }

    Il2CppString* GetStr() const
    {
        return str;
    }

    void SetKlass(Il2CppClass* value)
    {
        klass = value;
    }

    Il2CppClass* GetKlass() const
    {
        return klass;
    }

    void SetMethodInfo(MethodInfo* value)
    {
        methodInfo = value;
    }

    MethodInfo* GetMethodInfo() const
    {
        return methodInfo;
    }

    void SetMethodPointer(Il2CppMethodPointer value)
    {
        methodPointer = value;
    }

    Il2CppMethodPointer GetMethodPointer() const
    {
        return methodPointer;
    }

    void SetVariable(const EvalStackVariable* value)
    {
        variable = value;
    }

    const EvalStackVariable* GetVariable() const
    {
        return variable;
    }

    void SetArgIdxs(ArgIdxsInfo* value)
    {
        argIdxs = value;
    }

    ArgIdxsInfo* GetArgIdxs() const
    {
        return argIdxs;
    }

    void SetTarget(BasicBlock* value)
    {
        target = value;
    }

    BasicBlock* GetTarget() const
    {
        return target;
    }

    void SetTargets(TargetsInfo* value)
    {
        targets = value;
    }

    TargetsInfo* GetTargets() const
    {
        return targets;
    }
};

class InstructionData
{
  private:
    ir::OpcodeEnum _opcode;
    uint16_t _args_count;
    uint32_t _ilOffset;
    uint32_t _irOffset;
    InstArgData _args[1];

  public:
    InstructionData(ir::OpcodeEnum opcode, uint16_t args_count, uint32_t ilOffset) : _opcode(opcode), _args_count(args_count), _ilOffset(ilOffset), _irOffset(0)
    {
        std::memset(_args, 0, sizeof(InstArgData) * (args_count > 0 ? args_count : 1));
    }

    ir::OpcodeEnum GetOpcode() const
    {
        return _opcode;
    }

    void SetOpcode(ir::OpcodeEnum opcode)
    {
        _opcode = opcode;
    }

    uint32_t GetIlOffset() const
    {
        return _ilOffset;
    }

    uint32_t GetIrOffset() const
    {
        return _irOffset;
    }

    void SetIrOffset(uint32_t value)
    {
        _irOffset = value;
    }

    uint16_t GetArgsCount() const
    {
        return _args_count;
    }

    InstArgData& GetArg(size_t index)
    {
        IL2CPP_ASSERT(index < (size_t)_args_count);
        return _args[index];
    }

    const InstArgData& GetArg(size_t index) const
    {
        IL2CPP_ASSERT(index < (size_t)_args_count);
        return _args[index];
    }

    // Unary / const-load: arg0=src (stack input or immediate/index), arg1=dst (stack output).
    InstArgData& GetSrc()
    {
        return GetArg(0);
    }

    InstArgData& GetDst()
    {
        return GetArg(1);
    }

    // Binary ops: arg0=left, arg1=right, arg2=result.
    InstArgData& GetBinOpArgLeft()
    {
        return GetArg(0);
    }

    InstArgData& GetBinOpArgRight()
    {
        return GetArg(1);
    }

    InstArgData& GetBinOpResult()
    {
        return GetArg(2);
    }
};

constexpr uint32_t kEvalStackVariableInvalidOffset = 0xFFFFFFFFu;

struct EvalStackVariable
{
    ArgOrLocOrFieldReduceType originalReduceType;
    EvalStackReduceDataType reduceType;
    uint32_t byteSize;
    uint32_t evalStackOffset; // set by EvalStack::Push (or CreateArgVariable / CreateVariableAtOffset for fixed slots)
    uint32_t evalStackObjectSize;
    const Il2CppType* type;

    bool IsFullyDefinedBy(size_t bytes) const
    {
        return byteSize != 0 && bytes >= byteSize;
    }

    bool IsI32OrNativeInt() const
    {
        return reduceType == EvalStackReduceDataType::I4 || reduceType == EvalStackReduceDataType::RefOrPtr;
    }

    bool IsI32OrI64OrNativeInt() const
    {
        return reduceType == EvalStackReduceDataType::I4 || reduceType == EvalStackReduceDataType::I8 || reduceType == EvalStackReduceDataType::RefOrPtr;
    }

    bool IsNotI32AndNativeInt() const
    {
        return reduceType != EvalStackReduceDataType::I4 && reduceType != EvalStackReduceDataType::RefOrPtr;
    }

    bool IsNotI32AndI64AndNativeInt() const
    {
        return reduceType != EvalStackReduceDataType::I4 && reduceType != EvalStackReduceDataType::I8 && reduceType != EvalStackReduceDataType::RefOrPtr;
    }

    bool IsF32OrF64() const
    {
        return reduceType == EvalStackReduceDataType::R4 || reduceType == EvalStackReduceDataType::R8;
    }

    bool IsPrimitive() const
    {
        return reduceType == EvalStackReduceDataType::I4 || reduceType == EvalStackReduceDataType::I8 || reduceType == EvalStackReduceDataType::R4 ||
               reduceType == EvalStackReduceDataType::R8 || reduceType == EvalStackReduceDataType::RefOrPtr;
    }

    bool IsReference() const
    {
        return reduceType == EvalStackReduceDataType::RefOrPtr;
    }

    bool IsNotReference() const
    {
        return reduceType != EvalStackReduceDataType::RefOrPtr;
    }

    bool IsTypedByRef() const
    {
        return reduceType == EvalStackReduceDataType::Other && type && type->type == IL2CPP_TYPE_TYPEDBYREF;
    }
};

class EvalStack
{
  private:
    il2cpp::utils::dynamic_array<EvalStackVariable*> _vars;
    uint32_t _evalStackObjectInitialOffset;
    uint32_t _totalEvalStackObjectSize;

  public:
    EvalStack() : _evalStackObjectInitialOffset(0), _totalEvalStackObjectSize(0)
    {
    }

    void Reset(uint32_t evalStackObjectInitialOffset)
    {
        _vars.clear();
        _evalStackObjectInitialOffset = evalStackObjectInitialOffset;
        _totalEvalStackObjectSize = evalStackObjectInitialOffset;
    }

    void Clear()
    {
        _vars.clear();
        _totalEvalStackObjectSize = _evalStackObjectInitialOffset;
    }

    // Assigns evalStackOffset from the current stack top. New vars must not have a preset offset.
    void Push(EvalStackVariable* var)
    {
        IL2CPP_ASSERT(var->evalStackOffset == kEvalStackVariableInvalidOffset);
        var->evalStackOffset = _totalEvalStackObjectSize;
        _totalEvalStackObjectSize += var->evalStackObjectSize;
        _vars.push_back(var);
    }

    // For vars that already have a correct evalStackOffset (e.g. shared across BB in-stacks).
    void PushExisting(EvalStackVariable* var)
    {
        IL2CPP_ASSERT(var->evalStackOffset == _totalEvalStackObjectSize);
        _totalEvalStackObjectSize += var->evalStackObjectSize;
        _vars.push_back(var);
    }

    void PushAll(const EvalStack& other)
    {
        for (size_t i = 0, n = other.GetVarCount(); i < n; i++)
        {
            PushExisting(other.GetVar(i));
        }
    }

    EvalStackVariable* Pop()
    {
        IL2CPP_ASSERT(_vars.size() > 0);
        EvalStackVariable* var = _vars.back();
        _vars.pop_back();
        _totalEvalStackObjectSize = var->evalStackOffset;
        return var;
    }

    uint32_t GetTotalEvalStackObjectSize() const
    {
        return _totalEvalStackObjectSize;
    }

    size_t GetVarCount() const
    {
        return _vars.size();
    }

    bool IsEmpty() const
    {
        return _vars.empty();
    }

    EvalStackVariable* GetVar(size_t index) const
    {
        IL2CPP_ASSERT(index < _vars.size());
        return _vars[index];
    }

    EvalStackVariable*& GetVarRef(size_t index)
    {
        IL2CPP_ASSERT(index < _vars.size());
        return _vars[index];
    }

    const il2cpp::utils::dynamic_array<EvalStackVariable*>& GetVars() const
    {
        return _vars;
    }

    uint32_t GetEvalStackOffset(size_t index) const
    {
        if (index < _vars.size())
            return _vars[index]->evalStackOffset;
        IL2CPP_ASSERT(index == _vars.size());
        return _totalEvalStackObjectSize;
    }
};

// Durable CFG node. Pass-local analysis must not add fields here; use side tables keyed by `index`.
struct BasicBlock
{
    uint32_t index; // dense index into MethodIR::_basicBlocks / emit-state arrays
    // Synthetic entry block for InitLocals. Not in _ilOffset2BasicBlock;
    // IL branches to offset 0 hit the real IL0 block (nextBlock), so prolog runs once.
    bool isProlog;
    bool isExceptionBoundary; // Try/handler endpoints or a filter entry.
    uint32_t irOffset; // layout result (filled by BuildInstructionIROffsets)
    il2cpp::utils::dynamic_array<InstructionData*> insts;
    BasicBlock* nextBlock;

    int32_t GetRelativeInstructionOffset(uint32_t sourceOffset) const
    {
        // Widen before subtracting and keep the division signed on every target.
        constexpr int64_t granularity = kInstructionGranularity;
        static_assert(UINT32_MAX / granularity <= INT32_MAX, "IR word displacement must fit in int32_t");
        const int64_t byteOffset = static_cast<int64_t>(irOffset) - sourceOffset;
        IL2CPP_ASSERT(byteOffset % granularity == 0);
        return static_cast<int32_t>(byteOffset / granularity);
    }
};

// IL->IR state indexed by BasicBlock::index. The exit stack top is retained for
// passes that preserve the original block exits. The other fields are emit scratch.
// ilOffsetBegin/End describe the caller IL span, or an empty span for synthetic blocks.
struct BasicBlockEmitState
{
    bool visited;
    bool initedEvalStack;
    uint32_t ilOffsetBegin;
    uint32_t ilOffsetEnd;
    uint32_t outEvalStackTop; // Exclusive StackObject offset at block exit.
    EvalStack inEvalStack;
    EvalStack curEvalStack;
};

// Process-wide hash-cons of arg index sequences (uint16 offsets).
class ArgIdxsPool
{
  public:
    struct Key
    {
        const uint16_t* data;
        uint32_t count;

        bool operator==(const Key& other) const
        {
            return count == other.count && (count == 0 || std::memcmp(data, other.data, count * sizeof(uint16_t)) == 0);
        }
    };

    struct KeyHash
    {
        size_t operator()(const Key& key) const
        {
            size_t h = key.count;
            for (uint32_t i = 0; i < key.count; ++i)
                h = il2cpp::utils::HashUtils::Combine(h, key.data[i]);
            return h;
        }
    };

    // Interns `count` uint16 values (zero-padded to at least sizeof(void*) when forceAtLeastOneSlot).
    static uint16_t* Intern(const uint16_t* offsets, uint32_t count, bool forceAtLeastOneSlot);

  private:
    static std::unordered_map<Key, uint16_t*, KeyHash>& GetMap();
};

struct ReplaceTargetParamInfo
{
    InstructionData* inst;
    InstArgData* arg;
    bool isTargets;
};

// Per-method IR graph + side tables + mutation APIs. Owned/orchestrated by IRTransformer.
class MethodIR
{
  public:
    static void RaiseTransformException(const char* message);
    static void InitializeInstinctHandlers();

    MethodIR(hybridclr::metadata::Image* image, const MethodInfo* methodInfo, metadata::MethodBody& body, TemporaryMemoryArena& pool);
    ~MethodIR();

    static bool NeedsClassCctor(const Il2CppClass* klass);

    // IL -> IR graph construction (Setup* + TransfromBody + EmitMethodProlog).
    void BuildFromIL();
    InterpMethodInfo* BuildInterpMethodInfo();

  private:
    hybridclr::metadata::Image* _image;
    const MethodInfo* _methodInfo;
    metadata::MethodBody& _body;
    TemporaryMemoryArena& _pool;

    // Resolved data operands hold pointers until final index assignment.
    il2cpp::utils::dynamic_array<InstArgData*> _resolvedDataArgs;
    il2cpp::utils::dynamic_array<void*> _resolvedDataUniquePtrs;
    // Contiguous method-owned bytes (Switch targets blocks are 4-byte aligned).
    il2cpp::utils::dynamic_array<uint8_t> _ownedDatasBuilder;

    bool _isVoidReturn;
    const Il2CppGenericContext* _genericContext;
    Il2CppMetadataGenericContainerHandle _klassContainer;
    Il2CppMetadataGenericContainerHandle _methodContainer;


    EvalStackVariable* _retVar;
    utils::Span<EvalStackVariable*> _args;
    utils::Span<EvalStackVariable*> _locals;
    uint32_t _totalArgStackObjectSize;
    uint32_t _totalArgAndLocalStackObjectSize;
    uint32_t _maxEvalStackSize;

    std::unordered_map<uint32_t, BasicBlock*> _ilOffset2BasicBlock;
    utils::Span<BasicBlock*> _basicBlocks;
    // Parallel to _basicBlocks[i]->index == i. Allocated in SetupBasicBlocks; used only by BuildFromIL.
    utils::Span<BasicBlockEmitState*> _bbEmitStates;

    BasicBlock* _curBlock;
    uint32_t _curILOffset;
    bool _notResetILPrefixAfterCurIL;
    PrefixFlags _ilPrefix;
    Il2CppClass* _constrainedClass;
    metadata::Token2RuntimeHandleMap _tokenCache;

    il2cpp::utils::dynamic_array<ReplaceTargetParamInfo> _replaceTargetParamInfos;
    il2cpp::utils::dynamic_array<InstArgData*> _variableArgs;
    il2cpp::utils::dynamic_array<InstArgData*> _argIdxsArgs;
    BasicBlock* _prologBlock;

    void BindVariableToInstArgData(InstArgData* argData, const EvalStackVariable* variable);

    void BindVariableToInstArgData(InstArgData& argData, const EvalStackVariable* variable)
    {
        BindVariableToInstArgData(&argData, variable);
    }

    // Store the pointer until the final resolved data table is built.
    void BindResolvedData(InstArgData* argData, void* ptr);

    void BindResolvedData(InstArgData& argData, void* ptr)
    {
        BindResolvedData(&argData, ptr);
    }

    void BindArgIdxsToInstArgData(InstArgData* argData, ArgIdxsInfo* info);

    void BindArgIdxsToInstArgData(InstArgData& argData, ArgIdxsInfo* info)
    {
        BindArgIdxsToInstArgData(&argData, info);
    }

    EvalStackVariable* AllocateVariable()
    {
        return _pool.NewAny<EvalStackVariable>();
    }

    // Create* does not assign evalStackOffset; EvalStack::Push does (except frame/in-place helpers below).
    EvalStackVariable* CreateVariable(const Il2CppType* type);
    EvalStackVariable* CreateVariable(EvalStackReduceDataType evalStackReduceDataType, ArgOrLocOrFieldReduceType argOrLocOrFieldReduceType, uint32_t byteSize);
    EvalStackVariable* CreateVariable(EvalStackVariable* other);
    // In-place alias on an existing stack slot (conv / box-ref-inplace); not for normal push.
    EvalStackVariable* CreateVariableAtOffset(EvalStackReduceDataType evalStackReduceDataType, ArgOrLocOrFieldReduceType argOrLocOrFieldReduceType,
                                              uint32_t byteSize, uint32_t evalStackOffset);

    // Args/locals occupy fixed frame slots; assign offset while laying out the frame.
    EvalStackVariable* CreateArgVariable(const Il2CppType* type, uint32_t& totalArgStackObjectSize);
    EvalStackVariable* CreateExceptionVariable();

    void SetupArgs();
    void SetupLocals();
    void SetupBasicBlocks();
    void SetupExceptionClauses();
    // Emit InitLocals into fixed PrologBasicBlock (_basicBlocks[0]).
    void EmitMethodProlog();
    void AddInitLocals();
    bool WillEmitInitLocals() const;
    void TransfromBody();

    uint32_t BuildInstructionIROffsets();
    void ReplaceAllInstructionTargetWithOffset();
    void ReplaceAllInstructionVariableWithOffset();
    void ReplaceAllInstructionArgIdxsWithOffset();
    bool AssignResolvedDataIndices();
    // Write into pre-sized slab regions pointed to by result->* (nullptr = empty segment).
    void FinalizeResolvedData(InterpMethodInfo* result);
    void FinalizeOwnedDatas(InterpMethodInfo* result);

    // Encode IR into caller-provided buffer (byte size = totalInstructionSize).
    void BuildInstructionBytes(uint32_t totalInstructionSize, uint32_t* words);
    void SetupDebugInfo(InterpMethodInfo* imi);

    // M1 single-slab helpers used by BuildInterpMethodInfo.
    InterpMethodInfo* AllocateInterpMethodInfoSlab(uint32_t codeByteSize);
    void FillMethodArgDescs(InterpMethodInfo* result);
    void FillExceptionClauses(InterpMethodInfo* result);

    template <typename T>
    utils::Span<T> NewSpan(size_t count)
    {
        return utils::Span<T>(_pool.NewNAny<T>(count), count);
    }

    InstructionData* AllocateInstruction(ir::OpcodeEnum opcode, uint16_t args_count, uint32_t ilOffset)
    {
        size_t size = args_count > 1 ? sizeof(InstructionData) + (args_count - 1) * sizeof(InstArgData) : sizeof(InstructionData);
        return new (_pool.Malloc(size)) InstructionData(opcode, args_count, ilOffset);
    }

    void RegisterReplaceTargetParams(InstructionData* inst)
    {
        const InstructionMetaInfo& meta = ir::g_instructionMetaInfos[(uint32_t)inst->GetOpcode()];
        if (((uint8_t)meta.flags & (uint8_t)InstructionFlags::ContainsTarget) == 0)
            return;
        for (uint8_t i = 0; i < meta.paramCount; ++i)
        {
            const ParamMetaInfo& pm = ir::g_paramMetaInfos[meta.paramIndexStart + i];
            if (pm.kind == ParamKind::Target)
            {
                ReplaceTargetParamInfo info{inst, &inst->GetArg(pm.argIndex), false};
                _replaceTargetParamInfos.push_back(info);
            }
            else if (pm.kind == ParamKind::Targets)
            {
                ReplaceTargetParamInfo info{inst, &inst->GetArg(pm.argIndex), true};
                _replaceTargetParamInfos.push_back(info);
            }
        }
    }

    InstructionData* CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum opcode, uint16_t args_count)
    {
        InstructionData* inst = AllocateInstruction(opcode, args_count, _curILOffset);
        _curBlock->insts.push_back(inst);
        RegisterReplaceTargetParams(inst);
        return inst;
    }

    void ResetILPrefix()
    {
        _ilPrefix = PrefixFlags::None;
        _notResetILPrefixAfterCurIL = false;
        _constrainedClass = nullptr;
    }

    void AddPrefix(PrefixFlags prefix);
    void SetPrefix(PrefixFlags prefix);
    void SetConstrainedPrefix(Il2CppClass* klass);

    BasicBlockEmitState& EmitOf(BasicBlock* bb)
    {
        IL2CPP_ASSERT(bb && bb->index < _bbEmitStates.size() && _bbEmitStates[bb->index]);
        return *_bbEmitStates[bb->index];
    }

    const BasicBlockEmitState& EmitOf(BasicBlock* bb) const
    {
        IL2CPP_ASSERT(bb && bb->index < _bbEmitStates.size() && _bbEmitStates[bb->index]);
        return *_bbEmitStates[bb->index];
    }

    EvalStack& CurEvalStack()
    {
        return EmitOf(_curBlock).curEvalStack;
    }

    const EvalStack& CurEvalStack() const
    {
        return EmitOf(_curBlock).curEvalStack;
    }

    uint32_t GetCurEvalStackTop() const
    {
        return CurEvalStack().GetTotalEvalStackObjectSize();
    }

    void UpdateMaxEvalStackSize(uint32_t newSize);
    void InternalPushEvalStackVarAndUpdateMax(EvalStackVariable* var);
    EvalStackVariable* PushVarToEvalStack(EvalStackVariable* var);
    void ClearEvalStack();
    EvalStackVariable* PushPrimitiveToEvalStack(EvalStackReduceDataType dataType);
    EvalStackVariable* PushI4ToEvalStack();
    EvalStackVariable* PushRefOrPtrToEvalStack();
    EvalStackVariable* PushTypeToEvalStack(const Il2CppType* type);
    EvalStackVariable* PushClassToEvalStack(Il2CppClass* klass);
    EvalStackVariable* GetTopVar() const;
    EvalStackVariable* PopEvalStack();

    BasicBlock* GetBranchTargetBB(uint32_t globalTargetOffset);
    uint32_t CheckAndGetIROffsetByILOffset(uint32_t ilOffset);
    void SetupTargetBranchEvalStack(BasicBlock* target);
    void SetupNextAndTargetBranchEvalStack(BasicBlock* target);

    bool NeedInitLocals() const
    {
        return (_body.flags & (uint32_t)metadata::CorILMethodFormat::InitLocals) != 0;
    }

    const MethodInfo* GetMethodFromToken(uint32_t token);
    Il2CppClass* GetClassFromToken(uint32_t token);
    const FieldInfo* GetFieldFromToken(uint32_t token);
    const Il2CppType* GetTypeFromToken(uint32_t token);
    const void* GetRuntimeHandleFromToken(uint32_t token);

    static ir::OpcodeEnum SelectLdLocOpcode(ArgOrLocOrFieldReduceType reduceType, uint32_t byteSize);
    static ir::OpcodeEnum SelectStLocOpcode(ArgOrLocOrFieldReduceType reduceType, uint32_t byteSize);
    static ir::OpcodeEnum SelectBinArithOpcode(BinArithOpKind kind, EvalStackReduceDataType dataType);
    static ir::OpcodeEnum SelectBinBitOpcode(BinBitOpKind kind, EvalStackReduceDataType dataType);
    static ir::OpcodeEnum SelectBitShiftOpcode(BitShiftOpKind kind, EvalStackReduceDataType dataType);
    static ir::OpcodeEnum SelectBinCompareOpcode(BinCompareOpKind kind, EvalStackReduceDataType dataType);
    static ir::OpcodeEnum SelectCondBranchOpcode(CondBranchKind kind, EvalStackReduceDataType dataType);
    static ir::OpcodeEnum SelectConvOpcode(ConvOpKind kind, EvalStackReduceDataType srcType);
    static ir::OpcodeEnum SelectNegOpcode(EvalStackReduceDataType dataType);
    static ir::OpcodeEnum SelectNotOpcode(EvalStackReduceDataType dataType);
    static ir::OpcodeEnum SelectCkfiniteOpcode(EvalStackReduceDataType dataType);
    static ir::OpcodeEnum SelectBrTrueFalseOpcode(bool isTrue, EvalStackReduceDataType dataType);
    static ir::OpcodeEnum SelectRetOpcode(ArgOrLocOrFieldReduceType reduceType, uint32_t byteSize);
    static ir::OpcodeEnum SelectLdIndOpcode(LdIndKind kind, bool unaligned);
    static ir::OpcodeEnum SelectStIndOpcode(StIndKind kind, bool unaligned);
    static ir::OpcodeEnum SelectLdElemOpcode(LdElemKind kind);
    static ir::OpcodeEnum SelectStElemOpcode(StElemKind kind);
    static EvalStackReduceDataType GetEvalStackReduceDataTypeByReduceType(ArgOrLocOrFieldReduceType reduceType);
    static uint32_t GetByteSizeByReduceType(ArgOrLocOrFieldReduceType reduceType);

    void EmitLdLoc(const EvalStackVariable* src, EvalStackVariable* dst);
    void EmitStLoc(const EvalStackVariable* src, const EvalStackVariable* dst);
    void EmitLdLoca(const EvalStackVariable* src, EvalStackVariable* dst);

    void AddLdArg(size_t argIdx);
    void AddStArg(size_t argIdx);
    void AddLdArga(size_t argIdx);
    void AddLdLoc(size_t localIdx);
    void AddStLoc(size_t localIdx);
    void AddLdLoca(size_t localIdx);
    void AddLdNull();
    void AddLdcI4(int32_t value);
    void AddLdcI8(int64_t value);
    void AddLdcR4(float value);
    void AddLdcR8(double value);
    void AddDup();
    void AddRet();

    void AddBr(uint32_t nextOffset, int32_t targetOffset);
    void AddBrTrueOrFalse(uint32_t nextOffset, int32_t targetOffset, bool isTrue);
    void AddConditionBranch(uint32_t nextOffset, int32_t targetOffset, CondBranchKind kind);
    void AddSwitch(uint32_t nextOffset, const void* caseTargets, size_t count);

    void AddLdInd(LdIndKind kind);
    void AddStInd(StIndKind kind);
    EvalStackReduceDataType CalcBinArithResultType(EvalStackReduceDataType left, EvalStackReduceDataType right);
    uint32_t CalcArithOpEvalDataSizeByDataType(EvalStackReduceDataType dataType);
    void InsertConvFromTo(EvalStackVariable* fromVar, EvalStackVariable* toVar);
    void InsertConvForBinArithOp(EvalStackVariable* left, EvalStackVariable* right);
    void AddBinArithOp(BinArithOpKind kind);
    EvalStackReduceDataType CalcBitOpResultType(EvalStackReduceDataType left, EvalStackReduceDataType right);
    void AddBinBitOp(BinBitOpKind kind);
    void AddBitShiftOp(BitShiftOpKind kind);
    void AddNeg();
    void AddNot();
    void AddBinCompareOp(BinCompareOpKind kind);
    void AddConv(ConvOpKind kind, EvalStackReduceDataType dataType);
    void AddCkfinite();

    const MethodInfo* FindRedirectCreateString(const MethodInfo* ctorMethod);
    ArgIdxsInfo* CreateArgIdxsInfo(uint32_t argCount, bool forceAtLeastOneSlot = false);
    enum class CallRetKind
    {
        Void,
        Ret,
        RetExpand,
    };
    static CallRetKind GetCallRetKind(const Il2CppType* returnType);
    static ir::OpcodeEnum SelectCallNativeOpcode(bool isInstance, CallRetKind retKind);
    static ir::OpcodeEnum SelectCallVirtOpcode(CallRetKind retKind, bool preferInterp = false);
    void FillMethodArgVars(ArgIdxsInfo* info, const MethodInfo* method, size_t callArgEvalStackIdxBase, bool hasThis);
    void EnsureDirectlyCallMethodPointer(const MethodInfo* method);
    void EnsureTypeFullyInstantiated(const Il2CppType* type);
    void EnsureDeclaringTypeFullyInstantiated(const Il2CppClass* declaringType);
    InstructionData* EmitCallInterp(const MethodInfo* method, EvalStackVariable* frameVar, bool isVirt);
    void EmitCallNative(const MethodInfo* method, size_t callArgEvalStackIdxBase, bool isInstance);
    void EmitCallVirtNative(const MethodInfo* method, size_t callArgEvalStackIdxBase, bool preferInterp = false);
    void EmitCallInterpVirtFast(const MethodInfo* method, size_t callArgEvalStackIdxBase, EvalStackVariable* frameVar);
    void EmitCallPInvoke(const MethodInfo* method, size_t callArgEvalStackIdxBase);
    bool TryEmitMulticastDelegateCall(const MethodInfo* method, size_t callArgEvalStackIdxBase);
    bool TryAddCallGeneralInstruments(const MethodInfo* method, size_t callArgEvalStackIdxBase, bool isInstance);
    void AddCallCommon(const MethodInfo* method, bool isNewObj, bool isCallVirt);
    void AddCall(const MethodInfo* method);
    bool TryAddInstinctInstruments(const MethodInfo* method);
    bool TryAddInstinctInstrumentsByName(const MethodInfo* method);
    bool TryAddArrayInstinctInstruments(const MethodInfo* method);
    static ir::OpcodeEnum CalcGetMdArrayElementOpcode(const Il2CppType* eleType);

    // Instinct handlers (looked up by ns+class+method name hash map)
    bool IH_Object_Ctor(const MethodInfo* method);
    bool IH_Nullable_Ctor(const MethodInfo* method);
    bool IH_Nullable_GetValueOrDefault(const MethodInfo* method);
    bool IH_Nullable_get_HasValue(const MethodInfo* method);
    bool IH_Nullable_get_Value(const MethodInfo* method);
    bool IH_Array_GetGenericValueImpl(const MethodInfo* method);
    bool IH_Array_SetGenericValueImpl(const MethodInfo* method);
    bool IH_Array_UnsafeMov(const MethodInfo* method);
    bool IH_Interlocked_CompareExchange(const MethodInfo* method);
    bool IH_Interlocked_Exchange(const MethodInfo* method);
    bool IH_JitHelpers_UnsafeEnumCast(const MethodInfo* method);
    bool IH_JitHelpers_UnsafeEnumCastLong(const MethodInfo* method);
    bool IH_JitHelpers_UnsafeCast(const MethodInfo* method);
    bool IH_Assembly_GetExecutingAssembly(const MethodInfo* method);
    bool IH_MethodBase_GetCurrentMethod(const MethodInfo* method);
    bool IH_UnityEngine_Vector2_Ctor(const MethodInfo* method);
    bool IH_UnityEngine_Vector3_Ctor(const MethodInfo* method);
    bool IH_UnityEngine_Vector4_Ctor(const MethodInfo* method);
    bool IH_ByReference_get_Value(const MethodInfo* method);
    bool IH_Activator_CreateInstance(const MethodInfo* method);

    // newobj instinct handlers (looked up by ns+class hash map)
    bool CIH_Object(const MethodInfo* method);
    bool CIH_String(const MethodInfo* method);
    bool CIH_Nullable(const MethodInfo* method);
    bool CIH_MdArray(const MethodInfo* method);
    bool CIH_Delegate(const MethodInfo* method);
    bool CIH_UnityEngine_Vector2(const MethodInfo* method);
    bool CIH_UnityEngine_Vector3(const MethodInfo* method);
    bool CIH_UnityEngine_Vector4(const MethodInfo* method);
    bool CIH_ByReference(const MethodInfo* method);

    bool TryHandleNewObjIntrinsic(const MethodInfo* method);
    void AddNewObj(const MethodInfo* method);
    void AddNewObjCreateString(const MethodInfo* createStringMethod, size_t paramCount);
    void AddEnumHashCodeCall(Il2CppClass* enumKlass);
    void AddBoxRefInplace(Il2CppClass* klass, size_t evalStackIdx, EvalStackVariable* obj);
    void AddLdIndRefInplace(size_t evalStackIdx, EvalStackVariable* obj);
    void AddCallVirt(const MethodInfo* method);
    void AddCalli(const metadata::ResolveStandAloneMethodSig& methodSig);
    void AddLdFtn(const MethodInfo* method);
    void AddLdVirtFtn(const MethodInfo* method);
    void AddInitObj(Il2CppClass* klass);
    void AddCpObj(Il2CppClass* klass);
    void AddLdObj(Il2CppClass* klass);
    void AddStObj(Il2CppClass* klass);
    void AddLdStr(uint32_t userStringIndex);
    void AddCastClass(Il2CppClass* klass);
    void AddIsInst(Il2CppClass* klass);
    void AddBox(Il2CppClass* klass);
    void AddUnbox(Il2CppClass* klass);
    void AddUnboxAny(Il2CppClass* klass);
    void AddLdFld(const FieldInfo* field);
    void AddLdFlda(const FieldInfo* field);
    void AddStFld(const FieldInfo* field);
    void AddLdSFld(const FieldInfo* field);
    bool TryAddDirectStaticFieldAccess(const FieldInfo* field, ir::OpcodeEnum opcode, EvalStackVariable* slot, size_t width);
    void AddLdSFlda(const FieldInfo* field);
    void AddStSFld(const FieldInfo* field);
    void AddNewArr(Il2CppClass* eleKlass);
    void AddLdLen();
    void AddLdElema(Il2CppClass* eleKlass);
    void AddLdElem(LdElemKind kind, EvalStackReduceDataType dataType);
    void AddLdElemAny(Il2CppClass* eleKlass);
    void AddStElem(StElemKind kind, EvalStackReduceDataType dataType);
    void AddStElemAny(Il2CppClass* eleKlass);
    void AddMkRefAny(Il2CppClass* klass);
    void AddRefAnyType();
    void AddRefAnyVal(Il2CppClass* klass);
    void AddLdToken(uint32_t token);
    void AddThrow();
    void AddRethrow();
    void AddEndFinally();
    void AddEndFilter();
    void AddLeave(uint32_t nextOffset, int32_t targetOffset);
    void AddArgList();
    void AddLocAlloc();
    void AddCpBlk();
    void AddInitBlk();
    void AddSizeOf(const Il2CppType* type);

    void InsertMemoryBarrier(bool resetFlags = true);
};
} // namespace interp
} // namespace hybridclr
