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

#include "MethodIR.h"
#include "../CallGeneralOpcodeTables.inl"

#include <algorithm>
#include <cstring>
#include <climits>
#include <memory>
#include <vector>
#include <string>

#include "BasicBlockSpliter.h"
#include "IRDiagnostics.h"
#include "../InterpreterUtil.h"

#include "../../metadata/TokenUtil.h"
#include "../../metadata/MetadataIndex.h"
#include "../../metadata/MetadataUtil.h"
#include "../../metadata/MemberResolve.h"
#include "../../metadata/MetadataDef.h"
#include "../../metadata/Opcodes.h"
#include "../../metadata/PdbSymbolStore.h"
#include "../../metadata/InterpreterImage.h"
#include "../../metadata/Assembly.h"
#include "../../Il2CppCompatibleDef.h"
#include "../../utils/AtomicUtil.h"
#include "../../utils/ByteOrder.h"
#include "../../utils/MemoryUtil.h"
#include "../../profiler/Profiler.h"

#include "hybridclr/interp/InterpreterDefs.h"
#include "hybridclr/interp/MethodBridge.h"
#include "utils/Memory.h"
#include "utils/dynamic_array.h"
#include "vm/Class.h"
#include "vm/Object.h"
#include "vm/Exception.h"
#include "vm/Field.h"
#include "vm/String.h"
#include "vm/Runtime.h"
#include "vm/PlatformInvoke.h"
#include "vm/Type.h"
#include "metadata/GenericMetadata.h"
#include "utils/StringUtils.h"
#include "utils/StringView.h"
#include "../../utils/ExceptionUtil.h"

namespace hybridclr
{
namespace interp
{

using hybridclr::utils::ByteOrder;
using metadata::MetadataIndex;
using metadata::MetadataUtil;
using metadata::OpcodeValue;
using metadata::TokenUtil;

namespace
{
struct ArgIdxsPoolHolder
{
    std::unordered_map<ArgIdxsPool::Key, uint16_t*, ArgIdxsPool::KeyHash> map;
};
} // namespace

std::unordered_map<ArgIdxsPool::Key, uint16_t*, ArgIdxsPool::KeyHash>& ArgIdxsPool::GetMap()
{
    static ArgIdxsPoolHolder* holder = new (HYBRIDCLR_METADATA_MALLOC(sizeof(ArgIdxsPoolHolder))) ArgIdxsPoolHolder();
    return holder->map;
}

uint16_t* ArgIdxsPool::Intern(const uint16_t* offsets, uint32_t count, bool forceAtLeastOneSlot)
{
    Key key{offsets, count};
    auto& map = GetMap();
    auto it = map.find(key);
    if (it != map.end())
        return it->second;

    size_t byteSize = (size_t)count * sizeof(uint16_t);
    if (forceAtLeastOneSlot && byteSize < sizeof(void*))
        byteSize = sizeof(void*);
    if (byteSize == 0)
        byteSize = sizeof(void*); // keep a stable non-null pointer for empty sequences

    uint16_t* storage = (uint16_t*)HYBRIDCLR_METADATA_CALLOC(1, byteSize);
    if (count > 0)
        std::memcpy(storage, offsets, count * sizeof(uint16_t));

    // Key must point at interned storage (input `offsets` may be stack temp).
    Key storedKey{storage, count};
    map.insert({storedKey, storage});
    HYBRIDCLR_INTERNAL_PROFILER_RECORD_ALLOC(profiler::MemoryTag::ArgIdxs, (int64_t)byteSize);
    HYBRIDCLR_INTERNAL_PROFILER_ADD_GAUGE(profiler::CounterId::ArgIdxsPoolEntries, 1);
    return storage;
}

static EvalStackReduceDataType GetEvalStackReduceDataType(const Il2CppType* type)
{
    if (type->byref)
        return EvalStackReduceDataType::RefOrPtr;
    switch (type->type)
    {
    case IL2CPP_TYPE_BOOLEAN:
    case IL2CPP_TYPE_I1:
    case IL2CPP_TYPE_U1:
    case IL2CPP_TYPE_CHAR:
    case IL2CPP_TYPE_I2:
    case IL2CPP_TYPE_U2:
    case IL2CPP_TYPE_I4:
    case IL2CPP_TYPE_U4:
        return EvalStackReduceDataType::I4;
    case IL2CPP_TYPE_R4:
        return EvalStackReduceDataType::R4;
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
        return EvalStackReduceDataType::I8;
    case IL2CPP_TYPE_R8:
        return EvalStackReduceDataType::R8;
    case IL2CPP_TYPE_I:
    case IL2CPP_TYPE_U:
    case IL2CPP_TYPE_FNPTR:
    case IL2CPP_TYPE_PTR:
    case IL2CPP_TYPE_BYREF:
    case IL2CPP_TYPE_STRING:
    case IL2CPP_TYPE_CLASS:
    case IL2CPP_TYPE_ARRAY:
    case IL2CPP_TYPE_SZARRAY:
    case IL2CPP_TYPE_OBJECT:
        return EvalStackReduceDataType::RefOrPtr;
    case IL2CPP_TYPE_TYPEDBYREF:
        return EvalStackReduceDataType::Other;
    case IL2CPP_TYPE_VALUETYPE:
    {
        Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
        return klass->enumtype ? GetEvalStackReduceDataType(&klass->element_class->byval_arg) : EvalStackReduceDataType::Other;
    }
    case IL2CPP_TYPE_GENERICINST:
    {
        Il2CppGenericClass* genericClass = type->data.generic_class;
        if (genericClass->type->type == IL2CPP_TYPE_CLASS)
            return EvalStackReduceDataType::RefOrPtr;
        Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
        return klass->enumtype ? GetEvalStackReduceDataType(&klass->element_class->byval_arg) : EvalStackReduceDataType::Other;
    }
    default:
        MethodIR::RaiseTransformException("GetEvalStackReduceDataType invalid type");
        return EvalStackReduceDataType::Other;
    }
}

MethodIR::MethodIR(hybridclr::metadata::Image* image, const MethodInfo* methodInfo, metadata::MethodBody& body, TemporaryMemoryArena& pool)
    : _image(image), _methodInfo(methodInfo), _body(body), _pool(pool), _retVar(nullptr), _totalArgStackObjectSize(0),
      _totalArgAndLocalStackObjectSize(0), _maxEvalStackSize(0), _curBlock(nullptr), _curILOffset(0), _notResetILPrefixAfterCurIL(false),
      _ilPrefix(PrefixFlags::None), _constrainedClass(nullptr), _tokenCache(64), _prologBlock(nullptr)
{
    _isVoidReturn = MetadataUtil::IsReturnVoidMethod(methodInfo);
    _genericContext = methodInfo->is_inflated ? &methodInfo->genericMethod->context : nullptr;
    _klassContainer = metadata::MetadataUtil::GetGenericContainerFromIl2CppType(&methodInfo->klass->byval_arg);
    _methodContainer = methodInfo->is_inflated ? methodInfo->genericMethod->methodDefinition->genericContainerHandle
                                               : (methodInfo->is_generic ? methodInfo->genericContainerHandle : nullptr);
}

MethodIR::~MethodIR()
{
}

void MethodIR::RaiseTransformException(const char* message)
{
    TEMP_FORMAT(errMsg, "Transform exception: %s", message);
    utils::ExceptionUtil::RaiseBadImageFormatException(errMsg);
}

void MethodIR::BuildFromIL()
{
    HYBRIDCLR_INTERNAL_PROFILER_TIMING_SCOPE(profiler::CounterId::TransformTimeNs);
    SetupArgs();
    SetupLocals();
    _maxEvalStackSize = _totalArgAndLocalStackObjectSize;
    SetupBasicBlocks();
    SetupExceptionClauses();
    EmitMethodProlog();
    TransfromBody();
}

EvalStackVariable* MethodIR::CreateVariable(const Il2CppType* type)
{
    EvalStackVariable* v = AllocateVariable();
    ArgOrLocOrFieldDescInfo descInfo = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(type);
    v->originalReduceType = descInfo.type;
    v->reduceType = GetEvalStackReduceDataType(type);
    v->byteSize = (uint32_t)descInfo.byteSize;
    v->evalStackObjectSize = InterpreterUtil::GetStackObjectSizeByByteSize(v->byteSize);
    v->evalStackOffset = kEvalStackVariableInvalidOffset;
    v->type = type;
    return v;
}

EvalStackVariable* MethodIR::CreateVariable(EvalStackReduceDataType evalStackReduceDataType, ArgOrLocOrFieldReduceType argOrLocOrFieldReduceType,
                                                 uint32_t byteSize)
{
    EvalStackVariable* v = AllocateVariable();
    v->reduceType = evalStackReduceDataType;
    v->originalReduceType = argOrLocOrFieldReduceType;
    v->byteSize = byteSize;
    v->evalStackObjectSize = InterpreterUtil::GetStackObjectSizeByByteSize(v->byteSize);
    v->evalStackOffset = kEvalStackVariableInvalidOffset;
    v->type = nullptr;
    return v;
}

EvalStackVariable* MethodIR::CreateVariable(EvalStackVariable* other)
{
    EvalStackVariable* v = AllocateVariable();
    *v = *other;
    // Clone for a new stack slot; Push will assign the offset.
    v->evalStackOffset = kEvalStackVariableInvalidOffset;
    return v;
}

EvalStackVariable* MethodIR::CreateVariableAtOffset(EvalStackReduceDataType evalStackReduceDataType, ArgOrLocOrFieldReduceType argOrLocOrFieldReduceType,
                                                         uint32_t byteSize, uint32_t evalStackOffset)
{
    EvalStackVariable* v = CreateVariable(evalStackReduceDataType, argOrLocOrFieldReduceType, byteSize);
    v->evalStackOffset = evalStackOffset;
    return v;
}

EvalStackVariable* MethodIR::CreateArgVariable(const Il2CppType* type, uint32_t& totalArgStackObjectSize)
{
    EvalStackVariable* v = CreateVariable(type);
    v->evalStackOffset = totalArgStackObjectSize;
    totalArgStackObjectSize += v->evalStackObjectSize;
    return v;
}

EvalStackVariable* MethodIR::CreateExceptionVariable()
{
    return CreateVariable(EvalStackReduceDataType::RefOrPtr, ArgOrLocOrFieldReduceType::Ref, PTR_SIZE);
}

void MethodIR::SetupArgs()
{
    _retVar = _isVoidReturn ? nullptr : CreateVariable(_methodInfo->return_type);
    bool isInstanceMethod = MetadataUtil::IsInstanceMethod(_methodInfo);
    uint32_t argumentNumIncludeThis = MetadataUtil::GetActualArgumentNum(_methodInfo);

    uint32_t totalArgStackObjectSize = 0;
    _args = utils::Span<EvalStackVariable*>(_pool.NewNAny<EvalStackVariable*>(argumentNumIncludeThis), argumentNumIncludeThis);
    if (isInstanceMethod)
    {
        const Il2CppType* thisType =
            metadata::MetadataUtil::IsClassValueType(_methodInfo->klass) ? &_methodInfo->klass->this_arg : &_methodInfo->klass->byval_arg;
        _args[0] = CreateArgVariable(thisType, totalArgStackObjectSize);
    }
    size_t indexOffset = isInstanceMethod ? 1 : 0;
    for (size_t i = 0, n = _methodInfo->parameters_count; i < n; i++)
    {
        _args[i + indexOffset] = CreateArgVariable(_methodInfo->parameters[i], totalArgStackObjectSize);
    }
    _totalArgStackObjectSize = totalArgStackObjectSize;
}

void MethodIR::SetupLocals()
{
    _totalArgAndLocalStackObjectSize = _totalArgStackObjectSize;
    _locals = utils::Span<EvalStackVariable*>(nullptr, 0);

    uint32_t localVarSigToken = _body.localVarSigToken;
    if (localVarSigToken == 0)
        return;

    metadata::ICliMetaReader& metaReader = _image->GetMetaReader();
    metadata::TbStandAloneSig sigData = metaReader.ReadStandAloneSig(TokenUtil::DecodeTokenRowIndex(localVarSigToken));
    metadata::BlobReader reader = metaReader.GetBlobReaderByRawIndex(sigData.signature);
    il2cpp::utils::dynamic_array<const Il2CppType*> localVars;
    _image->ReadLocalVarSig(reader, _klassContainer, _methodContainer, localVars);
    if (localVars.empty())
        return;
    _locals = utils::Span<EvalStackVariable*>(_pool.NewNAny<EvalStackVariable*>(localVars.size()), localVars.size());
    for (size_t i = 0, n = localVars.size(); i < n; i++)
    {
        const Il2CppType* inflatedType =
            _genericContext ? il2cpp::metadata::GenericMetadata::InflateIfNeeded(localVars[i], _genericContext, true) : localVars[i];
        EnsureTypeFullyInstantiated(inflatedType);
        _locals[i] = CreateArgVariable(inflatedType, _totalArgAndLocalStackObjectSize);
    }
}

void MethodIR::SetupBasicBlocks()
{
    const uint32_t codeSize = _body.codeSize;
    if (codeSize == 0)
        RaiseTransformException("codeSize is 0");

    BasicBlockSpliter blockSpliter(_body);
    blockSpliter.SplitBasicBlocks();
    auto& splitOffsets = blockSpliter.GetSplitOffsets();
    il2cpp::utils::dynamic_array<uint32_t> splitOffsetsArray;
    splitOffsetsArray.reserve(splitOffsets.size() + 1);
    for (uint32_t ilOffset : splitOffsets)
    {
        if (ilOffset != 0)
            splitOffsetsArray.push_back(ilOffset);
    }
    if (splitOffsets.find(codeSize) == splitOffsets.end())
        splitOffsetsArray.push_back(codeSize);
    std::sort(splitOffsetsArray.begin(), splitOffsetsArray.end());

    // +1 prolog (always) + IL blocks + endBB
    _basicBlocks = NewSpan<BasicBlock*>(splitOffsetsArray.size() + 2);
    _bbEmitStates = NewSpan<BasicBlockEmitState*>(_basicBlocks.size());

    auto allocEmit = [this](BasicBlock* bb, bool initedEvalStack, uint32_t ilBegin, uint32_t ilEnd) {
        BasicBlockEmitState* es = _pool.NewAny<BasicBlockEmitState>();
        es->visited = false;
        es->initedEvalStack = initedEvalStack;
        es->ilOffsetBegin = ilBegin;
        es->ilOffsetEnd = ilEnd;
        es->outEvalStackTop = _totalArgAndLocalStackObjectSize;
        es->inEvalStack.Reset(_totalArgAndLocalStackObjectSize);
        es->curEvalStack.Reset(_totalArgAndLocalStackObjectSize);
        _bbEmitStates[bb->index] = es;
    };

    BasicBlock* prolog = _pool.NewAny<BasicBlock>();
    prolog->index = 0;
    prolog->isProlog = true;
    prolog->isExceptionBoundary = false;
    prolog->irOffset = 0;
    // Zero-length IL range; not in _ilOffset2BasicBlock - GetBranchTargetBB(0) is the real IL0 BB.
    prolog->nextBlock = nullptr;
    _basicBlocks[0] = prolog;
    _prologBlock = prolog;
    allocEmit(prolog, true, 0, 0);

    size_t i = 1;
    uint32_t lastILOffset = 0;
    BasicBlock* lastBB = prolog;
    for (uint32_t ilOffset : splitOffsetsArray)
    {
        BasicBlock* bb = _pool.NewAny<BasicBlock>();
        bb->index = (uint32_t)i;
        bb->isProlog = false;
        bb->isExceptionBoundary = false;
        bb->irOffset = 0;
        bb->nextBlock = nullptr;
        _basicBlocks[i] = bb;
        allocEmit(bb, false, lastILOffset, ilOffset);
        _ilOffset2BasicBlock[lastILOffset] = bb;
        lastBB->nextBlock = bb;
        lastBB = bb;
        lastILOffset = ilOffset;
        ++i;
    }
    BasicBlock* endBB = _pool.NewAny<BasicBlock>();
    endBB->index = (uint32_t)i;
    endBB->isProlog = false;
    endBB->isExceptionBoundary = false;
    endBB->irOffset = 0;
    endBB->nextBlock = nullptr;
    _ilOffset2BasicBlock[codeSize] = endBB;
    _basicBlocks[i] = endBB;
    allocEmit(endBB, true, codeSize, codeSize);
    lastBB->nextBlock = endBB;
    IL2CPP_ASSERT(i + 1 == _basicBlocks.size());
    _curBlock = _prologBlock;
}

bool MethodIR::WillEmitInitLocals() const
{
    if (!NeedInitLocals() || _locals.empty())
        return false;
    uint32_t localSize = _totalArgAndLocalStackObjectSize - _totalArgStackObjectSize;
    return localSize != 0;
}

void MethodIR::EmitMethodProlog()
{
    IL2CPP_ASSERT(_prologBlock != nullptr && _curBlock == _prologBlock);
    _curILOffset = 0;
    AddInitLocals();
}

void MethodIR::SetupExceptionClauses()
{
    const auto& exceptionClauses = _body.exceptionClauses;
    for (size_t i = 0, n = exceptionClauses.size(); i < n; i++)
    {
        const auto& curClause = exceptionClauses[i];
        auto itTry = _ilOffset2BasicBlock.find(curClause.tryOffset);
        if (itTry == _ilOffset2BasicBlock.end())
            RaiseTransformException("exception clause try offset not found");
        auto itHandler = _ilOffset2BasicBlock.find(curClause.handlerOffsets);
        if (itHandler == _ilOffset2BasicBlock.end())
            RaiseTransformException("exception clause handler offset not found");
        BasicBlock* handlerBB = itHandler->second;
        itTry->second->isExceptionBoundary = true;
        handlerBB->isExceptionBoundary = true;
        GetBranchTargetBB(curClause.tryOffset + curClause.tryLength)->isExceptionBoundary = true;
        GetBranchTargetBB(curClause.handlerOffsets + curClause.handlerLength)->isExceptionBoundary = true;
        // finally/fault entries also have a fixed (empty) input stack.
        EmitOf(handlerBB).initedEvalStack = true;

        metadata::CorILExceptionClauseType exceptionClauseType = curClause.flags;
        if (curClause.flags == metadata::CorILExceptionClauseType::Exception || curClause.flags == metadata::CorILExceptionClauseType::Filter)
        {
            EmitOf(handlerBB).inEvalStack.Push(CreateExceptionVariable());
            EmitOf(handlerBB).initedEvalStack = true;
        }

        if (exceptionClauseType == metadata::CorILExceptionClauseType::Filter)
        {
            uint32_t filterOffset = curClause.classTokenOrFilterOffset;
            auto itFilter = _ilOffset2BasicBlock.find(filterOffset);
            if (itFilter == _ilOffset2BasicBlock.end())
                RaiseTransformException("exception clause filter offset not found");
            BasicBlock* filterBB = itFilter->second;
            if (!(filterOffset >= curClause.tryOffset + curClause.tryLength && filterOffset < curClause.handlerOffsets))
                RaiseTransformException("exception clause filter offset is not in try block");
            filterBB->isExceptionBoundary = true;
            EmitOf(filterBB).inEvalStack.Push(CreateExceptionVariable());
            EmitOf(filterBB).initedEvalStack = true;
        }
        if (i > 0)
        {
            const auto& prevClause = exceptionClauses[i - 1];
            const uint32_t prevTryEndOffset = prevClause.tryOffset + prevClause.tryLength;
            const uint32_t curTryEndOffset = curClause.tryOffset + curClause.tryLength;
            bool tryDisjoint = prevTryEndOffset <= curClause.tryOffset || curTryEndOffset <= prevClause.tryOffset;
            if (!tryDisjoint)
            {
                if (!(curClause.tryOffset <= prevClause.tryOffset && curTryEndOffset >= prevTryEndOffset))
                    RaiseTransformException("overlapping try blocks: src (outer) must contain last (inner)");
            }
            const uint32_t prevHandlerEndOffset = prevClause.handlerOffsets + prevClause.handlerLength;
            const uint32_t curHandlerEndOffset = curClause.handlerOffsets + curClause.handlerLength;
            bool handlerDisjoint = prevHandlerEndOffset <= curClause.handlerOffsets || curHandlerEndOffset <= prevClause.handlerOffsets;
            if (!handlerDisjoint)
            {
                if (!((curClause.handlerOffsets <= prevClause.handlerOffsets && curHandlerEndOffset >= prevHandlerEndOffset) ||
                      (prevClause.handlerOffsets <= curClause.handlerOffsets && prevHandlerEndOffset >= curHandlerEndOffset)))
                    RaiseTransformException("overlapping handlers: src (outer) must contain last (inner)");
            }
        }
    }
}

void MethodIR::AddInitLocals()
{
    if (!WillEmitInitLocals())
        return;
    IL2CPP_ASSERT(_curBlock && _curBlock->isProlog);
    uint32_t localSize = _totalArgAndLocalStackObjectSize - _totalArgStackObjectSize;
    EvalStackVariable* fakeLocalsStart = CreateVariable(EvalStackReduceDataType::Other, ArgOrLocOrFieldReduceType::S, localSize * sizeof(StackObject));
    fakeLocalsStart->evalStackOffset = _totalArgStackObjectSize;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::InitLocals, 2);
    BindVariableToInstArgData(inst->GetArg(0), fakeLocalsStart);
    inst->GetArg(1).SetU32(localSize);
}

void MethodIR::AddPrefix(PrefixFlags prefix)
{
    _ilPrefix = (PrefixFlags)((uint32_t)_ilPrefix | (uint32_t)prefix);
    _notResetILPrefixAfterCurIL = true;
}

void MethodIR::SetPrefix(PrefixFlags prefix)
{
    _ilPrefix = prefix;
    _notResetILPrefixAfterCurIL = true;
}

void MethodIR::SetConstrainedPrefix(Il2CppClass* klass)
{
    _ilPrefix = PrefixFlags::Constrained;
    _notResetILPrefixAfterCurIL = true;
    _constrainedClass = klass;
}

void MethodIR::UpdateMaxEvalStackSize(uint32_t newSize)
{
    if (newSize > _maxEvalStackSize)
        _maxEvalStackSize = newSize;
}

void MethodIR::InternalPushEvalStackVarAndUpdateMax(EvalStackVariable* var)
{
    // New vars: Push assigns offset. Re-push of a just-popped var (e.g. identity conv): PushExisting.
    if (var->evalStackOffset == kEvalStackVariableInvalidOffset)
        CurEvalStack().Push(var);
    else
        CurEvalStack().PushExisting(var);
    UpdateMaxEvalStackSize(CurEvalStack().GetTotalEvalStackObjectSize());
}

EvalStackVariable* MethodIR::PushVarToEvalStack(EvalStackVariable* var)
{
    EvalStackVariable* evalStackVar = CreateVariable(var);
    InternalPushEvalStackVarAndUpdateMax(evalStackVar);
    return evalStackVar;
}

void MethodIR::ClearEvalStack()
{
    CurEvalStack().Clear();
}

EvalStackVariable* MethodIR::PushPrimitiveToEvalStack(EvalStackReduceDataType dataType)
{
    ArgOrLocOrFieldReduceType reduceType;
    uint32_t dataSize;
    switch (dataType)
    {
    case EvalStackReduceDataType::I4:
        reduceType = ArgOrLocOrFieldReduceType::I4;
        dataSize = 4;
        break;
    case EvalStackReduceDataType::I8:
        reduceType = ArgOrLocOrFieldReduceType::I8;
        dataSize = 8;
        break;
    case EvalStackReduceDataType::R4:
        reduceType = ArgOrLocOrFieldReduceType::R4;
        dataSize = 4;
        break;
    case EvalStackReduceDataType::R8:
        reduceType = ArgOrLocOrFieldReduceType::R8;
        dataSize = 8;
        break;
    case EvalStackReduceDataType::RefOrPtr:
        reduceType = ArgOrLocOrFieldReduceType::Ref;
        dataSize = PTR_SIZE;
        break;
    default:
        RaiseTransformException("PushPrimitiveToEvalStack invalid type");
        return nullptr;
    }
    EvalStackVariable* evalStackVar = CreateVariable(dataType, reduceType, dataSize);
    InternalPushEvalStackVarAndUpdateMax(evalStackVar);
    return evalStackVar;
}

EvalStackVariable* MethodIR::PushI4ToEvalStack()
{
    return PushPrimitiveToEvalStack(EvalStackReduceDataType::I4);
}

EvalStackVariable* MethodIR::PushRefOrPtrToEvalStack()
{
    return PushPrimitiveToEvalStack(EvalStackReduceDataType::RefOrPtr);
}

EvalStackVariable* MethodIR::PushTypeToEvalStack(const Il2CppType* type)
{
    EvalStackVariable* evalStackVar = CreateVariable(type);
    InternalPushEvalStackVarAndUpdateMax(evalStackVar);
    return evalStackVar;
}

EvalStackVariable* MethodIR::PushClassToEvalStack(Il2CppClass* klass)
{
    return PushTypeToEvalStack(&klass->byval_arg);
}

EvalStackVariable* MethodIR::GetTopVar() const
{
    if (CurEvalStack().IsEmpty())
        RaiseTransformException("eval stack empty");
    return CurEvalStack().GetVar(CurEvalStack().GetVarCount() - 1);
}

EvalStackVariable* MethodIR::PopEvalStack()
{
    if (CurEvalStack().IsEmpty())
        RaiseTransformException("eval stack empty");
    return CurEvalStack().Pop();
}

BasicBlock* MethodIR::GetBranchTargetBB(uint32_t ilOffset)
{
    auto it = _ilOffset2BasicBlock.find(ilOffset);
    if (it == _ilOffset2BasicBlock.end())
        RaiseTransformException("branch target basic block not found");
    return it->second;
}

uint32_t MethodIR::CheckAndGetIROffsetByILOffset(uint32_t ilOffset)
{
    auto it = _ilOffset2BasicBlock.find(ilOffset);
    if (it == _ilOffset2BasicBlock.end())
        RaiseTransformException("branch target basic block not found");
    return it->second->irOffset;
}

void MethodIR::SetupTargetBranchEvalStack(BasicBlock* target)
{
    size_t curEvalStackSize = CurEvalStack().GetVarCount();
    if (EmitOf(target).initedEvalStack)
    {
        if (EmitOf(target).inEvalStack.GetTotalEvalStackObjectSize() != CurEvalStack().GetTotalEvalStackObjectSize() ||
            EmitOf(target).inEvalStack.GetVarCount() != curEvalStackSize)
            RaiseTransformException("branch eval stack mismatch");
        for (size_t i = 0; i < curEvalStackSize; ++i)
        {
            EvalStackVariable* targetVar = EmitOf(target).inEvalStack.GetVar(i);
            EvalStackVariable* curVar = CurEvalStack().GetVar(i);
            if (targetVar->reduceType != curVar->reduceType || targetVar->evalStackOffset != curVar->evalStackOffset ||
                targetVar->evalStackObjectSize != curVar->evalStackObjectSize ||
                (targetVar->reduceType == EvalStackReduceDataType::Other && targetVar->byteSize != curVar->byteSize))
                RaiseTransformException("branch eval stack var mismatch");
        }
    }
    else
    {
        if (!EmitOf(target).inEvalStack.IsEmpty())
            RaiseTransformException("uninitialized branch target has a nonempty eval stack");
        EmitOf(target).initedEvalStack = true;
        EmitOf(target).inEvalStack.Reset(_totalArgAndLocalStackObjectSize);
        for (size_t i = 0; i < curEvalStackSize; ++i)
            EmitOf(target).inEvalStack.PushExisting(CurEvalStack().GetVar(i));
    }
}

void MethodIR::SetupNextAndTargetBranchEvalStack(BasicBlock* target)
{
    SetupTargetBranchEvalStack(target);
    if (_curBlock->nextBlock)
        SetupTargetBranchEvalStack(_curBlock->nextBlock);
}

const MethodInfo* MethodIR::GetMethodFromToken(uint32_t token)
{
    const MethodInfo* method = _image->GetMethodInfoFromToken(_tokenCache, token, _klassContainer, _methodContainer, _genericContext);
    if (!method)
        RaiseTransformException("invalid method token");
    return method;
}

Il2CppClass* MethodIR::GetClassFromToken(uint32_t token)
{
    Il2CppClass* klass = _image->GetClassFromToken(_tokenCache, token, _klassContainer, _methodContainer, _genericContext);
    if (!klass)
        RaiseTransformException("invalid class token");
    return klass;
}

const FieldInfo* MethodIR::GetFieldFromToken(uint32_t token)
{
    const FieldInfo* field = _image->GetFieldInfoFromToken(_tokenCache, token, _klassContainer, _methodContainer, _genericContext);
    if (!field)
        RaiseTransformException("invalid field token");
    return field;
}

const Il2CppType* MethodIR::GetTypeFromToken(uint32_t token)
{
    Il2CppClass* klass = GetClassFromToken(token);
    return &klass->byval_arg;
}

const void* MethodIR::GetRuntimeHandleFromToken(uint32_t token)
{
    const void* handle = _image->GetRuntimeHandleFromToken(_tokenCache, token, _klassContainer, _methodContainer, _genericContext);
    if (!handle)
        RaiseTransformException("invalid runtime handle token");
    return handle;
}

EvalStackReduceDataType MethodIR::GetEvalStackReduceDataTypeByReduceType(ArgOrLocOrFieldReduceType reduceType)
{
    switch (reduceType)
    {
    case ArgOrLocOrFieldReduceType::I1:
    case ArgOrLocOrFieldReduceType::U1:
    case ArgOrLocOrFieldReduceType::I2:
    case ArgOrLocOrFieldReduceType::U2:
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        return EvalStackReduceDataType::I4;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        return EvalStackReduceDataType::I8;
    case ArgOrLocOrFieldReduceType::Ref:
        return EvalStackReduceDataType::RefOrPtr;
    case ArgOrLocOrFieldReduceType::S:
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        return EvalStackReduceDataType::Other;
    default:
        RaiseTransformException("GetEvalStackReduceDataTypeByReduceType");
        return EvalStackReduceDataType::Other;
    }
}

uint32_t MethodIR::GetByteSizeByReduceType(ArgOrLocOrFieldReduceType reduceType)
{
    switch (reduceType)
    {
    case ArgOrLocOrFieldReduceType::I1:
    case ArgOrLocOrFieldReduceType::U1:
        return 1;
    case ArgOrLocOrFieldReduceType::I2:
    case ArgOrLocOrFieldReduceType::U2:
        return 2;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        return 4;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        return 8;
    case ArgOrLocOrFieldReduceType::Ref:
        return PTR_SIZE;
    default:
        RaiseTransformException("GetByteSizeByReduceType");
        return 0;
    }
}

ir::OpcodeEnum MethodIR::SelectLdLocOpcode(ArgOrLocOrFieldReduceType reduceType, uint32_t byteSize)
{
    switch (reduceType)
    {
    case ArgOrLocOrFieldReduceType::I1:
        return ir::OpcodeEnum::LdLocI1;
    case ArgOrLocOrFieldReduceType::U1:
        return ir::OpcodeEnum::LdLocU1;
    case ArgOrLocOrFieldReduceType::I2:
        return ir::OpcodeEnum::LdLocI2;
    case ArgOrLocOrFieldReduceType::U2:
        return ir::OpcodeEnum::LdLocU2;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        return ir::OpcodeEnum::LdLocI4;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        return ir::OpcodeEnum::LdLocI8;
    case ArgOrLocOrFieldReduceType::Ref:
        return ARCH_ARGUMENT(ir::OpcodeEnum::LdLocI4, ir::OpcodeEnum::LdLocI8);
    case ArgOrLocOrFieldReduceType::S:
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        // Fixed stack copies may include padding in the last slot.
        if (byteSize <= 8)
            return ir::OpcodeEnum::LdLocI8;
        switch (byteSize)
        {
        case 12:
        case 16:
            return ir::OpcodeEnum::LdLoc16;
        case 20:
        case 24:
            return ir::OpcodeEnum::LdLoc24;
        case 28:
        case 32:
            return ir::OpcodeEnum::LdLoc32;
        default:
            return ir::OpcodeEnum::LdLocAny;
        }
    default:
        RaiseTransformException("SelectLdLocOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectStLocOpcode(ArgOrLocOrFieldReduceType reduceType, uint32_t byteSize)
{
    switch (reduceType)
    {
    case ArgOrLocOrFieldReduceType::I1:
    case ArgOrLocOrFieldReduceType::U1:
        // Narrowing store; cannot share LdLocI1/U1 (those expand).
        return ir::OpcodeEnum::StLocI1;
    case ArgOrLocOrFieldReduceType::I2:
    case ArgOrLocOrFieldReduceType::U2:
        return ir::OpcodeEnum::StLocI2;
    default:
        // Full-slot / multi-slot bitwise move: identical to LdLoc* handlers
        // (Community LdlocVarVar). Emit LdLoc so ld/st share one jump-table case.
        return SelectLdLocOpcode(reduceType, byteSize);
    }
}

#define SELECT_BY_TYPE4(i4, i8, r4, r8)                               \
    switch (dataType)                                                 \
    {                                                                 \
    case EvalStackReduceDataType::I4:                                 \
        return ir::OpcodeEnum::i4;                                    \
    case EvalStackReduceDataType::I8:                                 \
        return ir::OpcodeEnum::i8;                                    \
    case EvalStackReduceDataType::R4:                                 \
        return ir::OpcodeEnum::r4;                                    \
    case EvalStackReduceDataType::R8:                                 \
        return ir::OpcodeEnum::r8;                                    \
    case EvalStackReduceDataType::RefOrPtr:                           \
        return ARCH_ARGUMENT(ir::OpcodeEnum::i4, ir::OpcodeEnum::i8); \
    default:                                                          \
        RaiseTransformException("SelectByType4");                     \
        return ir::OpcodeEnum::Nop;                                   \
    }

ir::OpcodeEnum MethodIR::SelectBinArithOpcode(BinArithOpKind kind, EvalStackReduceDataType dataType)
{
    switch (kind)
    {
    case BinArithOpKind::Add:
        SELECT_BY_TYPE4(AddI4, AddI8, AddR4, AddR8);
    case BinArithOpKind::Sub:
        SELECT_BY_TYPE4(SubI4, SubI8, SubR4, SubR8);
    case BinArithOpKind::Mul:
        SELECT_BY_TYPE4(MulI4, MulI8, MulR4, MulR8);
    case BinArithOpKind::Div:
        SELECT_BY_TYPE4(DivI4, DivI8, DivR4, DivR8);
    case BinArithOpKind::DivUn:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::DivUnI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::DivUnI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::DivUnI4, ir::OpcodeEnum::DivUnI8);
        default:
            RaiseTransformException("SelectBinArithOpcode DivUn");
            return ir::OpcodeEnum::Nop;
        }
    case BinArithOpKind::Rem:
        SELECT_BY_TYPE4(RemI4, RemI8, RemR4, RemR8);
    case BinArithOpKind::RemUn:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::RemUnI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::RemUnI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::RemUnI4, ir::OpcodeEnum::RemUnI8);
        default:
            RaiseTransformException("SelectBinArithOpcode RemUn");
            return ir::OpcodeEnum::Nop;
        }
    case BinArithOpKind::AddOvf:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::AddOvfI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::AddOvfI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::AddOvfI4, ir::OpcodeEnum::AddOvfI8);
        default:
            RaiseTransformException("SelectBinArithOpcode AddOvf");
            return ir::OpcodeEnum::Nop;
        }
    case BinArithOpKind::AddOvfUn:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::AddOvfUnI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::AddOvfUnI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::AddOvfUnI4, ir::OpcodeEnum::AddOvfUnI8);
        default:
            RaiseTransformException("SelectBinArithOpcode AddOvfUn");
            return ir::OpcodeEnum::Nop;
        }
    case BinArithOpKind::SubOvf:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::SubOvfI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::SubOvfI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::SubOvfI4, ir::OpcodeEnum::SubOvfI8);
        default:
            RaiseTransformException("SelectBinArithOpcode SubOvf");
            return ir::OpcodeEnum::Nop;
        }
    case BinArithOpKind::SubOvfUn:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::SubOvfUnI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::SubOvfUnI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::SubOvfUnI4, ir::OpcodeEnum::SubOvfUnI8);
        default:
            RaiseTransformException("SelectBinArithOpcode SubOvfUn");
            return ir::OpcodeEnum::Nop;
        }
    case BinArithOpKind::MulOvf:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::MulOvfI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::MulOvfI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::MulOvfI4, ir::OpcodeEnum::MulOvfI8);
        default:
            RaiseTransformException("SelectBinArithOpcode MulOvf");
            return ir::OpcodeEnum::Nop;
        }
    case BinArithOpKind::MulOvfUn:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::MulOvfUnI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::MulOvfUnI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::MulOvfUnI4, ir::OpcodeEnum::MulOvfUnI8);
        default:
            RaiseTransformException("SelectBinArithOpcode MulOvfUn");
            return ir::OpcodeEnum::Nop;
        }
    default:
        RaiseTransformException("SelectBinArithOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectBinBitOpcode(BinBitOpKind kind, EvalStackReduceDataType dataType)
{
    switch (kind)
    {
    case BinBitOpKind::And:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::AndI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::AndI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::AndI4, ir::OpcodeEnum::AndI8);
        default:
            RaiseTransformException("SelectBinBitOpcode And");
            return ir::OpcodeEnum::Nop;
        }
    case BinBitOpKind::Or:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::OrI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::OrI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::OrI4, ir::OpcodeEnum::OrI8);
        default:
            RaiseTransformException("SelectBinBitOpcode Or");
            return ir::OpcodeEnum::Nop;
        }
    case BinBitOpKind::Xor:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::XorI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::XorI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::XorI4, ir::OpcodeEnum::XorI8);
        default:
            RaiseTransformException("SelectBinBitOpcode Xor");
            return ir::OpcodeEnum::Nop;
        }
    default:
        RaiseTransformException("SelectBinBitOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectBitShiftOpcode(BitShiftOpKind kind, EvalStackReduceDataType dataType)
{
    switch (kind)
    {
    case BitShiftOpKind::Shl:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::ShlI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::ShlI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::ShlI4, ir::OpcodeEnum::ShlI8);
        default:
            RaiseTransformException("SelectBitShiftOpcode Shl");
            return ir::OpcodeEnum::Nop;
        }
    case BitShiftOpKind::Shr:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::ShrI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::ShrI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::ShrI4, ir::OpcodeEnum::ShrI8);
        default:
            RaiseTransformException("SelectBitShiftOpcode Shr");
            return ir::OpcodeEnum::Nop;
        }
    case BitShiftOpKind::ShrUn:
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
            return ir::OpcodeEnum::ShrUnI4;
        case EvalStackReduceDataType::I8:
            return ir::OpcodeEnum::ShrUnI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::ShrUnI4, ir::OpcodeEnum::ShrUnI8);
        default:
            RaiseTransformException("SelectBitShiftOpcode ShrUn");
            return ir::OpcodeEnum::Nop;
        }
    default:
        RaiseTransformException("SelectBitShiftOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectBinCompareOpcode(BinCompareOpKind kind, EvalStackReduceDataType dataType)
{
    switch (kind)
    {
    case BinCompareOpKind::Ceq:
        SELECT_BY_TYPE4(CeqI4, CeqI8, CeqR4, CeqR8);
    case BinCompareOpKind::Cgt:
        SELECT_BY_TYPE4(CgtI4, CgtI8, CgtR4, CgtR8);
    case BinCompareOpKind::CgtUn:
        SELECT_BY_TYPE4(CgtUnI4, CgtUnI8, CgtUnR4, CgtUnR8);
    case BinCompareOpKind::Clt:
        SELECT_BY_TYPE4(CltI4, CltI8, CltR4, CltR8);
    case BinCompareOpKind::CltUn:
        SELECT_BY_TYPE4(CltUnI4, CltUnI8, CltUnR4, CltUnR8);
    default:
        RaiseTransformException("SelectBinCompareOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectCondBranchOpcode(CondBranchKind kind, EvalStackReduceDataType dataType)
{
    switch (kind)
    {
    case CondBranchKind::Beq:
        SELECT_BY_TYPE4(BeqI4, BeqI8, BeqR4, BeqR8);
    case CondBranchKind::Bge:
        SELECT_BY_TYPE4(BgeI4, BgeI8, BgeR4, BgeR8);
    case CondBranchKind::Bgt:
        SELECT_BY_TYPE4(BgtI4, BgtI8, BgtR4, BgtR8);
    case CondBranchKind::Ble:
        SELECT_BY_TYPE4(BleI4, BleI8, BleR4, BleR8);
    case CondBranchKind::Blt:
        SELECT_BY_TYPE4(BltI4, BltI8, BltR4, BltR8);
    case CondBranchKind::BneUn:
        SELECT_BY_TYPE4(BneUnI4, BneUnI8, BneUnR4, BneUnR8);
    case CondBranchKind::BgeUn:
        SELECT_BY_TYPE4(BgeUnI4, BgeUnI8, BgeUnR4, BgeUnR8);
    case CondBranchKind::BgtUn:
        SELECT_BY_TYPE4(BgtUnI4, BgtUnI8, BgtUnR4, BgtUnR8);
    case CondBranchKind::BleUn:
        SELECT_BY_TYPE4(BleUnI4, BleUnI8, BleUnR4, BleUnR8);
    case CondBranchKind::BltUn:
        SELECT_BY_TYPE4(BltUnI4, BltUnI8, BltUnR4, BltUnR8);
    default:
        RaiseTransformException("SelectCondBranchOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

static ir::OpcodeEnum SelectConvBySrc(EvalStackReduceDataType srcType, ir::OpcodeEnum opI4, ir::OpcodeEnum opI8, ir::OpcodeEnum opR4, ir::OpcodeEnum opR8)
{
    switch (srcType)
    {
    case EvalStackReduceDataType::I4:
        return opI4;
    case EvalStackReduceDataType::I8:
        return opI8;
    case EvalStackReduceDataType::R4:
        return opR4;
    case EvalStackReduceDataType::R8:
        return opR8;
    case EvalStackReduceDataType::RefOrPtr:
        return ARCH_ARGUMENT(opI4, opI8);
    default:
        MethodIR::RaiseTransformException("SelectConvBySrc");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectConvOpcode(ConvOpKind kind, EvalStackReduceDataType srcType)
{
    switch (kind)
    {
    case ConvOpKind::ConvI1:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvI1I4, ir::OpcodeEnum::ConvI1I8, ir::OpcodeEnum::ConvI1R4, ir::OpcodeEnum::ConvI1R8);
    case ConvOpKind::ConvU1:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvU1I4, ir::OpcodeEnum::ConvU1I8, ir::OpcodeEnum::ConvU1R4, ir::OpcodeEnum::ConvU1R8);
    case ConvOpKind::ConvI2:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvI2I4, ir::OpcodeEnum::ConvI2I8, ir::OpcodeEnum::ConvI2R4, ir::OpcodeEnum::ConvI2R8);
    case ConvOpKind::ConvU2:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvU2I4, ir::OpcodeEnum::ConvU2I8, ir::OpcodeEnum::ConvU2R4, ir::OpcodeEnum::ConvU2R8);
    case ConvOpKind::ConvI4:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvI4I8, ir::OpcodeEnum::ConvI4R4, ir::OpcodeEnum::ConvI4R8);
    case ConvOpKind::ConvU4:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvU4I8, ir::OpcodeEnum::ConvU4R4, ir::OpcodeEnum::ConvU4R8);
    case ConvOpKind::ConvI8:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvI8I4, ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvI8R4, ir::OpcodeEnum::ConvI8R8);
    case ConvOpKind::ConvU8:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvU8I4, ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvU8R4, ir::OpcodeEnum::ConvU8R8);
    case ConvOpKind::ConvR4:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvR4I4, ir::OpcodeEnum::ConvR4I8, ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvR4R8);
    case ConvOpKind::ConvR8:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvR8I4, ir::OpcodeEnum::ConvR8I8, ir::OpcodeEnum::ConvR8R4, ir::OpcodeEnum::Nop);
    case ConvOpKind::ConvI:
        return SelectConvBySrc(srcType, ARCH_ARGUMENT(ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvI8I4),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvI4I8, ir::OpcodeEnum::Nop), ARCH_ARGUMENT(ir::OpcodeEnum::ConvR4I4, ir::OpcodeEnum::ConvR4I8),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvR8I4, ir::OpcodeEnum::ConvR8I8));
    case ConvOpKind::ConvU:
        return SelectConvBySrc(srcType, ARCH_ARGUMENT(ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvU8I4),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvU4I8, ir::OpcodeEnum::Nop), ARCH_ARGUMENT(ir::OpcodeEnum::ConvR4I4, ir::OpcodeEnum::ConvR4I8),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvR8I4, ir::OpcodeEnum::ConvR8I8));
    case ConvOpKind::ConvOvfI1:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfI1I4, ir::OpcodeEnum::ConvOvfI1I8, ir::OpcodeEnum::ConvOvfI1R4, ir::OpcodeEnum::ConvOvfI1R8);
    case ConvOpKind::ConvOvfU1:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfU1I4, ir::OpcodeEnum::ConvOvfU1I8, ir::OpcodeEnum::ConvOvfU1R4, ir::OpcodeEnum::ConvOvfU1R8);
    case ConvOpKind::ConvOvfI2:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfI2I4, ir::OpcodeEnum::ConvOvfI2I8, ir::OpcodeEnum::ConvOvfI2R4, ir::OpcodeEnum::ConvOvfI2R8);
    case ConvOpKind::ConvOvfU2:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfU2I4, ir::OpcodeEnum::ConvOvfU2I8, ir::OpcodeEnum::ConvOvfU2R4, ir::OpcodeEnum::ConvOvfU2R8);
    case ConvOpKind::ConvOvfI4:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvOvfI4I8, ir::OpcodeEnum::ConvOvfI4R4, ir::OpcodeEnum::ConvOvfI4R8);
    case ConvOpKind::ConvOvfU4:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfU4I4, ir::OpcodeEnum::ConvOvfU4I8, ir::OpcodeEnum::ConvOvfU4R4, ir::OpcodeEnum::ConvOvfU4R8);
    case ConvOpKind::ConvOvfI8:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvI8I4, ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvOvfI8R4, ir::OpcodeEnum::ConvOvfI8R8);
    case ConvOpKind::ConvOvfU8:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfU8I4, ir::OpcodeEnum::ConvOvfU8I8, ir::OpcodeEnum::ConvOvfU8R4, ir::OpcodeEnum::ConvOvfU8R8);
    case ConvOpKind::ConvOvfI:
        return SelectConvBySrc(
            srcType, ARCH_ARGUMENT(ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvI8I4), ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfI4I8, ir::OpcodeEnum::Nop),
            ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfI4R4, ir::OpcodeEnum::ConvOvfI8R4), ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfI4R8, ir::OpcodeEnum::ConvOvfI8R8));
    case ConvOpKind::ConvOvfU:
        return SelectConvBySrc(srcType, ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfU4I4, ir::OpcodeEnum::ConvOvfU8I4),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfU4I8, ir::OpcodeEnum::ConvOvfU8I8),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfU4R4, ir::OpcodeEnum::ConvOvfU8R4),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfU4R8, ir::OpcodeEnum::ConvOvfU8R8));
    case ConvOpKind::ConvOvfI1Un:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfI1UnI4, ir::OpcodeEnum::ConvOvfI1UnI8, ir::OpcodeEnum::ConvOvfI1UnR4,
                               ir::OpcodeEnum::ConvOvfI1UnR8);
    case ConvOpKind::ConvOvfU1Un:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfU1UnI4, ir::OpcodeEnum::ConvOvfU1UnI8, ir::OpcodeEnum::ConvOvfU1UnR4,
                               ir::OpcodeEnum::ConvOvfU1UnR8);
    case ConvOpKind::ConvOvfI2Un:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfI2UnI4, ir::OpcodeEnum::ConvOvfI2UnI8, ir::OpcodeEnum::ConvOvfI2UnR4,
                               ir::OpcodeEnum::ConvOvfI2UnR8);
    case ConvOpKind::ConvOvfU2Un:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfU2UnI4, ir::OpcodeEnum::ConvOvfU2UnI8, ir::OpcodeEnum::ConvOvfU2UnR4,
                               ir::OpcodeEnum::ConvOvfU2UnR8);
    case ConvOpKind::ConvOvfI4Un:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvOvfI4UnI4, ir::OpcodeEnum::ConvOvfI4UnI8, ir::OpcodeEnum::ConvOvfI4UnR4,
                               ir::OpcodeEnum::ConvOvfI4UnR8);
    case ConvOpKind::ConvOvfU4Un:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvOvfU4UnI8, ir::OpcodeEnum::ConvOvfU4UnR4, ir::OpcodeEnum::ConvOvfU4UnR8);
    case ConvOpKind::ConvOvfI8Un:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvI8U4, ir::OpcodeEnum::ConvOvfI8UnI8, ir::OpcodeEnum::ConvOvfI8UnR4, ir::OpcodeEnum::ConvOvfI8UnR8);
    case ConvOpKind::ConvOvfU8Un:
        return SelectConvBySrc(srcType, ir::OpcodeEnum::ConvI8U4, ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvOvfU8UnR4, ir::OpcodeEnum::ConvOvfU8UnR8);
    case ConvOpKind::ConvOvfIUn:
        return SelectConvBySrc(srcType, ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfI4UnI4, ir::OpcodeEnum::ConvI8U4),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfI4UnI8, ir::OpcodeEnum::ConvOvfI8UnI8),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfI4UnR4, ir::OpcodeEnum::ConvOvfI8UnR4),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfI4UnR8, ir::OpcodeEnum::ConvOvfI8UnR8));
    case ConvOpKind::ConvOvfUUn:
        return SelectConvBySrc(srcType, ARCH_ARGUMENT(ir::OpcodeEnum::Nop, ir::OpcodeEnum::ConvI8U4),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfU4UnI8, ir::OpcodeEnum::Nop),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfU4UnR4, ir::OpcodeEnum::ConvOvfU8UnR4),
                               ARCH_ARGUMENT(ir::OpcodeEnum::ConvOvfU4UnR8, ir::OpcodeEnum::ConvOvfU8UnR8));
    default:
        RaiseTransformException("SelectConvOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectNegOpcode(EvalStackReduceDataType dataType)
{
    SELECT_BY_TYPE4(NegI4, NegI8, NegR4, NegR8);
}

ir::OpcodeEnum MethodIR::SelectNotOpcode(EvalStackReduceDataType dataType)
{
    switch (dataType)
    {
    case EvalStackReduceDataType::I4:
        return ir::OpcodeEnum::NotI4;
    case EvalStackReduceDataType::I8:
        return ir::OpcodeEnum::NotI8;
    case EvalStackReduceDataType::RefOrPtr:
        return ARCH_ARGUMENT(ir::OpcodeEnum::NotI4, ir::OpcodeEnum::NotI8);
    default:
        RaiseTransformException("SelectNotOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectCkfiniteOpcode(EvalStackReduceDataType dataType)
{
    if (dataType == EvalStackReduceDataType::R4)
        return ir::OpcodeEnum::CkfiniteR4;
    if (dataType == EvalStackReduceDataType::R8)
        return ir::OpcodeEnum::CkfiniteR8;
    RaiseTransformException("SelectCkfiniteOpcode");
    return ir::OpcodeEnum::Nop;
}

ir::OpcodeEnum MethodIR::SelectBrTrueFalseOpcode(bool isTrue, EvalStackReduceDataType dataType)
{
    if (isTrue)
    {
        switch (dataType)
        {
        case EvalStackReduceDataType::I4:
        case EvalStackReduceDataType::R4:
            return ir::OpcodeEnum::BrTrueI4;
        case EvalStackReduceDataType::I8:
        case EvalStackReduceDataType::R8:
            return ir::OpcodeEnum::BrTrueI8;
        case EvalStackReduceDataType::RefOrPtr:
            return ARCH_ARGUMENT(ir::OpcodeEnum::BrTrueI4, ir::OpcodeEnum::BrTrueI8);
        default:
            RaiseTransformException("SelectBrTrueFalseOpcode");
            return ir::OpcodeEnum::Nop;
        }
    }
    switch (dataType)
    {
    case EvalStackReduceDataType::I4:
    case EvalStackReduceDataType::R4:
        return ir::OpcodeEnum::BrFalseI4;
    case EvalStackReduceDataType::I8:
    case EvalStackReduceDataType::R8:
        return ir::OpcodeEnum::BrFalseI8;
    case EvalStackReduceDataType::RefOrPtr:
        return ARCH_ARGUMENT(ir::OpcodeEnum::BrFalseI4, ir::OpcodeEnum::BrFalseI8);
    default:
        RaiseTransformException("SelectBrTrueFalseOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectRetOpcode(ArgOrLocOrFieldReduceType reduceType, uint32_t byteSize)
{
    switch (reduceType)
    {
    case ArgOrLocOrFieldReduceType::I1:
    case ArgOrLocOrFieldReduceType::U1:
        return ir::OpcodeEnum::RetI1;
    case ArgOrLocOrFieldReduceType::I2:
    case ArgOrLocOrFieldReduceType::U2:
        return ir::OpcodeEnum::RetI2;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        return ir::OpcodeEnum::RetI4;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        return ir::OpcodeEnum::RetI8;
    case ArgOrLocOrFieldReduceType::Ref:
        return ARCH_ARGUMENT(ir::OpcodeEnum::RetI4, ir::OpcodeEnum::RetI8);
    case ArgOrLocOrFieldReduceType::S:
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        switch (byteSize)
        {
        case 1:
            return ir::OpcodeEnum::RetI1;
        case 2:
            return ir::OpcodeEnum::RetI2;
        case 4:
            return ir::OpcodeEnum::RetI4;
        case 8:
            return ir::OpcodeEnum::RetI8;
        case 12:
            return ir::OpcodeEnum::Ret12;
        case 16:
            return ir::OpcodeEnum::Ret16;
        case 20:
            return ir::OpcodeEnum::Ret20;
        case 24:
            return ir::OpcodeEnum::Ret24;
        case 28:
            return ir::OpcodeEnum::Ret28;
        case 32:
            return ir::OpcodeEnum::Ret32;
        default:
            return ir::OpcodeEnum::RetAny;
        }
    default:
        RaiseTransformException("SelectRetOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectLdIndOpcode(LdIndKind kind, bool unaligned)
{
    switch (kind)
    {
    case LdIndKind::I1:
        return ir::OpcodeEnum::LdIndI1;
    case LdIndKind::U1:
        return ir::OpcodeEnum::LdIndU1;
    case LdIndKind::I2:
        return unaligned ? ir::OpcodeEnum::LdIndI2Unaligned : ir::OpcodeEnum::LdIndI2;
    case LdIndKind::U2:
        return unaligned ? ir::OpcodeEnum::LdIndU2Unaligned : ir::OpcodeEnum::LdIndU2;
    case LdIndKind::I4:
    case LdIndKind::R4:
        return unaligned ? ir::OpcodeEnum::LdIndI4Unaligned : ir::OpcodeEnum::LdIndI4;
    case LdIndKind::I8:
    case LdIndKind::R8:
        return unaligned ? ir::OpcodeEnum::LdIndI8Unaligned : ir::OpcodeEnum::LdIndI8;
    case LdIndKind::Ref:
        return unaligned ? ARCH_ARGUMENT(ir::OpcodeEnum::LdIndI4Unaligned, ir::OpcodeEnum::LdIndI8Unaligned)
                         : ARCH_ARGUMENT(ir::OpcodeEnum::LdIndI4, ir::OpcodeEnum::LdIndI8);
    default:
        RaiseTransformException("SelectLdIndOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectStIndOpcode(StIndKind kind, bool unaligned)
{
    switch (kind)
    {
    case StIndKind::I1:
        return ir::OpcodeEnum::StIndI1;
    case StIndKind::I2:
        return unaligned ? ir::OpcodeEnum::StIndI2Unaligned : ir::OpcodeEnum::StIndI2;
    case StIndKind::I4:
    case StIndKind::R4:
        return unaligned ? ir::OpcodeEnum::StIndI4Unaligned : ir::OpcodeEnum::StIndI4;
    case StIndKind::I8:
    case StIndKind::R8:
        return unaligned ? ir::OpcodeEnum::StIndI8Unaligned : ir::OpcodeEnum::StIndI8;
    case StIndKind::I:
        return unaligned ? ARCH_ARGUMENT(ir::OpcodeEnum::StIndI4Unaligned, ir::OpcodeEnum::StIndI8Unaligned)
                         : ARCH_ARGUMENT(ir::OpcodeEnum::StIndI4, ir::OpcodeEnum::StIndI8);
    case StIndKind::Ref:
        return ir::OpcodeEnum::StIndRef;
    default:
        RaiseTransformException("SelectStIndOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

// Native indexes use I4 handlers on 32-bit targets and explicit int64-index
// handlers on 64-bit targets. I4 operands always keep their existing handlers.
static ir::OpcodeEnum SelectArrayIndexOpcode(ir::OpcodeEnum opcode, EvalStackReduceDataType indexType)
{
    if (!HYBRIDCLR_ARCH_64 || indexType != EvalStackReduceDataType::RefOrPtr)
        return opcode;
    switch (opcode)
    {
    case ir::OpcodeEnum::LdelemAny:
        return ir::OpcodeEnum::LdelemAnyIndexI8;
    case ir::OpcodeEnum::LdelemI1:
        return ir::OpcodeEnum::LdelemI1IndexI8;
    case ir::OpcodeEnum::LdelemI2:
        return ir::OpcodeEnum::LdelemI2IndexI8;
    case ir::OpcodeEnum::LdelemI4:
        return ir::OpcodeEnum::LdelemI4IndexI8;
    case ir::OpcodeEnum::LdelemI8:
        return ir::OpcodeEnum::LdelemI8IndexI8;
    case ir::OpcodeEnum::LdelemR4:
        return ir::OpcodeEnum::LdelemR4IndexI8;
    case ir::OpcodeEnum::LdelemR8:
        return ir::OpcodeEnum::LdelemR8IndexI8;
    case ir::OpcodeEnum::LdelemRef:
        return ir::OpcodeEnum::LdelemRefIndexI8;
    case ir::OpcodeEnum::LdelemRefWithCheck:
        return ir::OpcodeEnum::LdelemRefWithCheckIndexI8;
    case ir::OpcodeEnum::LdelemU1:
        return ir::OpcodeEnum::LdelemU1IndexI8;
    case ir::OpcodeEnum::LdelemU2:
        return ir::OpcodeEnum::LdelemU2IndexI8;
    case ir::OpcodeEnum::Ldelema:
        return ir::OpcodeEnum::LdelemaIndexI8;
    case ir::OpcodeEnum::LdelemaReadOnly:
        return ir::OpcodeEnum::LdelemaReadOnlyIndexI8;
    case ir::OpcodeEnum::StelemAny:
        return ir::OpcodeEnum::StelemAnyIndexI8;
    case ir::OpcodeEnum::StelemAnyRef:
        return ir::OpcodeEnum::StelemAnyRefIndexI8;
    case ir::OpcodeEnum::StelemI1:
        return ir::OpcodeEnum::StelemI1IndexI8;
    case ir::OpcodeEnum::StelemI2:
        return ir::OpcodeEnum::StelemI2IndexI8;
    case ir::OpcodeEnum::StelemI4:
        return ir::OpcodeEnum::StelemI4IndexI8;
    case ir::OpcodeEnum::StelemI8:
        return ir::OpcodeEnum::StelemI8IndexI8;
    case ir::OpcodeEnum::StelemR4:
        return ir::OpcodeEnum::StelemR4IndexI8;
    case ir::OpcodeEnum::StelemR8:
        return ir::OpcodeEnum::StelemR8IndexI8;
    case ir::OpcodeEnum::StelemRef:
        return ir::OpcodeEnum::StelemRefIndexI8;
    case ir::OpcodeEnum::StelemRefWithCheck:
        return ir::OpcodeEnum::StelemRefWithCheckIndexI8;
    default:
        IL2CPP_ASSERT(false && "unexpected array opcode");
        return opcode;
    }
}

ir::OpcodeEnum MethodIR::SelectLdElemOpcode(LdElemKind kind)
{
    switch (kind)
    {
    case LdElemKind::I1:
        return ir::OpcodeEnum::LdelemI1;
    case LdElemKind::U1:
        return ir::OpcodeEnum::LdelemU1;
    case LdElemKind::I2:
        return ir::OpcodeEnum::LdelemI2;
    case LdElemKind::U2:
        return ir::OpcodeEnum::LdelemU2;
    case LdElemKind::I4:
        return ir::OpcodeEnum::LdelemI4;
    case LdElemKind::I8:
        return ir::OpcodeEnum::LdelemI8;
    case LdElemKind::I:
        return ARCH_ARGUMENT(ir::OpcodeEnum::LdelemI4, ir::OpcodeEnum::LdelemI8);
    case LdElemKind::R4:
        return ir::OpcodeEnum::LdelemR4;
    case LdElemKind::R8:
        return ir::OpcodeEnum::LdelemR8;
    case LdElemKind::Ref:
        return ir::OpcodeEnum::LdelemRef;
    default:
        RaiseTransformException("SelectLdElemOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

ir::OpcodeEnum MethodIR::SelectStElemOpcode(StElemKind kind)
{
    switch (kind)
    {
    case StElemKind::I1:
        return ir::OpcodeEnum::StelemI1;
    case StElemKind::I2:
        return ir::OpcodeEnum::StelemI2;
    case StElemKind::I4:
        return ir::OpcodeEnum::StelemI4;
    case StElemKind::I8:
        return ir::OpcodeEnum::StelemI8;
    case StElemKind::I:
        return ARCH_ARGUMENT(ir::OpcodeEnum::StelemI4, ir::OpcodeEnum::StelemI8);
    case StElemKind::R4:
        return ir::OpcodeEnum::StelemR4;
    case StElemKind::R8:
        return ir::OpcodeEnum::StelemR8;
    case StElemKind::Ref:
        return ir::OpcodeEnum::StelemRef;
    default:
        RaiseTransformException("SelectStElemOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

void MethodIR::EmitLdLoc(const EvalStackVariable* src, EvalStackVariable* dst)
{
    if (src->evalStackOffset == dst->evalStackOffset)
        return;
    ir::OpcodeEnum op = SelectLdLocOpcode(src->originalReduceType, src->byteSize);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, op == ir::OpcodeEnum::LdLocAny ? 3 : 2);
    BindVariableToInstArgData(inst->GetSrc(), src);
    BindVariableToInstArgData(inst->GetDst(), dst);
    if (op == ir::OpcodeEnum::LdLocAny)
        inst->GetArg(2).SetU32(src->byteSize);
}

void MethodIR::EmitStLoc(const EvalStackVariable* src, const EvalStackVariable* dst)
{
    if (src->evalStackOffset == dst->evalStackOffset)
        return;
    ir::OpcodeEnum op = SelectStLocOpcode(dst->originalReduceType, dst->byteSize);
    // Bitwise stores emit LdLoc*; only LdLocAny / legacy StLocAny need the size arg.
    const bool hasSize = op == ir::OpcodeEnum::LdLocAny || op == ir::OpcodeEnum::StLocAny;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, hasSize ? 3 : 2);
    BindVariableToInstArgData(inst->GetSrc(), src);
    BindVariableToInstArgData(inst->GetDst(), dst);
    if (hasSize)
        inst->GetArg(2).SetU32(dst->byteSize);
}

void MethodIR::EmitLdLoca(const EvalStackVariable* src, EvalStackVariable* dst)
{
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LdLoca, 2);
    BindVariableToInstArgData(inst->GetSrc(), src);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddLdArg(size_t argIdx)
{
    if (argIdx >= _args.size())
        RaiseTransformException("AddLdArg out of range");
    EvalStackVariable* argVar = _args[argIdx];
    EvalStackVariable* dst = PushVarToEvalStack(argVar);
    EmitLdLoc(argVar, dst);
}

void MethodIR::AddStArg(size_t argIdx)
{
    if (argIdx >= _args.size())
        RaiseTransformException("AddStArg out of range");
    EvalStackVariable* argVar = _args[argIdx];
    EvalStackVariable* src = PopEvalStack();
    EmitStLoc(src, argVar);
}

void MethodIR::AddLdArga(size_t argIdx)
{
    if (argIdx >= _args.size())
        RaiseTransformException("AddLdArga out of range");
    EvalStackVariable* argVar = _args[argIdx];
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    EmitLdLoca(argVar, dst);
}

void MethodIR::AddLdLoc(size_t localIdx)
{
    if (localIdx >= _locals.size())
        RaiseTransformException("AddLdLoc out of range");
    EvalStackVariable* localVar = _locals[localIdx];
    EvalStackVariable* dst = PushVarToEvalStack(localVar);
    EmitLdLoc(localVar, dst);
}

void MethodIR::AddStLoc(size_t localIdx)
{
    if (localIdx >= _locals.size())
        RaiseTransformException("AddStLoc out of range");
    EvalStackVariable* localVar = _locals[localIdx];
    EvalStackVariable* src = PopEvalStack();
    EmitStLoc(src, localVar);
}

void MethodIR::AddLdLoca(size_t localIdx)
{
    if (localIdx >= _locals.size())
        RaiseTransformException("AddLdLoca out of range");
    EvalStackVariable* localVar = _locals[localIdx];
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    EmitLdLoca(localVar, dst);
}

void MethodIR::AddLdNull()
{
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LdNull, 2);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddLdcI4(int32_t value)
{
    EvalStackVariable* dst = PushI4ToEvalStack();
    ir::OpcodeEnum op;
    if (value >= INT8_MIN && value <= INT8_MAX)
        op = ir::OpcodeEnum::LdcI4I1;
    else if (value >= INT16_MIN && value <= INT16_MAX)
        op = ir::OpcodeEnum::LdcI4I2;
    else
        op = ir::OpcodeEnum::LdcI4I4;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    inst->GetSrc().SetI32(value);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddLdcI8(int64_t value)
{
    EvalStackVariable* dst = PushPrimitiveToEvalStack(EvalStackReduceDataType::I8);
    ir::OpcodeEnum op;
    if (value >= INT8_MIN && value <= INT8_MAX)
        op = ir::OpcodeEnum::LdcI8I1;
    else if (value >= INT16_MIN && value <= INT16_MAX)
        op = ir::OpcodeEnum::LdcI8I2;
    else if (value >= INT32_MIN && value <= INT32_MAX)
        op = ir::OpcodeEnum::LdcI8I4;
    else
        op = ir::OpcodeEnum::LdcI8I8;
    if (op == ir::OpcodeEnum::LdcI8I8)
    {
        uint64_t bits = (uint64_t)value;
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
        inst->GetArg(0).SetU32((uint32_t)bits);
        inst->GetArg(1).SetU32((uint32_t)(bits >> 32));
        BindVariableToInstArgData(inst->GetArg(2), dst);
        return;
    }
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    inst->GetSrc().SetI64(value);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddLdcR4(float value)
{
    EvalStackVariable* dst = PushPrimitiveToEvalStack(EvalStackReduceDataType::R4);
    int32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LdcI4I4, 2);
    inst->GetSrc().SetI32(bits);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddLdcR8(double value)
{
    EvalStackVariable* dst = PushPrimitiveToEvalStack(EvalStackReduceDataType::R8);
    uint64_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LdcI8I8, 3);
    inst->GetArg(0).SetU32((uint32_t)bits);
    inst->GetArg(1).SetU32((uint32_t)(bits >> 32));
    BindVariableToInstArgData(inst->GetArg(2), dst);
}

void MethodIR::AddDup()
{
    EvalStackVariable* src = GetTopVar();
    EvalStackVariable* dst = PushVarToEvalStack(src);
    EmitLdLoc(src, dst);
}

void MethodIR::AddRet()
{
    if (!_isVoidReturn)
    {
        EvalStackVariable* src = PopEvalStack();
        ir::OpcodeEnum op = SelectRetOpcode(_retVar->originalReduceType, _retVar->byteSize);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, op == ir::OpcodeEnum::RetAny ? 2 : 1);
        BindVariableToInstArgData(inst->GetSrc(), src);
        if (op == ir::OpcodeEnum::RetAny)
            inst->GetArg(1).SetU32(_retVar->byteSize);
    }
    else
    {
        CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::RetVoid, 0);
    }
}

void MethodIR::AddBr(uint32_t nextOffset, int32_t targetOffset)
{
    if (targetOffset == 0)
        return;
    uint32_t targetIlOffset = (uint32_t)((int32_t)nextOffset + targetOffset);
    BasicBlock* targetBB = GetBranchTargetBB(targetIlOffset);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Br, 1);
    inst->GetArg(0).SetPtr(targetBB);
    SetupTargetBranchEvalStack(targetBB);
}

bool MethodIR::NeedsClassCctor(const Il2CppClass* klass)
{
#if defined(IL2CPP_SLIM_CLASS) && IL2CPP_SLIM_CLASS
    return !klass->cctor_finished_or_no_cctor;
#else
    // Successful ClassInit publishes its effects before setting the flag.
    return utils::AtomicUtil::LoadAcquire(&klass->cctor_finished_or_no_cctor) == 0;
#endif
}

void MethodIR::AddBrTrueOrFalse(uint32_t nextOffset, int32_t targetOffset, bool isTrue)
{
    EvalStackVariable* condVar = PopEvalStack();
    if (targetOffset == 0)
        return;
    uint32_t targetIlOffset = (uint32_t)((int32_t)nextOffset + targetOffset);
    BasicBlock* targetBB = GetBranchTargetBB(targetIlOffset);
    ir::OpcodeEnum op = SelectBrTrueFalseOpcode(isTrue, condVar->reduceType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    BindVariableToInstArgData(inst->GetSrc(), condVar);
    inst->GetArg(1).SetPtr(targetBB);
    SetupNextAndTargetBranchEvalStack(targetBB);
}

void MethodIR::AddConditionBranch(uint32_t nextOffset, int32_t targetOffset, CondBranchKind kind)
{
    EvalStackVariable* rightVar = PopEvalStack();
    EvalStackVariable* leftVar = PopEvalStack();
    if (targetOffset == 0)
        return;
    if (leftVar->reduceType != rightVar->reduceType)
        RaiseTransformException("condition branch type mismatch");
    uint32_t targetIlOffset = (uint32_t)((int32_t)nextOffset + targetOffset);
    BasicBlock* targetBB = GetBranchTargetBB(targetIlOffset);
    ir::OpcodeEnum op = SelectCondBranchOpcode(kind, leftVar->reduceType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
    BindVariableToInstArgData(inst->GetArg(0), leftVar);
    BindVariableToInstArgData(inst->GetArg(1), rightVar);
    inst->GetArg(2).SetPtr(targetBB);
    SetupNextAndTargetBranchEvalStack(targetBB);
}

void MethodIR::AddSwitch(uint32_t nextOffset, const void* caseTargets, size_t count)
{
    EvalStackVariable* keyVar = PopEvalStack();
    if (keyVar->reduceType != EvalStackReduceDataType::I4)
        RaiseTransformException("switch key must be I4");

    bool anyNotZero = false;
    for (size_t i = 0; i < count; ++i)
    {
        int32_t rel = utils::ByteOrder::GetI4LittleEndian((const byte*)caseTargets + i * 4);
        if (rel != 0)
            anyNotZero = true;
    }
    if (!anyNotZero)
        return;

    BasicBlock** targets = _pool.NewNAny<BasicBlock*>(count);
    for (size_t i = 0; i < count; ++i)
    {
        int32_t rel = utils::ByteOrder::GetI4LittleEndian((const byte*)caseTargets + i * 4);
        uint32_t targetIlOffset = (uint32_t)((int32_t)nextOffset + rel);
        BasicBlock* targetBB = GetBranchTargetBB(targetIlOffset);
        targets[i] = targetBB;
        SetupTargetBranchEvalStack(targetBB);
    }
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Switch, 3);
    BindVariableToInstArgData(inst->GetArg(0), keyVar);
    TargetsInfo* targetsInfo = _pool.NewAny<TargetsInfo>();
    targetsInfo->targets = targets;
    targetsInfo->count = count;
    inst->GetArg(1).SetTargets(targetsInfo);
    if (_curBlock->nextBlock)
        SetupTargetBranchEvalStack(_curBlock->nextBlock);
}

void MethodIR::AddLdInd(LdIndKind kind)
{
    InsertMemoryBarrier();
    EvalStackVariable* src = PopEvalStack();
    bool unaligned = ((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::Unaligned) != 0;
    ir::OpcodeEnum op = SelectLdIndOpcode(kind, unaligned);
    EvalStackReduceDataType dataType;
    switch (kind)
    {
    case LdIndKind::I1:
    case LdIndKind::U1:
    case LdIndKind::I2:
    case LdIndKind::U2:
    case LdIndKind::I4:
        dataType = EvalStackReduceDataType::I4;
        break;
    case LdIndKind::I8:
        dataType = EvalStackReduceDataType::I8;
        break;
    case LdIndKind::R4:
        dataType = EvalStackReduceDataType::R4;
        break;
    case LdIndKind::R8:
        dataType = EvalStackReduceDataType::R8;
        break;
    case LdIndKind::Ref:
        dataType = EvalStackReduceDataType::RefOrPtr;
        break;
    default:
        RaiseTransformException("AddLdInd");
        return;
    }
    EvalStackVariable* dst = PushPrimitiveToEvalStack(dataType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    BindVariableToInstArgData(inst->GetSrc(), src);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddStInd(StIndKind kind)
{
    InsertMemoryBarrier();
    EvalStackVariable* value = PopEvalStack();
    EvalStackVariable* addr = PopEvalStack();
    bool unaligned = ((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::Unaligned) != 0;
    ir::OpcodeEnum op = SelectStIndOpcode(kind, unaligned);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    BindVariableToInstArgData(inst->GetSrc(), value);
    BindVariableToInstArgData(inst->GetDst(), addr);
}

EvalStackReduceDataType MethodIR::CalcBinArithResultType(EvalStackReduceDataType left, EvalStackReduceDataType right)
{
    switch (left)
    {
    case EvalStackReduceDataType::I4:
        switch (right)
        {
        case EvalStackReduceDataType::I4:
            return EvalStackReduceDataType::I4;
        case EvalStackReduceDataType::I8:
            return EvalStackReduceDataType::I8;
        case EvalStackReduceDataType::RefOrPtr:
            return EvalStackReduceDataType::RefOrPtr;
        default:
            break;
        }
        break;
    case EvalStackReduceDataType::I8:
        switch (right)
        {
        case EvalStackReduceDataType::I4:
        case EvalStackReduceDataType::I8:
        case EvalStackReduceDataType::RefOrPtr:
            return EvalStackReduceDataType::I8;
        default:
            break;
        }
        break;
    case EvalStackReduceDataType::R4:
        switch (right)
        {
        case EvalStackReduceDataType::R4:
            return EvalStackReduceDataType::R4;
        case EvalStackReduceDataType::R8:
            return EvalStackReduceDataType::R8;
        default:
            break;
        }
        break;
    case EvalStackReduceDataType::R8:
        switch (right)
        {
        case EvalStackReduceDataType::R4:
        case EvalStackReduceDataType::R8:
            return EvalStackReduceDataType::R8;
        default:
            break;
        }
        break;
    case EvalStackReduceDataType::RefOrPtr:
        switch (right)
        {
        case EvalStackReduceDataType::I4:
        case EvalStackReduceDataType::RefOrPtr:
            return EvalStackReduceDataType::RefOrPtr;
        case EvalStackReduceDataType::I8:
            return EvalStackReduceDataType::I8;
        default:
            break;
        }
        break;
    default:
        break;
    }
    RaiseTransformException("CalcBinArithResultType");
    return EvalStackReduceDataType::I4;
}

uint32_t MethodIR::CalcArithOpEvalDataSizeByDataType(EvalStackReduceDataType dataType)
{
    switch (dataType)
    {
    case EvalStackReduceDataType::I4:
        return 1;
    case EvalStackReduceDataType::I8:
        return 3;
    case EvalStackReduceDataType::RefOrPtr:
        return 2;
    default:
        RaiseTransformException("CalcArithOpEvalDataSizeByDataType");
        return 0;
    }
}

void MethodIR::InsertConvFromTo(EvalStackVariable* fromVar, EvalStackVariable* toVar)
{
    ConvOpKind kind;
    switch (toVar->reduceType)
    {
    case EvalStackReduceDataType::I4:
        kind = ConvOpKind::ConvI4;
        break;
    case EvalStackReduceDataType::I8:
        kind = ConvOpKind::ConvI8;
        break;
    case EvalStackReduceDataType::RefOrPtr:
        kind = ConvOpKind::ConvI;
        break;
    default:
        RaiseTransformException("InsertConvFromTo");
        return;
    }
    ir::OpcodeEnum op = SelectConvOpcode(kind, fromVar->reduceType);
    if (op == ir::OpcodeEnum::Nop)
        return;
    EvalStackVariable* converted = CreateVariableAtOffset(toVar->reduceType, toVar->originalReduceType, toVar->byteSize, fromVar->evalStackOffset);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    BindVariableToInstArgData(inst->GetSrc(), fromVar);
    BindVariableToInstArgData(inst->GetDst(), converted);
}

void MethodIR::InsertConvForBinArithOp(EvalStackVariable* left, EvalStackVariable* right)
{
    uint32_t leftSize = CalcArithOpEvalDataSizeByDataType(left->reduceType);
    uint32_t rightSize = CalcArithOpEvalDataSizeByDataType(right->reduceType);
    if (leftSize == rightSize)
        return;
    if (leftSize < rightSize)
        InsertConvFromTo(left, right);
    else
        InsertConvFromTo(right, left);
}

void MethodIR::AddBinArithOp(BinArithOpKind kind)
{
    EvalStackVariable* right = PopEvalStack();
    EvalStackVariable* left = PopEvalStack();
    if (left->reduceType != right->reduceType)
        InsertConvForBinArithOp(left, right);
    EvalStackReduceDataType resultType = CalcBinArithResultType(left->reduceType, right->reduceType);
    // Match old Add_binop: after widening conv, select opcode by the wider result type.
    ir::OpcodeEnum op = SelectBinArithOpcode(kind, resultType);
    EvalStackVariable* dst = PushPrimitiveToEvalStack(resultType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
    BindVariableToInstArgData(inst->GetBinOpArgLeft(), left);
    BindVariableToInstArgData(inst->GetBinOpArgRight(), right);
    BindVariableToInstArgData(inst->GetBinOpResult(), dst);
}

EvalStackReduceDataType MethodIR::CalcBitOpResultType(EvalStackReduceDataType left, EvalStackReduceDataType right)
{
    switch (left)
    {
    case EvalStackReduceDataType::I4:
        switch (right)
        {
        case EvalStackReduceDataType::I4:
            return EvalStackReduceDataType::I4;
        case EvalStackReduceDataType::I8:
            return EvalStackReduceDataType::I8;
        case EvalStackReduceDataType::RefOrPtr:
            return EvalStackReduceDataType::RefOrPtr;
        default:
            break;
        }
        break;
    case EvalStackReduceDataType::I8:
        switch (right)
        {
        case EvalStackReduceDataType::I4:
        case EvalStackReduceDataType::I8:
        case EvalStackReduceDataType::RefOrPtr:
            return EvalStackReduceDataType::I8;
        default:
            break;
        }
        break;
    case EvalStackReduceDataType::RefOrPtr:
        switch (right)
        {
        case EvalStackReduceDataType::I4:
        case EvalStackReduceDataType::RefOrPtr:
            return EvalStackReduceDataType::RefOrPtr;
        case EvalStackReduceDataType::I8:
            return EvalStackReduceDataType::I8;
        default:
            break;
        }
        break;
    default:
        break;
    }
    RaiseTransformException("CalcBitOpResultType");
    return EvalStackReduceDataType::I4;
}

void MethodIR::AddBinBitOp(BinBitOpKind kind)
{
    EvalStackVariable* right = PopEvalStack();
    EvalStackVariable* left = PopEvalStack();
    // Match old Add_binop (used by and/or/xor): widen mixed I4/I8 then select by result type.
    if (left->reduceType != right->reduceType)
        InsertConvForBinArithOp(left, right);
    EvalStackReduceDataType resultType = CalcBitOpResultType(left->reduceType, right->reduceType);
    ir::OpcodeEnum op = SelectBinBitOpcode(kind, resultType);
    EvalStackVariable* dst = PushPrimitiveToEvalStack(resultType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
    BindVariableToInstArgData(inst->GetBinOpArgLeft(), left);
    BindVariableToInstArgData(inst->GetBinOpArgRight(), right);
    BindVariableToInstArgData(inst->GetBinOpResult(), dst);
}

void MethodIR::AddBitShiftOp(BitShiftOpKind kind)
{
    EvalStackVariable* shiftAmount = PopEvalStack();
    EvalStackVariable* value = PopEvalStack();
    if (value->IsNotI32AndI64AndNativeInt())
        RaiseTransformException("AddBitShiftOp value type");
    if (shiftAmount->IsNotI32AndNativeInt())
        RaiseTransformException("AddBitShiftOp shift type");
    ir::OpcodeEnum op = SelectBitShiftOpcode(kind, value->reduceType);
    EvalStackVariable* dst = PushPrimitiveToEvalStack(value->reduceType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
    BindVariableToInstArgData(inst->GetBinOpArgLeft(), value);
    BindVariableToInstArgData(inst->GetBinOpArgRight(), shiftAmount);
    BindVariableToInstArgData(inst->GetBinOpResult(), dst);
}

void MethodIR::AddNeg()
{
    EvalStackVariable* src = PopEvalStack();
    if (!src->IsPrimitive())
        RaiseTransformException("AddNeg");
    ir::OpcodeEnum op = SelectNegOpcode(src->reduceType);
    EvalStackVariable* dst = PushPrimitiveToEvalStack(src->reduceType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    BindVariableToInstArgData(inst->GetSrc(), src);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddNot()
{
    EvalStackVariable* src = PopEvalStack();
    if (src->IsNotI32AndI64AndNativeInt())
        RaiseTransformException("AddNot");
    ir::OpcodeEnum op = SelectNotOpcode(src->reduceType);
    EvalStackVariable* dst = PushPrimitiveToEvalStack(src->reduceType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    BindVariableToInstArgData(inst->GetSrc(), src);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddBinCompareOp(BinCompareOpKind kind)
{
    EvalStackVariable* right = PopEvalStack();
    EvalStackVariable* left = PopEvalStack();
    if (left->reduceType != right->reduceType)
        RaiseTransformException("AddBinCompareOp type mismatch");
    if (!left->IsPrimitive())
        RaiseTransformException("AddBinCompareOp not primitive");
    ir::OpcodeEnum op = SelectBinCompareOpcode(kind, left->reduceType);
    EvalStackVariable* dst = PushI4ToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
    BindVariableToInstArgData(inst->GetBinOpArgLeft(), left);
    BindVariableToInstArgData(inst->GetBinOpArgRight(), right);
    BindVariableToInstArgData(inst->GetBinOpResult(), dst);
}

void MethodIR::AddConv(ConvOpKind kind, EvalStackReduceDataType dataType)
{
    EvalStackVariable* src = PopEvalStack();
    if (src->reduceType == dataType)
    {
        switch (kind)
        {
        case ConvOpKind::ConvI4:
        case ConvOpKind::ConvU4:
        case ConvOpKind::ConvI8:
        case ConvOpKind::ConvU8:
        case ConvOpKind::ConvR4:
        case ConvOpKind::ConvR8:
        case ConvOpKind::ConvI:
        case ConvOpKind::ConvU:
        case ConvOpKind::ConvOvfI4:
        case ConvOpKind::ConvOvfI8:
        case ConvOpKind::ConvOvfI:
            InternalPushEvalStackVarAndUpdateMax(src);
            return;
        default:
            break;
        }
    }
    if (!src->IsPrimitive())
        RaiseTransformException("AddConv not primitive");
    ir::OpcodeEnum op = SelectConvOpcode(kind, src->reduceType);
    EvalStackVariable* dst = PushPrimitiveToEvalStack(dataType);
    if (op == ir::OpcodeEnum::Nop)
    {
        // identity convert: still need dst on stack; copy via ldloc
        EmitLdLoc(src, dst);
        return;
    }
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    BindVariableToInstArgData(inst->GetSrc(), src);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddCkfinite()
{
    EvalStackVariable* val = GetTopVar();
    if (!val->IsF32OrF64())
        RaiseTransformException("AddCkfinite");
    ir::OpcodeEnum op = SelectCkfiniteOpcode(val->reduceType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 1);
    BindVariableToInstArgData(inst->GetSrc(), val);
}

const MethodInfo* MethodIR::FindRedirectCreateString(const MethodInfo* ctorMethod)
{
    if (ctorMethod->klass != il2cpp_defaults.string_class)
        return nullptr;
    int32_t paramCount = ctorMethod->parameters_count;
    void* iter = nullptr;
    for (const MethodInfo* searchMethod; (searchMethod = il2cpp::vm::Class::GetMethods(il2cpp_defaults.string_class, &iter)) != nullptr;)
    {
        // before unity 2021.0.0, the method name is "CreateString", but we dont' support it anymore.
        if (searchMethod->parameters_count != paramCount || std::strcmp(searchMethod->name, "Ctor") != 0)
            continue;
        bool sigMatch = true;
        for (uint8_t i = 0; i < paramCount; i++)
        {
            if (!metadata::MetadataUtil::IsTypeEqual(searchMethod->parameters[i], ctorMethod->parameters[i]))
            {
                sigMatch = false;
                break;
            }
        }
        if (sigMatch)
            return searchMethod;
    }
    return nullptr;
}

ArgIdxsInfo* MethodIR::CreateArgIdxsInfo(uint32_t argCount, bool forceAtLeastOneSlot)
{
    ArgIdxsInfo* info = _pool.NewAny<ArgIdxsInfo>();
    info->forceAtLeastOneSlot = forceAtLeastOneSlot;
    info->count = (forceAtLeastOneSlot && argCount == 0) ? 1 : argCount;
    info->vars = info->count > 0 ? _pool.NewNAny<EvalStackVariable*>(info->count) : nullptr;
    for (uint32_t i = 0; i < info->count; ++i)
        info->vars[i] = nullptr;
    return info;
}

MethodIR::CallRetKind MethodIR::GetCallRetKind(const Il2CppType* returnType)
{
    if (returnType->type == IL2CPP_TYPE_VOID)
        return CallRetKind::Void;
    LocationDataType locDataType = InterpreterUtil::GetLocationDataTypeByType(returnType);
    if (InterpreterUtil::IsNeedExpandLocationType(locDataType))
        return CallRetKind::RetExpand;
    return CallRetKind::Ret;
}

ir::OpcodeEnum MethodIR::SelectCallNativeOpcode(bool isInstance, CallRetKind retKind)
{
    if (isInstance)
    {
        switch (retKind)
        {
        case CallRetKind::Void:
            return ir::OpcodeEnum::CallNativeInstance_void;
        case CallRetKind::Ret:
            return ir::OpcodeEnum::CallNativeInstance_ret;
        case CallRetKind::RetExpand:
            return ir::OpcodeEnum::CallNativeInstance_ret_expand;
        }
    }
    else
    {
        switch (retKind)
        {
        case CallRetKind::Void:
            return ir::OpcodeEnum::CallNativeStatic_void;
        case CallRetKind::Ret:
            return ir::OpcodeEnum::CallNativeStatic_ret;
        case CallRetKind::RetExpand:
            return ir::OpcodeEnum::CallNativeStatic_ret_expand;
        }
    }
    return ir::OpcodeEnum::CallNativeStatic_void;
}

ir::OpcodeEnum MethodIR::SelectCallVirtOpcode(CallRetKind retKind, bool preferInterp)
{
    switch (retKind)
    {
    case CallRetKind::Void:
        return preferInterp ? ir::OpcodeEnum::CallVirtInterp_void : ir::OpcodeEnum::CallVirt_void;
    case CallRetKind::Ret:
        return preferInterp ? ir::OpcodeEnum::CallVirtInterp_ret : ir::OpcodeEnum::CallVirt_ret;
    case CallRetKind::RetExpand:
        return preferInterp ? ir::OpcodeEnum::CallVirtInterp_ret_expand : ir::OpcodeEnum::CallVirt_ret_expand;
    }
    return preferInterp ? ir::OpcodeEnum::CallVirtInterp_void : ir::OpcodeEnum::CallVirt_void;
}

void MethodIR::FillMethodArgVars(ArgIdxsInfo* info, const MethodInfo* method, size_t callArgEvalStackIdxBase, bool hasThis)
{
    IL2CPP_ASSERT(info);
    if (hasThis)
        info->vars[0] = CurEvalStack().GetVar(callArgEvalStackIdxBase);
    for (uint8_t i = 0; i < method->parameters_count; i++)
    {
        size_t curArgIdx = i + (hasThis ? 1 : 0);
        info->vars[curArgIdx] = CurEvalStack().GetVar(callArgEvalStackIdxBase + curArgIdx);
    }
}

void MethodIR::EnsureDirectlyCallMethodPointer(const MethodInfo* method)
{
    if (method->has_full_generic_sharing_signature)
        return;
    MethodBridge::SetupInterpreterImplementationForAotGeneratedMethod(method);
    if (!MethodBridge::IsMethodPointerValid(method))
        utils::ExceptionUtil::RaiseAOTGenericMethodNotInstantiatedException(method);
}

void MethodIR::EnsureTypeFullyInstantiated(const Il2CppType* type)
{
    if (MetadataUtil::HasNotInstantiatedGenericType(type))
        RaiseTransformException("type is open generic or contains generic parameters");
}

void MethodIR::EnsureDeclaringTypeFullyInstantiated(const Il2CppClass* declaringType)
{
    EnsureTypeFullyInstantiated(&declaringType->byval_arg);
}

InstructionData* MethodIR::EmitCallInterp(const MethodInfo* method, EvalStackVariable* frameVar, bool isVirt)
{
    IL2CPP_ASSERT(!isVirt);
    // I1/I2 return expand is handled in the callee Ret/leave path.
    bool isVoid = MetadataUtil::IsReturnVoidMethod(method);
    ir::OpcodeEnum op = isVoid ? ir::OpcodeEnum::CallInterp_void : ir::OpcodeEnum::CallInterp_ret;
    uint16_t argCount = isVoid ? 2 : 3;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, argCount);
    BindResolvedData(inst->GetArg(0), (void*)method);
    if (!isVoid)
    {
        EvalStackVariable* retVar = PushTypeToEvalStack(method->return_type);
        BindVariableToInstArgData(inst->GetArg(1), retVar);
        BindVariableToInstArgData(inst->GetArg(2), retVar);
    }
    else
    {
        IL2CPP_ASSERT(frameVar);
        BindVariableToInstArgData(inst->GetArg(1), frameVar);
    }
    return inst;
}

void MethodIR::EmitCallNative(const MethodInfo* method, size_t callArgEvalStackIdxBase, bool isInstance)
{
    EnsureDirectlyCallMethodPointer(method);
    uint32_t totalArgNum = method->parameters_count + (isInstance ? 1 : 0);
    uint16_t m2nBridgeId = MethodBridge::GetManaged2NativeMethodBridgeId(method, false, false);

    ArgIdxsInfo* argIdxsInfo = CreateArgIdxsInfo(totalArgNum);
    FillMethodArgVars(argIdxsInfo, method, callArgEvalStackIdxBase, isInstance);

    for (uint32_t i = 0; i < totalArgNum; ++i)
        PopEvalStack();

    CallRetKind retKind = GetCallRetKind(method->return_type);
    ir::OpcodeEnum op = SelectCallNativeOpcode(isInstance, retKind);
    uint16_t argCount = (retKind == CallRetKind::Void) ? 3 : (retKind == CallRetKind::Ret ? 4 : 5);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, argCount);
    inst->GetArg(0).SetU32(m2nBridgeId);
    BindResolvedData(inst->GetArg(1), (void*)method);
    BindArgIdxsToInstArgData(inst->GetArg(2), argIdxsInfo);
    if (retKind != CallRetKind::Void)
    {
        EvalStackVariable* retVar = PushTypeToEvalStack(method->return_type);
        BindVariableToInstArgData(inst->GetArg(3), retVar);
        if (retKind == CallRetKind::RetExpand)
            inst->GetArg(4).SetU32((uint32_t)InterpreterUtil::GetLocationDataTypeByType(method->return_type));
    }
}

void MethodIR::EmitCallVirtNative(const MethodInfo* method, size_t callArgEvalStackIdxBase, bool preferInterp)
{
    uint32_t totalArgNum = method->parameters_count + 1;
    uint16_t m2nBridgeId = MethodBridge::GetManaged2NativeMethodBridgeId(method, false, true);

    ArgIdxsInfo* argIdxsInfo = CreateArgIdxsInfo(totalArgNum);
    FillMethodArgVars(argIdxsInfo, method, callArgEvalStackIdxBase, true);

    for (uint32_t i = 0; i < totalArgNum; ++i)
        PopEvalStack();

    CallRetKind retKind = GetCallRetKind(method->return_type);
    ir::OpcodeEnum op = SelectCallVirtOpcode(retKind, preferInterp);
    uint16_t argCount = (retKind == CallRetKind::Void) ? 3 : (retKind == CallRetKind::Ret ? 4 : 5);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, argCount);
    inst->GetArg(0).SetU32(m2nBridgeId);
    BindResolvedData(inst->GetArg(1), (void*)method);
    BindArgIdxsToInstArgData(inst->GetArg(2), argIdxsInfo);
    if (retKind != CallRetKind::Void)
    {
        EvalStackVariable* retVar = PushTypeToEvalStack(method->return_type);
        BindVariableToInstArgData(inst->GetArg(3), retVar);
        if (retKind == CallRetKind::RetExpand)
            inst->GetArg(4).SetU32((uint32_t)InterpreterUtil::GetLocationDataTypeByType(method->return_type));
    }
}

void MethodIR::EmitCallInterpVirtFast(const MethodInfo* method, size_t callArgEvalStackIdxBase, EvalStackVariable* frameVar)
{
    // Same emit shape as CallInterp: contiguous arg frame; I1/I2 expand handled in callee Ret.
    IL2CPP_ASSERT(frameVar);
    (void)callArgEvalStackIdxBase;
    uint32_t totalArgNum = method->parameters_count + 1;
    for (uint32_t i = 0; i < totalArgNum; ++i)
        PopEvalStack();

    bool isVoid = MetadataUtil::IsReturnVoidMethod(method);
    if (isVoid)
    {
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallInterpVirtFast_void, 2);
        BindResolvedData(inst->GetArg(0), (void*)method);
        BindVariableToInstArgData(inst->GetArg(1), frameVar);
        return;
    }

    EvalStackVariable* retVar = PushTypeToEvalStack(method->return_type);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallInterpVirtFast_ret, 3);
    BindResolvedData(inst->GetArg(0), (void*)method);
    // After pop, ret reuses the first-arg slot (same as EmitCallInterp).
    BindVariableToInstArgData(inst->GetArg(1), retVar);
    BindVariableToInstArgData(inst->GetArg(2), retVar);
}

namespace
{

int CalculatePInvokeParameterSize(const MethodInfo* methodInfo)
{
    int totalParameterSize = 0;
    for (uint8_t i = 0; i < methodInfo->parameters_count; i++)
    {
        const Il2CppType* paramType = methodInfo->parameters[i];
        totalParameterSize += metadata::MetadataUtil::GetTypeValueSize(paramType);
    }
    return totalParameterSize;
}

Il2CppMethodPointer ResolvePInvokeMethod(const MethodInfo* methodInfo, Il2CppCallConvention& callingConvention)
{
    metadata::InterpreterImage* interpImage = metadata::InterpreterImage::GetImage(methodInfo);
    if (!interpImage)
        return nullptr;
    metadata::ImplMapInfo* implMap = interpImage->GetImplMapInfo(methodInfo->token);
    if (!implMap)
        return nullptr;

    uint32_t mappingFlags = implMap->mappingFlags;
    bool isNotMangle = metadata::MetadataUtil::IsDllImportNoMangle(mappingFlags);
    Il2CppCharSet charSet = metadata::MetadataUtil::GetDllImportCharSet(mappingFlags);
    callingConvention = metadata::MetadataUtil::GetDllImportCallConvention(mappingFlags);

    Il2CppNativeString nativeModuleName = il2cpp::utils::StringUtils::Utf8ToNativeString(implMap->moduleName);
    int parameterSize = CalculatePInvokeParameterSize(methodInfo);

    const PInvokeArguments pinvokeArgs = {
        il2cpp::utils::StringView<Il2CppNativeChar>(nativeModuleName.c_str(), nativeModuleName.length()),
        il2cpp::utils::StringView<char>(implMap->importName, std::strlen(implMap->importName)),
        callingConvention,
        charSet,
        parameterSize,
        isNotMangle,
    };
    return il2cpp::vm::PlatformInvoke::Resolve(pinvokeArgs);
}

} // namespace

void MethodIR::EmitCallPInvoke(const MethodInfo* method, size_t callArgEvalStackIdxBase)
{
    // Known limitation: Managed2NativeFunctionPointer stubs only cover win64/android/linux ABIs.
    IL2CPP_ASSERT(!MetadataUtil::IsInstanceMethod(method));
    IL2CPP_ASSERT(MetadataUtil::IsPInvokeMethod(method->flags));

    Il2CppCallConvention callingConvention;
    Il2CppMethodPointer pinvokeMethodPointer = ResolvePInvokeMethod(method, callingConvention);
    if (!pinvokeMethodPointer)
    {
        TEMP_FORMAT(errMsg, "resolve PInvoke method fail. %s.%s::%s", method->klass->namespaze, method->klass->name, method->name);
        RaiseTransformException(errMsg);
    }

    Managed2NativeFunctionPointerCallMethod m2nFp = MethodBridge::GetManaged2NativeFunctionPointerMethodPointer(method, callingConvention);
    uint32_t totalArgNum = method->parameters_count;
    ArgIdxsInfo* argIdxsInfo = CreateArgIdxsInfo(totalArgNum, true);
    FillMethodArgVars(argIdxsInfo, method, callArgEvalStackIdxBase, false);

    for (uint32_t i = 0; i < totalArgNum; ++i)
        PopEvalStack();

    CallRetKind retKind = GetCallRetKind(method->return_type);
    if (retKind == CallRetKind::Void)
    {
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallPInvoke_void, 3);
        BindResolvedData(inst->GetArg(0), (void*)m2nFp);
        BindResolvedData(inst->GetArg(1), (void*)pinvokeMethodPointer);
        BindArgIdxsToInstArgData(inst->GetArg(2), argIdxsInfo);
        return;
    }

    EvalStackVariable* retVar = PushTypeToEvalStack(method->return_type);
    if (retKind == CallRetKind::RetExpand)
    {
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallPInvoke_ret_expand, 5);
        inst->GetArg(0).SetU32((uint32_t)InterpreterUtil::GetLocationDataTypeByType(method->return_type));
        BindVariableToInstArgData(inst->GetArg(1), retVar);
        BindResolvedData(inst->GetArg(2), (void*)m2nFp);
        BindResolvedData(inst->GetArg(3), (void*)pinvokeMethodPointer);
        BindArgIdxsToInstArgData(inst->GetArg(4), argIdxsInfo);
    }
    else
    {
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallPInvoke_ret, 4);
        BindVariableToInstArgData(inst->GetArg(0), retVar);
        BindResolvedData(inst->GetArg(1), (void*)m2nFp);
        BindResolvedData(inst->GetArg(2), (void*)pinvokeMethodPointer);
        BindArgIdxsToInstArgData(inst->GetArg(3), argIdxsInfo);
    }
}

bool MethodIR::TryEmitMulticastDelegateCall(const MethodInfo* method, size_t callArgEvalStackIdxBase)
{
    if (!MetadataUtil::IsChildTypeOfMulticastDelegate(method->klass) || !MetadataUtil::IsInstanceMethod(method))
        return false;

    const char* name = method->name;
    bool isInvoke = std::strcmp(name, "Invoke") == 0;
    bool isBeginInvoke = std::strcmp(name, "BeginInvoke") == 0;
    bool isEndInvoke = std::strcmp(name, "EndInvoke") == 0;
    if (!isInvoke && !isBeginInvoke && !isEndInvoke)
        return false;

    // BeginInvoke/EndInvoke: only specialize when interpreter method or no AOT direct pointer.
    if (!isInvoke)
    {
        MethodBridge::SetupInterpreterImplementationForAotGeneratedMethod(method);
        if (!MetadataUtil::IsInterpreterMethod(method) && MethodBridge::IsMethodPointerValid(method))
            return false;
    }

    uint32_t totalArgNum = method->parameters_count + 1;
    ArgIdxsInfo* argIdxsInfo = CreateArgIdxsInfo(totalArgNum);
    FillMethodArgVars(argIdxsInfo, method, callArgEvalStackIdxBase, true);
    for (uint32_t i = 0; i < totalArgNum; ++i)
        PopEvalStack();

    CallRetKind retKind = GetCallRetKind(method->return_type);
    EvalStackVariable* retVar = nullptr;
    if (retKind != CallRetKind::Void)
        retVar = PushTypeToEvalStack(method->return_type);

    if (isInvoke)
    {
        uint16_t instanceM2nBridgeId = MethodBridge::GetManaged2NativeMethodBridgeId(method, false, false);
        uint16_t staticM2nBridgeId = MethodBridge::GetManaged2NativeMethodBridgeId(method, true, false);

        if (retKind == CallRetKind::Void)
        {
            InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallDelegateInvoke_void, 4);
            inst->GetArg(0).SetU32(method->parameters_count);
            inst->GetArg(1).SetU32(staticM2nBridgeId);
            inst->GetArg(2).SetU32(instanceM2nBridgeId);
            BindArgIdxsToInstArgData(inst->GetArg(3), argIdxsInfo);
        }
        else if (retKind == CallRetKind::RetExpand)
        {
            InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallDelegateInvoke_ret_expand, 6);
            inst->GetArg(0).SetU32((uint32_t)InterpreterUtil::GetLocationDataTypeByType(method->return_type));
            BindVariableToInstArgData(inst->GetArg(1), retVar);
            inst->GetArg(2).SetU32(method->parameters_count);
            inst->GetArg(3).SetU32(staticM2nBridgeId);
            inst->GetArg(4).SetU32(instanceM2nBridgeId);
            BindArgIdxsToInstArgData(inst->GetArg(5), argIdxsInfo);
        }
        else
        {
            TypeDesc retDesc = InterpreterUtil::GetTypeArgDesc(method->return_type);
            InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallDelegateInvoke_ret, 6);
            BindVariableToInstArgData(inst->GetArg(0), retVar);
            inst->GetArg(1).SetU32(method->parameters_count);
            inst->GetArg(2).SetU32(retDesc.stackObjectSize);
            inst->GetArg(3).SetU32(staticM2nBridgeId);
            inst->GetArg(4).SetU32(instanceM2nBridgeId);
            BindArgIdxsToInstArgData(inst->GetArg(5), argIdxsInfo);
        }
        return true;
    }

    if (isBeginInvoke)
    {
        IL2CPP_ASSERT(retVar);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallDelegateBeginInvoke, 3);
        BindVariableToInstArgData(inst->GetArg(0), retVar);
        BindResolvedData(inst->GetArg(1), (void*)method);
        BindArgIdxsToInstArgData(inst->GetArg(2), argIdxsInfo);
        return true;
    }

    // EndInvoke
    if (retKind == CallRetKind::Void)
    {
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallDelegateEndInvoke_void, 2);
        BindArgIdxsToInstArgData(inst->GetArg(0), argIdxsInfo);
        BindResolvedData(inst->GetArg(1), (void*)method);
    }
    else
    {
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallDelegateEndInvoke_ret, 3);
        BindArgIdxsToInstArgData(inst->GetArg(0), argIdxsInfo);
        BindVariableToInstArgData(inst->GetArg(1), retVar);
        BindResolvedData(inst->GetArg(2), (void*)method);
    }
    return true;
}

namespace
{
#if HYBRIDCLR_ARCH_64
constexpr callgeneral::ArgCommonType kNativeIntCommonType = callgeneral::ArgCommonType::I8;
#else
constexpr callgeneral::ArgCommonType kNativeIntCommonType = callgeneral::ArgCommonType::I4;
#endif

callgeneral::ArgCommonType ComputArgCommonType(const Il2CppType* type)
{
    if (type->byref)
        return kNativeIntCommonType;
    switch (type->type)
    {
    case IL2CPP_TYPE_VOID:
        return callgeneral::ArgCommonType::VOID;
    case IL2CPP_TYPE_BOOLEAN:
    case IL2CPP_TYPE_U1:
        return callgeneral::ArgCommonType::U1;
    case IL2CPP_TYPE_I1:
        return callgeneral::ArgCommonType::I1;
    case IL2CPP_TYPE_I2:
        return callgeneral::ArgCommonType::I2;
    case IL2CPP_TYPE_CHAR:
    case IL2CPP_TYPE_U2:
        return callgeneral::ArgCommonType::U2;
    case IL2CPP_TYPE_I4:
    case IL2CPP_TYPE_U4:
        return callgeneral::ArgCommonType::I4;
    case IL2CPP_TYPE_R4:
        return callgeneral::ArgCommonType::R4;
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
        return callgeneral::ArgCommonType::I8;
    case IL2CPP_TYPE_R8:
        return callgeneral::ArgCommonType::R8;
    case IL2CPP_TYPE_I:
    case IL2CPP_TYPE_U:
    case IL2CPP_TYPE_FNPTR:
    case IL2CPP_TYPE_PTR:
    case IL2CPP_TYPE_BYREF:
    case IL2CPP_TYPE_STRING:
    case IL2CPP_TYPE_ARRAY:
    case IL2CPP_TYPE_SZARRAY:
    case IL2CPP_TYPE_OBJECT:
    case IL2CPP_TYPE_CLASS:
        return kNativeIntCommonType;
    case IL2CPP_TYPE_TYPEDBYREF:
        return callgeneral::ArgCommonType::NOT_SUPPORT;
    case IL2CPP_TYPE_VALUETYPE:
    {
        Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
        IL2CPP_ASSERT(metadata::MetadataUtil::IsClassValueType(klass));
        if (klass->enumtype)
            return ComputArgCommonType(&klass->castClass->byval_arg);
        return callgeneral::ArgCommonType::NOT_SUPPORT;
    }
    case IL2CPP_TYPE_GENERICINST:
    {
        Il2CppGenericClass* genericClass = type->data.generic_class;
        if (genericClass->type->type == IL2CPP_TYPE_CLASS)
        {
            IL2CPP_ASSERT(!metadata::MetadataUtil::IsClassValueType(il2cpp::vm::Class::FromIl2CppType(type)));
            return kNativeIntCommonType;
        }
        Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
        IL2CPP_ASSERT(metadata::MetadataUtil::IsClassValueType(klass));
        if (klass->enumtype)
            return ComputArgCommonType(&klass->castClass->byval_arg);
        return callgeneral::ArgCommonType::NOT_SUPPORT;
    }
    default:
        return callgeneral::ArgCommonType::NOT_SUPPORT;
    }
}

callgeneral::ArgCommonType ComputMethodArgHomoType(const MethodInfo* method)
{
    if (method->parameters_count == 0)
        return callgeneral::ArgCommonType::NOT_SUPPORT;
    callgeneral::ArgCommonType homoType = ComputArgCommonType(method->parameters[0]);
    if (homoType == callgeneral::ArgCommonType::NOT_SUPPORT || homoType == callgeneral::ArgCommonType::VOID)
        return callgeneral::ArgCommonType::NOT_SUPPORT;
    for (uint8_t i = 1; i < method->parameters_count; i++)
    {
        callgeneral::ArgCommonType pt = ComputArgCommonType(method->parameters[i]);
        if (pt != homoType)
            return callgeneral::ArgCommonType::NOT_SUPPORT;
    }
    return homoType;
}
} // namespace

bool MethodIR::TryAddCallGeneralInstruments(const MethodInfo* method, size_t callArgEvalStackIdxBase, bool isInstance)
{
    using callgeneral::ArgCommonType;
    using callgeneral::kMaxParamNum;
    using callgeneral::ParamTypeToIndex;
    if (!MethodBridge::IsValidNative2ManagedMethodPointer(method->methodPointer))
    {
        return false;
    }

    const int32_t paramCount = method->parameters_count;
    if (paramCount > kMaxParamNum)
        return false;

    ArgCommonType actRet = ComputArgCommonType(method->return_type);
    if (actRet == ArgCommonType::NOT_SUPPORT)
        return false;

    ir::OpcodeEnum op;
    if (paramCount == 0)
    {
        if ((uint8_t)actRet >= callgeneral::kRet0Count)
            return false;
        op = isInstance ? callgeneral::kInstanceN0[(uint8_t)actRet] : callgeneral::kStaticN0[(uint8_t)actRet];
    }
    else
    {
        ArgCommonType actParam = ComputMethodArgHomoType(method);
        int paramIdx = ParamTypeToIndex(actParam);
        if (paramIdx < 0)
            return false;
        // (void | T) f(T...); only void or matching T return.
        if (actRet == ArgCommonType::VOID)
            op = isInstance ? callgeneral::kInstanceVoid[paramIdx][paramCount - 1] : callgeneral::kStaticVoid[paramIdx][paramCount - 1];
        else if (actRet == actParam)
            op = isInstance ? callgeneral::kInstanceRet[paramIdx][paramCount - 1] : callgeneral::kStaticRet[paramIdx][paramCount - 1];
        else
            return false;
    }

    EnsureDirectlyCallMethodPointer(method);

    const uint32_t totalArgNum = (uint32_t)paramCount + (isInstance ? 1u : 0u);
    const bool hasRet = actRet != ArgCommonType::VOID;
    const uint16_t argCount = (uint16_t)(1 + totalArgNum + (hasRet ? 1u : 0u));

    EvalStackVariable* selfOrArg0 = nullptr;
    EvalStackVariable* paramVars[4];
    if (isInstance)
        selfOrArg0 = CurEvalStack().GetVar(callArgEvalStackIdxBase);
    for (int32_t i = 0; i < paramCount; ++i)
    {
        size_t idx = callArgEvalStackIdxBase + (isInstance ? 1 : 0) + (size_t)i;
        paramVars[i] = CurEvalStack().GetVar(idx);
    }

    for (uint32_t i = 0; i < totalArgNum; ++i)
        PopEvalStack();

    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, argCount);
    uint16_t ai = 0;
    BindResolvedData(inst->GetArg(ai++), (void*)method);
    if (isInstance)
        BindVariableToInstArgData(inst->GetArg(ai++), selfOrArg0);
    for (int32_t i = 0; i < paramCount; ++i)
        BindVariableToInstArgData(inst->GetArg(ai++), paramVars[i]);
    if (hasRet)
    {
        EvalStackVariable* retVar = PushTypeToEvalStack(method->return_type);
        BindVariableToInstArgData(inst->GetArg(ai++), retVar);
    }
    IL2CPP_ASSERT(ai == argCount);
    return true;
}

void MethodIR::AddCallCommon(const MethodInfo* method, bool isNewObj, bool isCallVirt)
{
    IL2CPP_ASSERT(!isNewObj);
    bool isInstance = MetadataUtil::IsInstanceMethod(method);
    uint32_t totalArgNum = method->parameters_count + (isInstance ? 1 : 0);
    if (CurEvalStack().GetVarCount() < totalArgNum)
        RaiseTransformException("call stack underflow");

    size_t callArgEvalStackIdxBase = CurEvalStack().GetVarCount() - totalArgNum;
    EvalStackVariable* frameVar = nullptr;
    if (callArgEvalStackIdxBase < CurEvalStack().GetVarCount())
        frameVar = CurEvalStack().GetVar(callArgEvalStackIdxBase);
    else
        frameVar = CreateVariableAtOffset(EvalStackReduceDataType::RefOrPtr, ArgOrLocOrFieldReduceType::Ref, PTR_SIZE, GetCurEvalStackTop());
    // call and callvirt both need MulticastDelegate Invoke/BeginInvoke/EndInvoke specialization.
    if (TryEmitMulticastDelegateCall(method, callArgEvalStackIdxBase))
        return;

    if (isCallVirt)
    {
        // Declaring method is interpreter + non-interface -> CallInterpVirtFast (Community CallInterpVirtual).
        // Actual override may still be AOT; runtime has a light guard + dynamic M2N cold path.
        // Interfaces / delegates stay on unified CallVirt* (m2n + dual path).
        bool preferInterpFast = !MetadataUtil::IsChildTypeOfMulticastDelegate(method->klass) && MetadataUtil::IsInterpreterMethod(method) &&
                                !MetadataUtil::IsInterface(method->klass->flags);
        if (preferInterpFast)
            EmitCallInterpVirtFast(method, callArgEvalStackIdxBase, frameVar);
        else
            EmitCallVirtNative(method, callArgEvalStackIdxBase, false);
        return;
    }

    MethodBridge::SetupInterpreterImplementationForAotGeneratedMethod(method);
    if (MethodBridge::IsMethodPointerImplementedByInterp(method) && MetadataUtil::IsPInvokeMethod(method->flags))
    {
        EmitCallPInvoke(method, callArgEvalStackIdxBase);
        return;
    }
    if (MethodBridge::HasInterpreterILBody(method))
    {
        for (uint32_t i = 0; i < totalArgNum; ++i)
            PopEvalStack();
        EmitCallInterp(method, frameVar, false);
        return;
    }

    if (TryAddCallGeneralInstruments(method, callArgEvalStackIdxBase, isInstance))
        return;

    EmitCallNative(method, callArgEvalStackIdxBase, isInstance);
}

void MethodIR::AddCall(const MethodInfo* method)
{
    EnsureDeclaringTypeFullyInstantiated(method->klass);
    if (TryAddInstinctInstruments(method))
        return;
    AddCallCommon(method, false, false);
}

void MethodIR::AddNewObjCreateString(const MethodInfo* createStringMethod, size_t paramCount)
{
    // before unity 2021.0.0, the method name is "CreateString", but we dont' support it anymore.
    // CreatString is a instance method, so we need to insert null this, and relocate args.
    // after unity 2021.0.0, the method name is "Ctor", and it is a static method, so we don't need to insert null this, and relocate args.

    // il2cpp::utils::dynamic_array<EvalStackVariable*> args;
    // args.reserve(paramCount);
    // for (size_t i = 0; i < paramCount; ++i)
    //     args[paramCount - 1 - i] = PopEvalStack();

    // EvalStackVariable* nullThis = PushRefOrPtrToEvalStack();
    // InstructionData* ldnull = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LdNull, 2);
    // BindVariableToInstArgData(ldnull->GetDst(), nullThis);

    // for (size_t i = 0; i < paramCount; ++i)
    // {
    //     EvalStackVariable* dst = PushVarToEvalStack(args[i]);
    //     EmitLdLoc(args[i], dst);
    // }
    AddCall(createStringMethod);
}

void MethodIR::AddNewObj(const MethodInfo* method)
{
    EnsureDeclaringTypeFullyInstantiated(method->klass);
    if (TryHandleNewObjIntrinsic(method))
        return;

    if (method->klass == il2cpp_defaults.string_class)
    {
        const MethodInfo* createString = FindRedirectCreateString(method);
        if (createString)
        {
            AddNewObjCreateString(createString, method->parameters_count);
            return;
        }
    }

    size_t paramCount = method->parameters_count;
    if (CurEvalStack().GetVarCount() < paramCount)
        RaiseTransformException("newobj stack underflow");

    size_t callArgEvalStackIdxBase = CurEvalStack().GetVarCount() - paramCount;
    Il2CppClass* klass = method->klass;

    MethodBridge::SetupInterpreterImplementationForAotGeneratedMethod(method);
    if (MethodBridge::HasInterpreterILBody(method))
    {
        uint32_t oldEvalStackTop = GetCurEvalStackTop();
        uint32_t objStackSize = metadata::MetadataUtil::IsClassValueType(klass) ? InterpreterUtil::GetTypeValueStackObjectSize(&klass->byval_arg) : 1;
        UpdateMaxEvalStackSize(oldEvalStackTop + objStackSize + 1); // +1 for ctor this
        for (size_t i = 0; i < paramCount; ++i)
            PopEvalStack();
        uint32_t totalParamStackObjectSize = oldEvalStackTop - GetCurEvalStackTop();
        ir::OpcodeEnum op = metadata::MetadataUtil::IsClassValueType(klass) ? ir::OpcodeEnum::NewValueTypeInterp : ir::OpcodeEnum::NewObjInterp;
        EvalStackVariable* result = PushClassToEvalStack(klass);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
        BindResolvedData(inst->GetArg(0), (void*)method);
        BindVariableToInstArgData(inst->GetArg(1), result);
        inst->GetArg(2).SetU32(totalParamStackObjectSize);
        return;
    }

    // AOT path: mirror HiOpcode NewClassVar / NewValueTypeVar
    // Runtime layout: arg1..argN, valuetype/obj slot, __this(=ref valuetype or obj)
    EnsureDirectlyCallMethodPointer(method);
    EvalStackVariable** paramVars = paramCount > 0 ? _pool.NewNAny<EvalStackVariable*>(paramCount) : nullptr;
    for (size_t i = 0; i < paramCount; ++i)
        paramVars[i] = CurEvalStack().GetVar(callArgEvalStackIdxBase + i);

    // Keep args on stack; push temp storage + this on top (must not overwrite args).
    PushClassToEvalStack(klass);
    EvalStackVariable* thisVar = PushRefOrPtrToEvalStack();

    uint32_t totalArgNum = (uint32_t)paramCount + 1;
    ArgIdxsInfo* argIdxsInfo = CreateArgIdxsInfo(totalArgNum);
    argIdxsInfo->vars[0] = thisVar;
    for (size_t i = 0; i < paramCount; ++i)
        argIdxsInfo->vars[i + 1] = paramVars[i];

    PopEvalStack(); // this
    PopEvalStack(); // temp obj/valuetype
    for (size_t i = 0; i < paramCount; ++i)
        PopEvalStack();
    EvalStackVariable* result = PushClassToEvalStack(klass);

    uint16_t m2nBridgeId = MethodBridge::GetManaged2NativeMethodBridgeId(method, false, false);

    ir::OpcodeEnum op = metadata::MetadataUtil::IsClassValueType(klass) ? ir::OpcodeEnum::NewValueTypeAot : ir::OpcodeEnum::NewObjAot;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 4);
    BindVariableToInstArgData(inst->GetArg(0), result);
    inst->GetArg(1).SetU32(m2nBridgeId);
    BindResolvedData(inst->GetArg(2), (void*)method);
    BindArgIdxsToInstArgData(inst->GetArg(3), argIdxsInfo);
}

void MethodIR::AddEnumHashCodeCall(Il2CppClass* enumKlass)
{
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(&enumKlass->element_class->byval_arg);
    switch (desc.type)
    {
    case ArgOrLocOrFieldReduceType::I1:
        AddLdInd(LdIndKind::I1);
        return;
    case ArgOrLocOrFieldReduceType::U1:
        AddLdInd(LdIndKind::U1);
        return;
    case ArgOrLocOrFieldReduceType::I2:
    case ArgOrLocOrFieldReduceType::U2:
        AddLdInd(LdIndKind::U2);
        return;
    case ArgOrLocOrFieldReduceType::I4:
        AddLdInd(LdIndKind::I4);
        return;
    case ArgOrLocOrFieldReduceType::I8:
    {
        EvalStackVariable* addr = PopEvalStack();
        EvalStackVariable* dst = PushI4ToEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallGetEnumLongHashCode, 2);
        BindVariableToInstArgData(inst->GetSrc(), addr);
        BindVariableToInstArgData(inst->GetDst(), dst);
        return;
    }
    default:
        RaiseTransformException("AddEnumHashCodeCall");
    }
}

void MethodIR::AddBoxRefInplace(Il2CppClass* klass, size_t evalStackIdx, EvalStackVariable* obj)
{
    EvalStackVariable* dst = CreateVariableAtOffset(EvalStackReduceDataType::RefOrPtr, ArgOrLocOrFieldReduceType::Ref, PTR_SIZE, obj->evalStackOffset);
    CurEvalStack().GetVarRef(evalStackIdx) = dst;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::BoxRefInplace, 3);
    BindVariableToInstArgData(inst->GetSrc(), obj);
    BindVariableToInstArgData(inst->GetDst(), dst);
    BindResolvedData(inst->GetArg(2), klass);
}

void MethodIR::AddLdIndRefInplace(size_t evalStackIdx, EvalStackVariable* obj)
{
    EvalStackVariable* dst = CreateVariableAtOffset(EvalStackReduceDataType::RefOrPtr, ArgOrLocOrFieldReduceType::Ref, PTR_SIZE, obj->evalStackOffset);
    CurEvalStack().GetVarRef(evalStackIdx) = dst;
    ir::OpcodeEnum op = ARCH_ARGUMENT(ir::OpcodeEnum::LdIndI4, ir::OpcodeEnum::LdIndI8);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    BindVariableToInstArgData(inst->GetSrc(), obj);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddCallVirt(const MethodInfo* method)
{
    EnsureDeclaringTypeFullyInstantiated(method->klass);
    if (!MetadataUtil::IsInstanceMethod(method))
        RaiseTransformException("callvirt on static method");

    size_t paramCount = method->parameters_count + 1;
    if (CurEvalStack().GetVarCount() < paramCount)
        RaiseTransformException("callvirt stack underflow");

    if (((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::Constrained) != 0)
    {
        size_t objIndex = CurEvalStack().GetVarCount() - paramCount;
        EvalStackVariable* objVar = CurEvalStack().GetVar(objIndex);
        Il2CppClass* consKlass = _constrainedClass;
        _constrainedClass = nullptr;
        il2cpp::vm::Class::Init(consKlass);
        if (metadata::MetadataUtil::IsClassValueType(consKlass))
        {
            const MethodInfo* consMethod = il2cpp::vm::Class::GetVirtualMethod(consKlass, method);
            if (consMethod && consMethod->klass == consKlass)
            {
                AddCall(consMethod);
                return;
            }
            else if (consKlass->enumtype && consMethod && std::strcmp(consMethod->name, "GetHashCode") == 0 && consMethod->parameters_count == 0)
            {
                AddEnumHashCodeCall(consKlass);
                return;
            }
            else
            {
                AddBoxRefInplace(consKlass, objIndex, objVar);
            }
        }
        else
        {
            AddLdIndRefInplace(objIndex, objVar);
        }
    }

    if (TryAddInstinctInstruments(method))
        return;

    // Non-virtual or sealed(final) methods can be direct calls.
    if (!MetadataUtil::IsVirtualMethod(method->flags) || MetadataUtil::IsSealed(method->flags))
    {
        AddCallCommon(method, false, false);
        return;
    }
    AddCallCommon(method, false, true);
}

void MethodIR::AddCalli(const metadata::ResolveStandAloneMethodSig& methodSig)
{
    if (MetadataUtil::IsPrologExplicitThis(methodSig.flags))
        RaiseTransformException("not support StandAloneMethodSig flags:EXPLICITTHIS");

    EnsureTypeFullyInstantiated(methodSig.returnType);
    for (const Il2CppType* paramType : methodSig.params)
        EnsureTypeFullyInstantiated(paramType);

    EvalStackVariable* funcPtr = PopEvalStack();
    bool hasThis = MetadataUtil::IsPrologHasThis(methodSig.flags);
    size_t paramCount = methodSig.params.size() + (hasThis ? 1 : 0);
    if (CurEvalStack().GetVarCount() < paramCount)
        RaiseTransformException("calli stack underflow");

    size_t callArgEvalStackIdxBase = CurEvalStack().GetVarCount() - paramCount;

    uint16_t m2nBridgeId = MethodBridge::GetManaged2NativeMethodBridgeId(methodSig);
    Managed2NativeFunctionPointerCallMethod m2nFp = MethodBridge::GetManaged2NativeFunctionPointerMethodPointer(methodSig);
    ArgIdxsInfo* argIdxsInfo = CreateArgIdxsInfo((uint32_t)paramCount, true);
    if (paramCount == 0)
    {
        // Need argBase when there are no args (matches HiOpcode CallInd).
        argIdxsInfo->vars[0] = CreateVariableAtOffset(EvalStackReduceDataType::RefOrPtr, ArgOrLocOrFieldReduceType::Ref, PTR_SIZE, GetCurEvalStackTop());
    }
    else
    {
        if (hasThis)
            argIdxsInfo->vars[0] = CurEvalStack().GetVar(callArgEvalStackIdxBase);
        for (size_t i = 0; i < methodSig.params.size(); ++i)
        {
            size_t curArgIdx = i + (hasThis ? 1 : 0);
            argIdxsInfo->vars[curArgIdx] = CurEvalStack().GetVar(callArgEvalStackIdxBase + curArgIdx);
        }
    }

    for (size_t i = 0; i < paramCount; ++i)
        PopEvalStack();

    CallRetKind retKind = GetCallRetKind(methodSig.returnType);
    ir::OpcodeEnum op;
    uint16_t argCount;
    switch (retKind)
    {
    case CallRetKind::Void:
        op = ir::OpcodeEnum::CallInd_void;
        argCount = 5;
        break;
    case CallRetKind::Ret:
        op = ir::OpcodeEnum::CallInd_ret;
        argCount = 6;
        break;
    case CallRetKind::RetExpand:
        op = ir::OpcodeEnum::CallInd_ret_expand;
        argCount = 7;
        break;
    default:
        op = ir::OpcodeEnum::CallInd_void;
        argCount = 5;
        break;
    }

    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, argCount);
    if (retKind == CallRetKind::RetExpand)
    {
        inst->GetArg(0).SetU32(0); // is_method_info_pointer lazy
        inst->GetArg(1).SetU32((uint32_t)InterpreterUtil::GetLocationDataTypeByType(methodSig.returnType));
        inst->GetArg(2).SetU32(m2nBridgeId);
        BindResolvedData(inst->GetArg(3), (void*)m2nFp);
        BindVariableToInstArgData(inst->GetArg(4), funcPtr);
        BindArgIdxsToInstArgData(inst->GetArg(5), argIdxsInfo);
        EvalStackVariable* retVar = PushTypeToEvalStack(methodSig.returnType);
        BindVariableToInstArgData(inst->GetArg(6), retVar);
    }
    else
    {
        inst->GetArg(0).SetU32(0); // is_method_info_pointer lazy
        inst->GetArg(1).SetU32(m2nBridgeId);
        BindResolvedData(inst->GetArg(2), (void*)m2nFp);
        BindVariableToInstArgData(inst->GetArg(3), funcPtr);
        BindArgIdxsToInstArgData(inst->GetArg(4), argIdxsInfo);
        if (retKind == CallRetKind::Ret)
        {
            EvalStackVariable* retVar = PushTypeToEvalStack(methodSig.returnType);
            BindVariableToInstArgData(inst->GetArg(5), retVar);
        }
    }
}

void MethodIR::AddLdFtn(const MethodInfo* method)
{
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Ldftn, 2);
    BindResolvedData(inst->GetSrc(), (void*)method);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddLdVirtFtn(const MethodInfo* method)
{
    EvalStackVariable* obj = PopEvalStack();
    if (obj->IsNotReference())
        RaiseTransformException("AddLdVirtFtn");
    if (method->flags & METHOD_ATTRIBUTE_FINAL)
    {
        AddLdFtn(method);
        return;
    }
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Ldvirtftn, 3);
    BindVariableToInstArgData(inst->GetSrc(), obj);
    BindResolvedData(inst->GetArg(1), (void*)method);
    BindVariableToInstArgData(inst->GetArg(2), dst);
}

static uint32_t GetObjectAccessAlignment(Il2CppClass* klass, bool unaligned)
{
    if (unaligned)
    {
        return 1;
    }
    uint32_t alignment;
    il2cpp::vm::Class::GetValueSize(klass, &alignment);
    return alignment;
}

static ir::OpcodeEnum SelectInitObjOpcode(ArgOrLocOrFieldReduceType reduceType)
{
    switch (reduceType)
    {
    case ArgOrLocOrFieldReduceType::I1:
    case ArgOrLocOrFieldReduceType::U1:
        return ir::OpcodeEnum::InitObjI1;
    case ArgOrLocOrFieldReduceType::I2:
    case ArgOrLocOrFieldReduceType::U2:
        return ir::OpcodeEnum::InitObjI2;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        return ir::OpcodeEnum::InitObjI4;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        return ir::OpcodeEnum::InitObjI8;
    case ArgOrLocOrFieldReduceType::Ref:
        return ir::OpcodeEnum::InitObjRef;
    case ArgOrLocOrFieldReduceType::S:
        return ir::OpcodeEnum::InitObjAny;
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        return ir::OpcodeEnum::InitObjAnyRef;
    default:
        MethodIR::RaiseTransformException("SelectInitObjOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

void MethodIR::AddInitObj(Il2CppClass* klass)
{
    EvalStackVariable* addr = PopEvalStack();
    if (addr->IsNotReference())
        RaiseTransformException("AddInitObj");
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(&klass->byval_arg);
    ir::OpcodeEnum op = SelectInitObjOpcode(desc.type);
    if (op == ir::OpcodeEnum::InitObjAny || op == ir::OpcodeEnum::InitObjAnyRef)
    {
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
        BindVariableToInstArgData(inst->GetSrc(), addr);
        inst->GetArg(1).SetU32((uint32_t)desc.byteSize);
        inst->GetArg(2).SetU32(GetObjectAccessAlignment(klass, ((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::Unaligned) != 0));
    }
    else
    {
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 1);
        BindVariableToInstArgData(inst->GetSrc(), addr);
    }
}

void MethodIR::AddCpObj(Il2CppClass* klass)
{
    EvalStackVariable* src = PopEvalStack();
    EvalStackVariable* dst = PopEvalStack();
    if (src->IsNotReference() || dst->IsNotReference())
        RaiseTransformException("AddCpObj");
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(&klass->byval_arg);
    ir::OpcodeEnum op;
    switch (desc.type)
    {
    case ArgOrLocOrFieldReduceType::I1:
    case ArgOrLocOrFieldReduceType::U1:
        op = ir::OpcodeEnum::CpObjI1;
        break;
    case ArgOrLocOrFieldReduceType::I2:
    case ArgOrLocOrFieldReduceType::U2:
        op = ir::OpcodeEnum::CpObjI2;
        break;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        op = ir::OpcodeEnum::CpObjI4;
        break;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        op = ir::OpcodeEnum::CpObjI8;
        break;
    case ArgOrLocOrFieldReduceType::Ref:
        op = ir::OpcodeEnum::CpObjRef;
        break;
    case ArgOrLocOrFieldReduceType::S:
        op = ir::OpcodeEnum::CpObjAny;
        break;
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        op = ir::OpcodeEnum::CpObjAnyRef;
        break;
    default:
        RaiseTransformException("AddCpObj");
        return;
    }
    bool hasSize = (op == ir::OpcodeEnum::CpObjAny || op == ir::OpcodeEnum::CpObjAnyRef);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, hasSize ? 4 : 2);
    BindVariableToInstArgData(inst->GetSrc(), src);
    BindVariableToInstArgData(inst->GetDst(), dst);
    if (hasSize)
    {
        inst->GetArg(2).SetU32((uint32_t)desc.byteSize);
        inst->GetArg(3).SetU32(GetObjectAccessAlignment(klass, ((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::Unaligned) != 0));
    }
}

void MethodIR::AddLdObj(Il2CppClass* klass)
{
    EvalStackVariable* addr = PopEvalStack();
    if (addr->IsNotReference())
        RaiseTransformException("AddLdObj");
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(&klass->byval_arg);
    bool unaligned = ((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::Unaligned) != 0;
    ir::OpcodeEnum op;
    switch (desc.type)
    {
    case ArgOrLocOrFieldReduceType::I1:
        op = ir::OpcodeEnum::LdIndI1;
        break;
    case ArgOrLocOrFieldReduceType::U1:
        op = ir::OpcodeEnum::LdIndU1;
        break;
    case ArgOrLocOrFieldReduceType::I2:
        op = unaligned ? ir::OpcodeEnum::LdIndI2Unaligned : ir::OpcodeEnum::LdIndI2;
        break;
    case ArgOrLocOrFieldReduceType::U2:
        op = unaligned ? ir::OpcodeEnum::LdIndU2Unaligned : ir::OpcodeEnum::LdIndU2;
        break;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        op = ir::OpcodeEnum::LdObjI4;
        break;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        op = ir::OpcodeEnum::LdObjI8;
        break;
    case ArgOrLocOrFieldReduceType::Ref:
        op = ir::OpcodeEnum::LdObjRef;
        break;
    case ArgOrLocOrFieldReduceType::S:
        op = ir::OpcodeEnum::LdObjAny;
        break;
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        op = ir::OpcodeEnum::LdObjAnyRef;
        break;
    default:
        RaiseTransformException("AddLdObj");
        return;
    }
    EvalStackVariable* dst = PushTypeToEvalStack(&klass->byval_arg);
    const bool hasSize = op == ir::OpcodeEnum::LdObjAny || op == ir::OpcodeEnum::LdObjAnyRef;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, hasSize ? 4 : 2);
    BindVariableToInstArgData(inst->GetSrc(), addr);
    BindVariableToInstArgData(inst->GetDst(), dst);
    if (hasSize)
    {
        inst->GetArg(2).SetU32((uint32_t)desc.byteSize);
        inst->GetArg(3).SetU32(GetObjectAccessAlignment(klass, unaligned));
    }
    InsertMemoryBarrier();
}

void MethodIR::AddStObj(Il2CppClass* klass)
{
    EvalStackVariable* val = PopEvalStack();
    EvalStackVariable* addr = PopEvalStack();
    if (addr->IsNotReference())
        RaiseTransformException("AddStObj");
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(&klass->byval_arg);
    bool unaligned = ((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::Unaligned) != 0;
    ir::OpcodeEnum op;
    switch (desc.type)
    {
    case ArgOrLocOrFieldReduceType::I1:
    case ArgOrLocOrFieldReduceType::U1:
        op = ir::OpcodeEnum::StIndI1;
        break;
    case ArgOrLocOrFieldReduceType::I2:
    case ArgOrLocOrFieldReduceType::U2:
        op = unaligned ? ir::OpcodeEnum::StIndI2Unaligned : ir::OpcodeEnum::StIndI2;
        break;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        op = unaligned ? ir::OpcodeEnum::StIndI4Unaligned : ir::OpcodeEnum::StIndI4;
        break;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        op = unaligned ? ir::OpcodeEnum::StIndI8Unaligned : ir::OpcodeEnum::StIndI8;
        break;
    case ArgOrLocOrFieldReduceType::Ref:
        op = ir::OpcodeEnum::StIndRef;
        break;
    case ArgOrLocOrFieldReduceType::S:
        op = ir::OpcodeEnum::StObjAny;
        break;
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        op = ir::OpcodeEnum::StObjAnyRef;
        break;
    default:
        RaiseTransformException("AddStObj");
        return;
    }
    bool hasSize = (op == ir::OpcodeEnum::StObjAny || op == ir::OpcodeEnum::StObjAnyRef);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, hasSize ? 3 : 2);
    BindVariableToInstArgData(inst->GetSrc(), val);
    BindVariableToInstArgData(inst->GetDst(), addr);
    if (hasSize)
        inst->GetArg(2).SetU32((uint32_t)desc.byteSize);
    InsertMemoryBarrier();
}

void MethodIR::AddLdStr(uint32_t userStringIndex)
{
    Il2CppString* str = _image->GetIl2CppUserStringFromRawIndex(userStringIndex);
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LdStr, 2);
    BindResolvedData(inst->GetSrc(), str);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddCastClass(Il2CppClass* klass)
{
    if (il2cpp::vm::Class::IsNullable(klass))
        klass = il2cpp::vm::Class::GetNullableArgument(klass);
    EvalStackVariable* obj = PopEvalStack();
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CastClass, 3);
    BindVariableToInstArgData(inst->GetSrc(), obj);
    BindVariableToInstArgData(inst->GetDst(), dst);
    BindResolvedData(inst->GetArg(2), klass);
}

void MethodIR::AddIsInst(Il2CppClass* klass)
{
    if (il2cpp::vm::Class::IsNullable(klass))
        klass = il2cpp::vm::Class::GetNullableArgument(klass);
    EvalStackVariable* obj = GetTopVar();
    if (obj->IsNotReference())
        RaiseTransformException("AddIsInst");
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::IsInst, 3);
    BindVariableToInstArgData(inst->GetSrc(), obj);
    BindVariableToInstArgData(inst->GetDst(), obj);
    BindResolvedData(inst->GetArg(2), klass);
}

void MethodIR::AddBox(Il2CppClass* klass)
{
    if (!metadata::MetadataUtil::IsClassValueType(klass))
    {
        PopEvalStack();
        PushTypeToEvalStack(&klass->byval_arg);
        return;
    }
    EvalStackVariable* val = PopEvalStack();
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Box, 3);
    BindVariableToInstArgData(inst->GetSrc(), val);
    BindVariableToInstArgData(inst->GetDst(), dst);
    BindResolvedData(inst->GetArg(2), klass);
}

void MethodIR::AddUnbox(Il2CppClass* klass)
{
    if (il2cpp::vm::Class::IsNullable(klass))
        klass = il2cpp::vm::Class::GetNullableArgument(klass);
    EvalStackVariable* obj = PopEvalStack();
    if (!metadata::MetadataUtil::IsClassValueType(klass))
        RaiseTransformException("AddUnbox");
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Unbox, 3);
    BindVariableToInstArgData(inst->GetSrc(), obj);
    BindVariableToInstArgData(inst->GetDst(), dst);
    BindResolvedData(inst->GetArg(2), klass);
}

void MethodIR::AddUnboxAny(Il2CppClass* klass)
{
    if (!metadata::MetadataUtil::IsClassValueType(klass))
    {
        AddCastClass(klass);
        return;
    }
    EvalStackVariable* obj = PopEvalStack();
    if (obj->IsNotReference())
        RaiseTransformException("AddUnboxAny");
    EvalStackVariable* dst = PushClassToEvalStack(klass);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::UnboxAny, 3);
    BindVariableToInstArgData(inst->GetSrc(), obj);
    BindVariableToInstArgData(inst->GetDst(), dst);
    BindResolvedData(inst->GetArg(2), klass);
}

static ir::OpcodeEnum SelectLdfldStructSizeOpcode(uint32_t byteSize, bool valueTypeObj, bool field8Aligned)
{
    switch (byteSize)
    {
    case 8:
        if (field8Aligned)
            return valueTypeObj ? ir::OpcodeEnum::Ldvfld8Aligned : ir::OpcodeEnum::Ldfld8Aligned;
        return valueTypeObj ? ir::OpcodeEnum::Ldvfld8 : ir::OpcodeEnum::Ldfld8;
    case 12:
        if (field8Aligned)
            return valueTypeObj ? ir::OpcodeEnum::Ldvfld12Aligned : ir::OpcodeEnum::Ldfld12Aligned;
        return valueTypeObj ? ir::OpcodeEnum::Ldvfld12 : ir::OpcodeEnum::Ldfld12;
    case 16:
        if (field8Aligned)
            return valueTypeObj ? ir::OpcodeEnum::Ldvfld16Aligned : ir::OpcodeEnum::Ldfld16Aligned;
        return valueTypeObj ? ir::OpcodeEnum::Ldvfld16 : ir::OpcodeEnum::Ldfld16;
    case 20:
        return valueTypeObj ? ir::OpcodeEnum::Ldvfld20 : ir::OpcodeEnum::Ldfld20;
    case 24:
        return valueTypeObj ? ir::OpcodeEnum::Ldvfld24 : ir::OpcodeEnum::Ldfld24;
    case 28:
        return valueTypeObj ? ir::OpcodeEnum::Ldvfld28 : ir::OpcodeEnum::Ldfld28;
    case 32:
        return valueTypeObj ? ir::OpcodeEnum::Ldvfld32 : ir::OpcodeEnum::Ldfld32;
    default:
        return valueTypeObj ? ir::OpcodeEnum::LdvfldAny : ir::OpcodeEnum::LdfldAny;
    }
}

static ir::OpcodeEnum SelectLdfldOpcode(ArgOrLocOrFieldReduceType reduceType, uint32_t byteSize, bool valueTypeObj, bool unaligned, bool large, uint32_t offset)
{
    // Specialized *_L field opcodes removed: large offset always uses *Any_L (keeps Ldflda_L).
    if (large)
        return valueTypeObj ? ir::OpcodeEnum::LdvfldAny_L : ir::OpcodeEnum::LdfldAny_L;

    // On platforms that allow unaligned integer access, always emit *Aligned
    // (CopyNoOverlap / Copy). Otherwise require offset%8==0 and no unaligned. prefix.
#if SUPPORT_MEMORY_NOT_ALIGMENT_ACCESS
    bool field8Aligned = true;
#else
    bool field8Aligned = !unaligned && (offset % 8) == 0;
#endif
    if (valueTypeObj)
    {
        switch (reduceType)
        {
        case ArgOrLocOrFieldReduceType::I1:
            return ir::OpcodeEnum::LdvfldI1;
        case ArgOrLocOrFieldReduceType::U1:
            return ir::OpcodeEnum::LdvfldU1;
        case ArgOrLocOrFieldReduceType::I2:
            return unaligned ? ir::OpcodeEnum::LdvfldI2Unaligned : ir::OpcodeEnum::LdvfldI2;
        case ArgOrLocOrFieldReduceType::U2:
            return unaligned ? ir::OpcodeEnum::LdvfldU2Unaligned : ir::OpcodeEnum::LdvfldU2;
        case ArgOrLocOrFieldReduceType::I4:
        case ArgOrLocOrFieldReduceType::R4:
            // Rare: fold unaligned I4/R4 into LdvfldAny (memmove).
            return unaligned ? ir::OpcodeEnum::LdvfldAny : ir::OpcodeEnum::LdvfldI4;
        case ArgOrLocOrFieldReduceType::I8:
        case ArgOrLocOrFieldReduceType::R8:
            return unaligned ? ir::OpcodeEnum::LdvfldAny : ir::OpcodeEnum::LdvfldI8;
        case ArgOrLocOrFieldReduceType::Ref:
            return ARCH_ARGUMENT(ir::OpcodeEnum::LdvfldI4, ir::OpcodeEnum::LdvfldI8);
        case ArgOrLocOrFieldReduceType::S:
        case ArgOrLocOrFieldReduceType::StructContainsRef:
            return SelectLdfldStructSizeOpcode(byteSize, true, field8Aligned);
        default:
            MethodIR::RaiseTransformException("SelectLdfldOpcode vt");
            return ir::OpcodeEnum::Nop;
        }
    }
    switch (reduceType)
    {
    case ArgOrLocOrFieldReduceType::I1:
        return ir::OpcodeEnum::LdfldI1;
    case ArgOrLocOrFieldReduceType::U1:
        return ir::OpcodeEnum::LdfldU1;
    case ArgOrLocOrFieldReduceType::I2:
        return unaligned ? ir::OpcodeEnum::LdfldI2Unaligned : ir::OpcodeEnum::LdfldI2;
    case ArgOrLocOrFieldReduceType::U2:
        return unaligned ? ir::OpcodeEnum::LdfldU2Unaligned : ir::OpcodeEnum::LdfldU2;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        // Rare: fold unaligned I4/R4 into LdfldAny (memmove).
        return unaligned ? ir::OpcodeEnum::LdfldAny : ir::OpcodeEnum::LdfldI4;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        return unaligned ? ir::OpcodeEnum::LdfldAny : ir::OpcodeEnum::LdfldI8;
    case ArgOrLocOrFieldReduceType::Ref:
        return ARCH_ARGUMENT(ir::OpcodeEnum::LdfldI4, ir::OpcodeEnum::LdfldI8);
    case ArgOrLocOrFieldReduceType::S:
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        return SelectLdfldStructSizeOpcode(byteSize, false, field8Aligned);
    default:
        MethodIR::RaiseTransformException("SelectLdfldOpcode");
        return ir::OpcodeEnum::Nop;
    }
}

void MethodIR::AddLdFld(const FieldInfo* field)
{
    EnsureDeclaringTypeFullyInstantiated(field->parent);
    EvalStackVariable* obj = PopEvalStack();
    bool valueTypeObj = obj->reduceType == EvalStackReduceDataType::Other;
    if (obj->reduceType != EvalStackReduceDataType::RefOrPtr && !valueTypeObj)
        RaiseTransformException("AddLdFld");
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(field->type);
    uint32_t offset = (uint32_t)MetadataUtil::GetFieldOffset(field);
    bool large = offset > UINT16_MAX;
    bool unaligned = ((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::Unaligned) != 0;
    ir::OpcodeEnum op = SelectLdfldOpcode(desc.type, (uint32_t)desc.byteSize, valueTypeObj, unaligned, large, offset);
    EvalStackVariable* dst = PushTypeToEvalStack(field->type);
    bool isAny = (op == ir::OpcodeEnum::LdfldAny || op == ir::OpcodeEnum::LdfldAny_L || op == ir::OpcodeEnum::LdvfldAny || op == ir::OpcodeEnum::LdvfldAny_L);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, isAny ? 4 : 3);
    BindVariableToInstArgData(inst->GetSrc(), obj);
    BindVariableToInstArgData(inst->GetDst(), dst);
    inst->GetArg(2).SetU32(offset);
    if (isAny)
        inst->GetArg(3).SetU32((uint32_t)desc.byteSize);
    InsertMemoryBarrier();
}

void MethodIR::AddLdFlda(const FieldInfo* field)
{
    EnsureDeclaringTypeFullyInstantiated(field->parent);
    EvalStackVariable* obj = PopEvalStack();
    if (obj->IsNotReference())
        RaiseTransformException("AddLdFlda");
    uint32_t offset = (uint32_t)MetadataUtil::GetFieldOffset(field);
    bool large = offset > UINT16_MAX;
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(large ? ir::OpcodeEnum::Ldflda_L : ir::OpcodeEnum::Ldflda, 3);
    BindVariableToInstArgData(inst->GetSrc(), obj);
    BindVariableToInstArgData(inst->GetDst(), dst);
    inst->GetArg(2).SetU32(offset);
}

void MethodIR::AddStFld(const FieldInfo* field)
{
    EnsureDeclaringTypeFullyInstantiated(field->parent);
    EvalStackVariable* value = PopEvalStack();
    EvalStackVariable* obj = PopEvalStack();
    if (obj->IsNotReference())
        RaiseTransformException("AddStFld");
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(field->type);
    uint32_t offset = (uint32_t)MetadataUtil::GetFieldOffset(field);
    bool large = offset > UINT16_MAX;
    bool unaligned = ((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::Unaligned) != 0;
#if SUPPORT_MEMORY_NOT_ALIGMENT_ACCESS
    bool field8Aligned = true;
#else
    bool field8Aligned = !unaligned && (offset % 8) == 0;
#endif
    ir::OpcodeEnum op;
    // Specialized Stfld*_L removed: large offset uses StfldAny_L / StfldAnyRef_L / StfldRef_L only.
    if (large)
    {
        switch (desc.type)
        {
        case ArgOrLocOrFieldReduceType::Ref:
            op = ir::OpcodeEnum::StfldRef_L;
            break;
        case ArgOrLocOrFieldReduceType::StructContainsRef:
            op = ir::OpcodeEnum::StfldAnyRef_L;
            break;
        default:
            op = ir::OpcodeEnum::StfldAny_L;
            break;
        }
    }
    else
        switch (desc.type)
        {
        case ArgOrLocOrFieldReduceType::I1:
        case ArgOrLocOrFieldReduceType::U1:
            op = ir::OpcodeEnum::StfldI1;
            break;
        case ArgOrLocOrFieldReduceType::I2:
        case ArgOrLocOrFieldReduceType::U2:
            op = unaligned ? ir::OpcodeEnum::StfldI2Unaligned : ir::OpcodeEnum::StfldI2;
            break;
        case ArgOrLocOrFieldReduceType::I4:
        case ArgOrLocOrFieldReduceType::R4:
            // Rare: fold unaligned I4/R4 into StfldAny (memmove).
            op = unaligned ? ir::OpcodeEnum::StfldAny : ir::OpcodeEnum::StfldI4;
            break;
        case ArgOrLocOrFieldReduceType::I8:
        case ArgOrLocOrFieldReduceType::R8:
            op = unaligned ? ir::OpcodeEnum::StfldAny : ir::OpcodeEnum::StfldI8;
            break;
        case ArgOrLocOrFieldReduceType::Ref:
            op = ir::OpcodeEnum::StfldRef;
            break;
        case ArgOrLocOrFieldReduceType::S:
            switch (desc.byteSize)
            {
            case 8:
                op = field8Aligned ? ir::OpcodeEnum::Stfld8Aligned : ir::OpcodeEnum::Stfld8;
                break;
            case 12:
                op = field8Aligned ? ir::OpcodeEnum::Stfld12Aligned : ir::OpcodeEnum::Stfld12;
                break;
            case 16:
                op = field8Aligned ? ir::OpcodeEnum::Stfld16Aligned : ir::OpcodeEnum::Stfld16;
                break;
            case 20:
                op = ir::OpcodeEnum::Stfld20;
                break;
            case 24:
                op = ir::OpcodeEnum::Stfld24;
                break;
            case 28:
                op = ir::OpcodeEnum::Stfld28;
                break;
            case 32:
                op = ir::OpcodeEnum::Stfld32;
                break;
            default:
                op = ir::OpcodeEnum::StfldAny;
                break;
            }
            break;
        case ArgOrLocOrFieldReduceType::StructContainsRef:
            op = ir::OpcodeEnum::StfldAnyRef;
            break;
        default:
            RaiseTransformException("AddStFld");
            return;
        }
    bool isAny =
        (op == ir::OpcodeEnum::StfldAny || op == ir::OpcodeEnum::StfldAny_L || op == ir::OpcodeEnum::StfldAnyRef || op == ir::OpcodeEnum::StfldAnyRef_L);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, isAny ? 4 : 3);
    BindVariableToInstArgData(inst->GetArg(0), obj);
    BindVariableToInstArgData(inst->GetArg(1), value);
    inst->GetArg(2).SetU32(offset);
    if (isAny)
        inst->GetArg(3).SetU32((uint32_t)desc.byteSize);
    InsertMemoryBarrier();
}

bool MethodIR::TryAddDirectStaticFieldAccess(const FieldInfo* field, ir::OpcodeEnum opcode, EvalStackVariable* slot, size_t width)
{
    using Op = ir::OpcodeEnum;
    switch (opcode)
    {
    case Op::LdsfldI1: opcode = Op::LdsfldDirectI1; break;
    case Op::LdsfldU1: opcode = Op::LdsfldDirectU1; break;
    case Op::LdsfldI2: opcode = Op::LdsfldDirectI2; break;
    case Op::LdsfldU2: opcode = Op::LdsfldDirectU2; break;
    case Op::LdsfldI4: opcode = Op::LdsfldDirectI4; break;
    case Op::LdsfldI8: opcode = Op::LdsfldDirectI8; break;
    case Op::Ldsflda: opcode = Op::LdsfldaDirect; break;
    case Op::Ldsfld8:
    case Op::Ldsfld8Aligned: opcode = Op::LdsfldDirect8; break;
    case Op::Ldsfld12:
    case Op::Ldsfld12Aligned: opcode = Op::LdsfldDirect12; break;
    case Op::Ldsfld16:
    case Op::Ldsfld16Aligned: opcode = Op::LdsfldDirect16; break;
    case Op::LdsfldAny: opcode = Op::LdsfldDirectAny; break;
    case Op::StsfldI1: opcode = Op::StsfldDirectI1; break;
    case Op::StsfldI2: opcode = Op::StsfldDirectI2; break;
    case Op::StsfldI4: opcode = Op::StsfldDirectI4; break;
    case Op::StsfldI8: opcode = Op::StsfldDirectI8; break;
    case Op::StsfldRef: opcode = Op::StsfldDirectRef; break;
    case Op::Stsfld8:
    case Op::Stsfld8Aligned: opcode = Op::StsfldDirect8; break;
    case Op::Stsfld12:
    case Op::Stsfld12Aligned: opcode = Op::StsfldDirect12; break;
    case Op::Stsfld16:
    case Op::Stsfld16Aligned: opcode = Op::StsfldDirect16; break;
    case Op::StsfldAny: opcode = Op::StsfldDirectAny; break;
    case Op::StsfldAnyRef: opcode = Op::StsfldDirectAnyRef; break;
    default: return false;
    }

    const Il2CppClass* klass = field->parent;
    const uint32_t attrs = field->type->attrs;
    if (!(attrs & FIELD_ATTRIBUTE_STATIC) || (attrs & (FIELD_ATTRIBUTE_LITERAL | FIELD_ATTRIBUTE_HAS_FIELD_RVA)) ||
        field->offset < 0)
    {
        return false;
    }
    if (NeedsClassCctor(klass))
    {
        return false;
    }

    // Field-token resolution sets up the concrete declaring class and its fixed static storage.
    const size_t offset = static_cast<size_t>(field->offset);
    IL2CPP_ASSERT(klass->initialized_and_no_error && klass->static_fields);
    IL2CPP_ASSERT(offset <= klass->static_fields_size && width <= klass->static_fields_size - offset);
    auto* address = static_cast<uint8_t*>(klass->static_fields) + offset;
    IL2CPP_ASSERT(opcode != Op::StsfldDirectRef || reinterpret_cast<uintptr_t>(address) % alignof(Il2CppObject*) == 0);

    const bool hasSize = opcode == Op::LdsfldDirectAny || opcode == Op::StsfldDirectAny || opcode == Op::StsfldDirectAnyRef;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(opcode, hasSize ? 3 : 2);
    BindResolvedData(inst->GetArg(0), address);
    BindVariableToInstArgData(inst->GetArg(1), slot);
    if (hasSize)
    {
        inst->GetArg(2).SetU32(static_cast<uint32_t>(width));
    }
    return true;
}

void MethodIR::AddLdSFld(const FieldInfo* field)
{
    EnsureDeclaringTypeFullyInstantiated(field->parent);
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(field->type);
    EvalStackVariable* dst = PushTypeToEvalStack(field->type);
    if (field->offset == THREAD_STATIC_FIELD_OFFSET)
    {
        int32_t offset = metadata::MetadataUtil::GetThreadStaticFieldOffset(field);
        ir::OpcodeEnum op;
        switch (desc.type)
        {
        case ArgOrLocOrFieldReduceType::I1:
            op = ir::OpcodeEnum::LdsfldThreadStaticI1;
            break;
        case ArgOrLocOrFieldReduceType::U1:
            op = ir::OpcodeEnum::LdsfldThreadStaticU1;
            break;
        case ArgOrLocOrFieldReduceType::I2:
            op = ir::OpcodeEnum::LdsfldThreadStaticI2;
            break;
        case ArgOrLocOrFieldReduceType::U2:
            op = ir::OpcodeEnum::LdsfldThreadStaticU2;
            break;
        case ArgOrLocOrFieldReduceType::I4:
        case ArgOrLocOrFieldReduceType::R4:
            op = ir::OpcodeEnum::LdsfldThreadStaticI4;
            break;
        case ArgOrLocOrFieldReduceType::I8:
        case ArgOrLocOrFieldReduceType::R8:
            op = ir::OpcodeEnum::LdsfldThreadStaticI8;
            break;
        case ArgOrLocOrFieldReduceType::Ref:
            op = ARCH_ARGUMENT(ir::OpcodeEnum::LdsfldThreadStaticI4, ir::OpcodeEnum::LdsfldThreadStaticI8);
            break;
        case ArgOrLocOrFieldReduceType::S:
        case ArgOrLocOrFieldReduceType::StructContainsRef:
            op = ir::OpcodeEnum::LdsfldThreadStaticAny;
            break;
        default:
            RaiseTransformException("AddLdSFld thread static");
            return;
        }
        bool isAny = (op == ir::OpcodeEnum::LdsfldThreadStaticAny);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, isAny ? 4 : 3);
        BindResolvedData(inst->GetArg(0), field->parent);
        inst->GetArg(1).SetU32((uint32_t)offset);
        if (isAny)
        {
            inst->GetArg(2).SetU32((uint32_t)desc.byteSize);
            BindVariableToInstArgData(inst->GetArg(3), dst);
        }
        else
        {
            BindVariableToInstArgData(inst->GetArg(2), dst);
        }
        InsertMemoryBarrier();
        return;
    }
    // Static field offset is relative to static_fields (already object-header-adjusted).
#if SUPPORT_MEMORY_NOT_ALIGMENT_ACCESS
    bool field8Aligned = true;
#else
    bool field8Aligned = ((uint32_t)field->offset % 8) == 0;
#endif
    ir::OpcodeEnum op;
    switch (desc.type)
    {
    case ArgOrLocOrFieldReduceType::I1:
        op = ir::OpcodeEnum::LdsfldI1;
        break;
    case ArgOrLocOrFieldReduceType::U1:
        op = ir::OpcodeEnum::LdsfldU1;
        break;
    case ArgOrLocOrFieldReduceType::I2:
        op = ir::OpcodeEnum::LdsfldI2;
        break;
    case ArgOrLocOrFieldReduceType::U2:
        op = ir::OpcodeEnum::LdsfldU2;
        break;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        op = ir::OpcodeEnum::LdsfldI4;
        break;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        op = ir::OpcodeEnum::LdsfldI8;
        break;
    case ArgOrLocOrFieldReduceType::Ref:
        op = ARCH_ARGUMENT(ir::OpcodeEnum::LdsfldI4, ir::OpcodeEnum::LdsfldI8);
        break;
    case ArgOrLocOrFieldReduceType::S:
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        switch (desc.byteSize)
        {
        case 8:
            op = field8Aligned ? ir::OpcodeEnum::Ldsfld8Aligned : ir::OpcodeEnum::Ldsfld8;
            break;
        case 12:
            op = field8Aligned ? ir::OpcodeEnum::Ldsfld12Aligned : ir::OpcodeEnum::Ldsfld12;
            break;
        case 16:
            op = field8Aligned ? ir::OpcodeEnum::Ldsfld16Aligned : ir::OpcodeEnum::Ldsfld16;
            break;
        default:
            op = ir::OpcodeEnum::LdsfldAny;
            break;
        }
        break;
    default:
        RaiseTransformException("AddLdSFld");
        return;
    }
    if (TryAddDirectStaticFieldAccess(field, op, dst, desc.byteSize))
    {
        InsertMemoryBarrier();
        return;
    }
    bool isAny = (op == ir::OpcodeEnum::LdsfldAny);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, isAny ? 4 : 3);
    BindResolvedData(inst->GetArg(0), field->parent);
    inst->GetArg(1).SetU32((uint32_t)field->offset);
    if (isAny)
    {
        inst->GetArg(2).SetU32((uint32_t)desc.byteSize);
        BindVariableToInstArgData(inst->GetArg(3), dst);
    }
    else
    {
        BindVariableToInstArgData(inst->GetArg(2), dst);
    }
    InsertMemoryBarrier();
}

void MethodIR::AddLdSFlda(const FieldInfo* field)
{
    EnsureDeclaringTypeFullyInstantiated(field->parent);
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    if (field->offset == THREAD_STATIC_FIELD_OFFSET)
    {
        int32_t offset = metadata::MetadataUtil::GetThreadStaticFieldOffset(field);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LdsfldaThreadStatic, 3);
        BindResolvedData(inst->GetArg(0), field->parent);
        inst->GetArg(1).SetU32((uint32_t)offset);
        BindVariableToInstArgData(inst->GetArg(2), dst);
        return;
    }
    // Interpreter static fields with FieldRVA/Constant keep data in Field::GetData();
    // il2cpp static_fields are zero-initialized and must not be used as the address.
    if (metadata::MetadataUtil::IsInterpreterKlass(field->parent))
    {
        const metadata::FieldDetail& fieldDet =
            metadata::InterpreterImage::GetImage(field->parent)->GetFieldDetailFromRawIndex(TokenUtil::DecodeTokenRowIndex(field->token - 1));
        if (fieldDet.defaultValueIndex != kDefaultValueIndexNull)
        {
            InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LdsfldRvaData, 2);
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
            size_t size = 0;
            BindResolvedData(inst->GetSrc(), (void*)il2cpp::vm::Field::GetData(const_cast<FieldInfo*>(field), &size));
#else
            BindResolvedData(inst->GetSrc(), (void*)il2cpp::vm::Field::GetData(const_cast<FieldInfo*>(field)));
#endif
            BindVariableToInstArgData(inst->GetDst(), dst);
            return;
        }
    }
    if (TryAddDirectStaticFieldAccess(field, ir::OpcodeEnum::Ldsflda, dst, 1))
    {
        return;
    }
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Ldsflda, 3);
    BindResolvedData(inst->GetArg(0), field->parent);
    inst->GetArg(1).SetU32((uint32_t)field->offset);
    BindVariableToInstArgData(inst->GetArg(2), dst);
}

void MethodIR::AddStSFld(const FieldInfo* field)
{
    EnsureDeclaringTypeFullyInstantiated(field->parent);
    EvalStackVariable* value = PopEvalStack();
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(field->type);
    if (field->offset == THREAD_STATIC_FIELD_OFFSET)
    {
        int32_t offset = metadata::MetadataUtil::GetThreadStaticFieldOffset(field);
        ir::OpcodeEnum op;
        switch (desc.type)
        {
        case ArgOrLocOrFieldReduceType::I1:
        case ArgOrLocOrFieldReduceType::U1:
            op = ir::OpcodeEnum::StsfldThreadStaticI1;
            break;
        case ArgOrLocOrFieldReduceType::I2:
        case ArgOrLocOrFieldReduceType::U2:
            op = ir::OpcodeEnum::StsfldThreadStaticI2;
            break;
        case ArgOrLocOrFieldReduceType::I4:
        case ArgOrLocOrFieldReduceType::R4:
            op = ir::OpcodeEnum::StsfldThreadStaticI4;
            break;
        case ArgOrLocOrFieldReduceType::I8:
        case ArgOrLocOrFieldReduceType::R8:
            op = ir::OpcodeEnum::StsfldThreadStaticI8;
            break;
        case ArgOrLocOrFieldReduceType::Ref:
            op = ir::OpcodeEnum::StsfldThreadStaticRef;
            break;
        case ArgOrLocOrFieldReduceType::S:
            op = ir::OpcodeEnum::StsfldThreadStaticAny;
            break;
        case ArgOrLocOrFieldReduceType::StructContainsRef:
            op = ir::OpcodeEnum::StsfldThreadStaticAnyRef;
            break;
        default:
            RaiseTransformException("AddStSFld thread static");
            return;
        }
        bool hasSize = (op == ir::OpcodeEnum::StsfldThreadStaticAny || op == ir::OpcodeEnum::StsfldThreadStaticAnyRef);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, hasSize ? 4 : 3);
        BindResolvedData(inst->GetArg(0), field->parent);
        inst->GetArg(1).SetU32((uint32_t)offset);
        if (hasSize)
        {
            inst->GetArg(2).SetU32((uint32_t)desc.byteSize);
            BindVariableToInstArgData(inst->GetArg(3), value);
        }
        else
        {
            BindVariableToInstArgData(inst->GetArg(2), value);
        }
        InsertMemoryBarrier();
        return;
    }
#if SUPPORT_MEMORY_NOT_ALIGMENT_ACCESS
    bool field8Aligned = true;
#else
    bool field8Aligned = ((uint32_t)field->offset % 8) == 0;
#endif
    ir::OpcodeEnum op;
    switch (desc.type)
    {
    case ArgOrLocOrFieldReduceType::I1:
    case ArgOrLocOrFieldReduceType::U1:
        op = ir::OpcodeEnum::StsfldI1;
        break;
    case ArgOrLocOrFieldReduceType::I2:
    case ArgOrLocOrFieldReduceType::U2:
        op = ir::OpcodeEnum::StsfldI2;
        break;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        op = ir::OpcodeEnum::StsfldI4;
        break;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        op = ir::OpcodeEnum::StsfldI8;
        break;
    case ArgOrLocOrFieldReduceType::Ref:
        op = ir::OpcodeEnum::StsfldRef;
        break;
    case ArgOrLocOrFieldReduceType::S:
        switch (desc.byteSize)
        {
        case 8:
            op = field8Aligned ? ir::OpcodeEnum::Stsfld8Aligned : ir::OpcodeEnum::Stsfld8;
            break;
        case 12:
            op = field8Aligned ? ir::OpcodeEnum::Stsfld12Aligned : ir::OpcodeEnum::Stsfld12;
            break;
        case 16:
            op = field8Aligned ? ir::OpcodeEnum::Stsfld16Aligned : ir::OpcodeEnum::Stsfld16;
            break;
        default:
            op = ir::OpcodeEnum::StsfldAny;
            break;
        }
        break;
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        op = ir::OpcodeEnum::StsfldAnyRef;
        break;
    default:
        RaiseTransformException("AddStSFld");
        return;
    }
    if (TryAddDirectStaticFieldAccess(field, op, value, desc.byteSize))
    {
        InsertMemoryBarrier();
        return;
    }
    bool hasSize = (op == ir::OpcodeEnum::StsfldAny || op == ir::OpcodeEnum::StsfldAnyRef);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, hasSize ? 4 : 3);
    BindResolvedData(inst->GetArg(0), field->parent);
    inst->GetArg(1).SetU32((uint32_t)field->offset);
    if (hasSize)
    {
        inst->GetArg(2).SetU32((uint32_t)desc.byteSize);
        BindVariableToInstArgData(inst->GetArg(3), value);
    }
    else
    {
        BindVariableToInstArgData(inst->GetArg(2), value);
    }
    InsertMemoryBarrier();
}

void MethodIR::AddNewArr(Il2CppClass* eleKlass)
{
    EvalStackVariable* count = PopEvalStack();
    if (!count->IsI32OrNativeInt())
        RaiseTransformException("AddNewArr");
    Il2CppClass* arrKlass = il2cpp::vm::Class::GetArrayClass(eleKlass, 1);
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewArr, 3);
    BindVariableToInstArgData(inst->GetSrc(), count);
    BindVariableToInstArgData(inst->GetDst(), dst);
    BindResolvedData(inst->GetArg(2), arrKlass);
}

void MethodIR::AddLdLen()
{
    EvalStackVariable* arr = PopEvalStack();
    EvalStackVariable* dst = PushPrimitiveToEvalStack(EvalStackReduceDataType::I4);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LdLen, 2);
    BindVariableToInstArgData(inst->GetSrc(), arr);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddLdElema(Il2CppClass* eleKlass)
{
    EvalStackVariable* idx = PopEvalStack();
    EvalStackVariable* arr = PopEvalStack();
    if (!idx->IsI32OrNativeInt() || arr->IsNotReference())
        RaiseTransformException("AddLdElema");
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    // Match old LDELEMA: readonly or valuetype skips type check; reference element checks exact match.
    bool readOnly = ((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::ReadOnly) != 0;
    bool needTypeCheck = !readOnly && !metadata::MetadataUtil::IsClassValueType(eleKlass);
    ir::OpcodeEnum op = needTypeCheck ? ir::OpcodeEnum::Ldelema : ir::OpcodeEnum::LdelemaReadOnly;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(SelectArrayIndexOpcode(op, idx->reduceType), 4);
    BindVariableToInstArgData(inst->GetArg(0), arr);
    BindVariableToInstArgData(inst->GetArg(1), idx);
    BindVariableToInstArgData(inst->GetArg(2), dst);
    BindResolvedData(inst->GetArg(3), eleKlass);
}

void MethodIR::AddLdElem(LdElemKind kind, EvalStackReduceDataType dataType)
{
    EvalStackVariable* idx = PopEvalStack();
    EvalStackVariable* arr = PopEvalStack();
    if (!idx->IsI32OrNativeInt() || arr->IsNotReference())
        RaiseTransformException("AddLdElem");
    ir::OpcodeEnum op = SelectArrayIndexOpcode(SelectLdElemOpcode(kind), idx->reduceType);
    EvalStackVariable* dst = PushPrimitiveToEvalStack(dataType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
    BindVariableToInstArgData(inst->GetArg(0), arr);
    BindVariableToInstArgData(inst->GetArg(1), idx);
    BindVariableToInstArgData(inst->GetArg(2), dst);
}

void MethodIR::AddLdElemAny(Il2CppClass* eleKlass)
{
    const Il2CppType* eleType = &eleKlass->byval_arg;
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(eleType);
    switch (desc.type)
    {
    case ArgOrLocOrFieldReduceType::I1:
        AddLdElem(LdElemKind::I1, EvalStackReduceDataType::I4);
        return;
    case ArgOrLocOrFieldReduceType::U1:
        AddLdElem(LdElemKind::U1, EvalStackReduceDataType::I4);
        return;
    case ArgOrLocOrFieldReduceType::I2:
        AddLdElem(LdElemKind::I2, EvalStackReduceDataType::I4);
        return;
    case ArgOrLocOrFieldReduceType::U2:
        AddLdElem(LdElemKind::U2, EvalStackReduceDataType::I4);
        return;
    case ArgOrLocOrFieldReduceType::I4:
        AddLdElem(LdElemKind::I4, EvalStackReduceDataType::I4);
        return;
    case ArgOrLocOrFieldReduceType::I8:
        AddLdElem(LdElemKind::I8, EvalStackReduceDataType::I8);
        return;
    case ArgOrLocOrFieldReduceType::R4:
        AddLdElem(LdElemKind::R4, EvalStackReduceDataType::R4);
        return;
    case ArgOrLocOrFieldReduceType::R8:
        AddLdElem(LdElemKind::R8, EvalStackReduceDataType::R8);
        return;
    case ArgOrLocOrFieldReduceType::Ref:
    {
        EvalStackVariable* index = PopEvalStack();
        EvalStackVariable* arr = PopEvalStack();
        if (!index->IsI32OrNativeInt() || arr->IsNotReference())
            RaiseTransformException("AddLdElemAny");
        EvalStackVariable* dst = PushRefOrPtrToEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(SelectArrayIndexOpcode(ir::OpcodeEnum::LdelemRefWithCheck, index->reduceType), 4);
        BindVariableToInstArgData(inst->GetArg(0), arr);
        BindVariableToInstArgData(inst->GetArg(1), index);
        BindVariableToInstArgData(inst->GetArg(2), dst);
        BindResolvedData(inst->GetArg(3), eleKlass);
        return;
    }
    case ArgOrLocOrFieldReduceType::S:
    case ArgOrLocOrFieldReduceType::StructContainsRef:
    {
        EvalStackVariable* index = PopEvalStack();
        EvalStackVariable* arr = PopEvalStack();
        if (!index->IsI32OrNativeInt() || arr->IsNotReference())
            RaiseTransformException("AddLdElemAny");
        EvalStackVariable* dst = PushClassToEvalStack(eleKlass);
        ir::OpcodeEnum op = SelectArrayIndexOpcode(ir::OpcodeEnum::LdelemAny, index->reduceType);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 4);
        BindVariableToInstArgData(inst->GetArg(0), arr);
        BindVariableToInstArgData(inst->GetArg(1), index);
        BindVariableToInstArgData(inst->GetArg(2), dst);
        BindResolvedData(inst->GetArg(3), eleKlass);
        return;
    }
    default:
        RaiseTransformException("AddLdElemAny");
    }
}

void MethodIR::AddStElem(StElemKind kind, EvalStackReduceDataType dataType)
{
    EvalStackVariable* val = PopEvalStack();
    EvalStackVariable* idx = PopEvalStack();
    EvalStackVariable* arr = PopEvalStack();
    if (!idx->IsI32OrNativeInt() || arr->IsNotReference())
        RaiseTransformException("AddStElem");
    if (val->reduceType != dataType)
        RaiseTransformException("AddStElem type");
    ir::OpcodeEnum op = SelectArrayIndexOpcode(SelectStElemOpcode(kind), idx->reduceType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
    BindVariableToInstArgData(inst->GetArg(0), arr);
    BindVariableToInstArgData(inst->GetArg(1), idx);
    BindVariableToInstArgData(inst->GetArg(2), val);
}

void MethodIR::AddStElemAny(Il2CppClass* eleKlass)
{
    const Il2CppType* eleType = &eleKlass->byval_arg;
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(eleType);
    switch (desc.type)
    {
    case ArgOrLocOrFieldReduceType::I1:
    case ArgOrLocOrFieldReduceType::U1:
        AddStElem(StElemKind::I1, EvalStackReduceDataType::I4);
        return;
    case ArgOrLocOrFieldReduceType::I2:
    case ArgOrLocOrFieldReduceType::U2:
        AddStElem(StElemKind::I2, EvalStackReduceDataType::I4);
        return;
    case ArgOrLocOrFieldReduceType::I4:
        AddStElem(StElemKind::I4, EvalStackReduceDataType::I4);
        return;
    case ArgOrLocOrFieldReduceType::R4:
        AddStElem(StElemKind::R4, EvalStackReduceDataType::R4);
        return;
    case ArgOrLocOrFieldReduceType::I8:
        AddStElem(StElemKind::I8, EvalStackReduceDataType::I8);
        return;
    case ArgOrLocOrFieldReduceType::R8:
        AddStElem(StElemKind::R8, EvalStackReduceDataType::R8);
        return;
    case ArgOrLocOrFieldReduceType::Ref:
    {
        EvalStackVariable* val = PopEvalStack();
        EvalStackVariable* idx = PopEvalStack();
        EvalStackVariable* arr = PopEvalStack();
        if (!idx->IsI32OrNativeInt() || arr->IsNotReference() || val->reduceType != EvalStackReduceDataType::RefOrPtr)
            RaiseTransformException("AddStElemAny");
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(SelectArrayIndexOpcode(ir::OpcodeEnum::StelemRefWithCheck, idx->reduceType), 4);
        BindVariableToInstArgData(inst->GetArg(0), arr);
        BindVariableToInstArgData(inst->GetArg(1), idx);
        BindVariableToInstArgData(inst->GetArg(2), val);
        BindResolvedData(inst->GetArg(3), eleKlass);
        return;
    }
    case ArgOrLocOrFieldReduceType::S:
    case ArgOrLocOrFieldReduceType::StructContainsRef:
    {
        EvalStackVariable* val = PopEvalStack();
        EvalStackVariable* idx = PopEvalStack();
        EvalStackVariable* arr = PopEvalStack();
        if (!idx->IsI32OrNativeInt() || arr->IsNotReference() || val->reduceType != EvalStackReduceDataType::Other)
            RaiseTransformException("AddStElemAny");
        ir::OpcodeEnum op = eleKlass->has_references ? ir::OpcodeEnum::StelemAnyRef : ir::OpcodeEnum::StelemAny;
        op = SelectArrayIndexOpcode(op, idx->reduceType);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 4);
        BindVariableToInstArgData(inst->GetArg(0), arr);
        BindVariableToInstArgData(inst->GetArg(1), idx);
        BindVariableToInstArgData(inst->GetArg(2), val);
        BindResolvedData(inst->GetArg(3), eleKlass);
        return;
    }
    default:
        RaiseTransformException("AddStElemAny");
    }
}

void MethodIR::AddMkRefAny(Il2CppClass* klass)
{
    EvalStackVariable* addr = PopEvalStack();
    if (addr->IsNotReference())
        RaiseTransformException("AddMkRefAny");
    EvalStackVariable* dst = PushTypeToEvalStack(&il2cpp_defaults.typed_reference_class->byval_arg);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::MkRefAny, 3);
    BindVariableToInstArgData(inst->GetSrc(), addr);
    BindVariableToInstArgData(inst->GetDst(), dst);
    BindResolvedData(inst->GetArg(2), klass);
}

void MethodIR::AddRefAnyType()
{
    EvalStackVariable* typedref = PopEvalStack();
    if (!typedref->IsTypedByRef())
        RaiseTransformException("AddRefAnyType");
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::RefAnyType, 2);
    BindVariableToInstArgData(inst->GetSrc(), typedref);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddRefAnyVal(Il2CppClass* klass)
{
    EvalStackVariable* typedref = PopEvalStack();
    if (!typedref->IsTypedByRef())
        RaiseTransformException("AddRefAnyVal");
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::RefAnyVal, 3);
    BindVariableToInstArgData(inst->GetSrc(), typedref);
    BindVariableToInstArgData(inst->GetDst(), dst);
    BindResolvedData(inst->GetArg(2), klass);
}

void MethodIR::AddLdToken(uint32_t token)
{
    const void* handle = GetRuntimeHandleFromToken(token);
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LdToken, 2);
    BindResolvedData(inst->GetSrc(), (void*)handle);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddThrow()
{
    EvalStackVariable* ex = PopEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Throw, 1);
    BindVariableToInstArgData(inst->GetSrc(), ex);
    ClearEvalStack();
}

void MethodIR::AddRethrow()
{
    ClearEvalStack();
    CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Rethrow, 0);
}

void MethodIR::AddEndFinally()
{
    ClearEvalStack();
    CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::EndFinally, 0);
}

void MethodIR::AddEndFilter()
{
    if (CurEvalStack().GetVarCount() != 1)
        RaiseTransformException("AddEndFilter");
    EvalStackVariable* cond = CurEvalStack().GetVar(0);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::EndFilter, 1);
    BindVariableToInstArgData(inst->GetSrc(), cond);
    ClearEvalStack();
}

static bool FindFirstLeaveFinallyIndex(const std::vector<metadata::ExceptionClause>& clauses, uint32_t leaveOffset, uint32_t targetOffset, uint16_t& index)
{
    index = 0;
    for (const metadata::ExceptionClause& ec : clauses)
    {
        if (ec.flags == metadata::CorILExceptionClauseType::Finally)
        {
            if (ec.tryOffset <= leaveOffset && leaveOffset < ec.tryOffset + ec.tryLength)
                return !(ec.tryOffset <= targetOffset && targetOffset < ec.tryOffset + ec.tryLength);
        }
        ++index;
    }
    return false;
}

static bool IsLeaveInTryBlock(const std::vector<metadata::ExceptionClause>& clauses, uint32_t leaveOffset)
{
    for (const metadata::ExceptionClause& ec : clauses)
    {
        if (ec.tryOffset <= leaveOffset && leaveOffset < ec.tryOffset + ec.tryLength)
            return true;
        if (ec.handlerOffsets <= leaveOffset && leaveOffset < ec.handlerOffsets + ec.handlerLength)
            return false;
    }
    return false;
}

void MethodIR::AddLeave(uint32_t nextOffset, int32_t targetOffset)
{
    uint32_t targetIlOffset = (uint32_t)((int32_t)nextOffset + targetOffset);
    BasicBlock* targetBB = GetBranchTargetBB(targetIlOffset);
    ClearEvalStack();

    uint16_t firstHandlerIndex = 0;
    uint32_t leaveOffset = _curILOffset;
    InstructionData* inst;
    if (FindFirstLeaveFinallyIndex(_body.exceptionClauses, leaveOffset, targetIlOffset, firstHandlerIndex))
    {
        inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LeaveTryWithFinally, 3);
        inst->GetArg(0).SetU32(firstHandlerIndex);
        inst->GetArg(1).SetU32(1);
        inst->GetArg(2).SetPtr(targetBB);
    }
    else if (!IsLeaveInTryBlock(_body.exceptionClauses, leaveOffset))
    {
        inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::LeaveCatchWithoutFinally, 1);
        inst->GetArg(0).SetPtr(targetBB);
    }
    else
    {
        inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Br, 1);
        inst->GetArg(0).SetPtr(targetBB);
    }
    SetupTargetBranchEvalStack(targetBB);
}

void MethodIR::AddArgList()
{
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::Arglist, 2);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddLocAlloc()
{
    EvalStackVariable* size = PopEvalStack();
    if (!size->IsI32OrNativeInt())
        RaiseTransformException("AddLocAlloc");
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    ir::OpcodeEnum op = HYBRIDCLR_ARCH_64 && size->reduceType == EvalStackReduceDataType::RefOrPtr
        ? ir::OpcodeEnum::LocAllocU8 : ir::OpcodeEnum::LocAllocU4;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 2);
    BindVariableToInstArgData(inst->GetSrc(), size);
    BindVariableToInstArgData(inst->GetDst(), dst);
}

void MethodIR::AddCpBlk()
{
    InsertMemoryBarrier(false);
    EvalStackVariable* size = PopEvalStack();
    EvalStackVariable* srcAddr = PopEvalStack();
    EvalStackVariable* dstAddr = PopEvalStack();
    if (size->IsNotI32AndNativeInt() || srcAddr->IsNotReference() || dstAddr->IsNotReference())
        RaiseTransformException("AddCpBlk");
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CpBlk, 3);
    BindVariableToInstArgData(inst->GetArg(0), dstAddr);
    BindVariableToInstArgData(inst->GetArg(1), srcAddr);
    BindVariableToInstArgData(inst->GetArg(2), size);
    InsertMemoryBarrier(true);
}

void MethodIR::AddInitBlk()
{
    InsertMemoryBarrier();
    EvalStackVariable* size = PopEvalStack();
    EvalStackVariable* value = PopEvalStack();
    EvalStackVariable* dstAddr = PopEvalStack();
    if (size->IsNotI32AndNativeInt() || value->IsNotI32AndNativeInt() || dstAddr->IsNotReference())
        RaiseTransformException("AddInitBlk");
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::InitBlk, 3);
    BindVariableToInstArgData(inst->GetArg(0), dstAddr);
    BindVariableToInstArgData(inst->GetArg(1), value);
    BindVariableToInstArgData(inst->GetArg(2), size);
}

void MethodIR::AddSizeOf(const Il2CppType* type)
{
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(type);
    uint32_t size = desc.byteSize;
    AddLdcI4((int32_t)size);
}

void MethodIR::InsertMemoryBarrier(bool resetFlags)
{
    if ((uint32_t)_ilPrefix & (uint32_t)PrefixFlags::Volatile)
    {
        CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::MemoryBarrier, 0);
        if (resetFlags)
        {
            _ilPrefix = (PrefixFlags)(((uint32_t)_ilPrefix) & ~((uint32_t)PrefixFlags::Volatile));
        }
    }
}

inline uint32_t GetInstructionSize(ir::OpcodeEnum opcode)
{
    return ir::g_instructionMetaInfos[(uint32_t)opcode].instructionSize;
}

uint32_t MethodIR::BuildInstructionIROffsets()
{
    uint32_t irOffset = 0;
    if (_basicBlocks.empty())
        return 0;
    for (BasicBlock* bb = _basicBlocks[0]; bb; bb = bb->nextBlock)
    {
        bb->irOffset = irOffset;
        for (InstructionData* inst : bb->insts)
        {
            inst->SetIrOffset(irOffset);
            irOffset += GetInstructionSize(inst->GetOpcode());
        }
    }
    return irOffset;
}

void MethodIR::ReplaceAllInstructionTargetWithOffset()
{
    for (ReplaceTargetParamInfo& info : _replaceTargetParamInfos)
    {
        InstructionData* inst = info.inst;
        InstArgData* arg = info.arg;
        if (info.isTargets)
        {
            TargetsInfo* targetsInfo = arg->GetTargets();
            // Append [count, rel0..] as int32s; pad so block starts at 4-byte aligned offset.
            // IR.targets stores the byte offset into ownedDatas (not resolveDatas).
            {
                const size_t alignedSize = (_ownedDatasBuilder.size() + 3) & ~size_t(3);
                if (alignedSize != _ownedDatasBuilder.size())
                    _ownedDatasBuilder.resize_initialized(alignedSize, 0);
            }
            const size_t blockBytes = (size_t)(targetsInfo->count + 1) * sizeof(int32_t);
            if (_ownedDatasBuilder.size() > (size_t)UINT32_MAX - blockBytes)
                RaiseTransformException("ownedDatas exceeds uint32");
            const uint32_t byteOffset = (uint32_t)_ownedDatasBuilder.size();
            IL2CPP_ASSERT((byteOffset % 4) == 0);
            const size_t oldSize = _ownedDatasBuilder.size();
            _ownedDatasBuilder.resize_uninitialized(oldSize + blockBytes);
            int32_t* block = (int32_t*)(_ownedDatasBuilder.data() + oldSize);
            block[0] = (int32_t)targetsInfo->count;
            for (size_t j = 0; j < targetsInfo->count; j++)
                block[j + 1] = targetsInfo->targets[j]->GetRelativeInstructionOffset(inst->GetIrOffset());
            arg->SetU32(byteOffset);
        }
        else
        {
            int32_t relativeOffset = arg->GetTarget()->GetRelativeInstructionOffset(inst->GetIrOffset());
            arg->SetI32(relativeOffset);
        }
    }
}

void MethodIR::FinalizeOwnedDatas(InterpMethodInfo* result)
{
    if (_ownedDatasBuilder.empty())
    {
        IL2CPP_ASSERT(result->GetOwnedDatas() == nullptr);
        return;
    }
    uint8_t* owned = result->GetOwnedDatas();
    IL2CPP_ASSERT(owned);
    std::memcpy(owned, _ownedDatasBuilder.data(), _ownedDatasBuilder.size());
}

void MethodIR::BindVariableToInstArgData(InstArgData* argData, const EvalStackVariable* variable)
{
    IL2CPP_ASSERT(argData && variable);
    argData->SetVariable(variable);
    _variableArgs.push_back(argData);
}

void MethodIR::BindResolvedData(InstArgData* argData, void* ptr)
{
    IL2CPP_ASSERT(argData);
    argData->SetPtr(ptr);
    _resolvedDataArgs.push_back(argData);
}

void MethodIR::ReplaceAllInstructionVariableWithOffset()
{
    for (InstArgData* arg : _variableArgs)
    {
        const EvalStackVariable* v = arg->GetVariable();
        IL2CPP_ASSERT(v && v->evalStackOffset != kEvalStackVariableInvalidOffset);
        // stack params encode as u8 (_S) / u16 (standard & long); never wider for now.
        if (v->evalStackOffset > (uint32_t)UINT16_MAX)
            RaiseTransformException("eval stack offset exceeds uint16");
        arg->SetU32(v->evalStackOffset);
    }
}

void MethodIR::BindArgIdxsToInstArgData(InstArgData* argData, ArgIdxsInfo* info)
{
    IL2CPP_ASSERT(argData && info);
    argData->SetArgIdxs(info);
    _argIdxsArgs.push_back(argData);
}

void MethodIR::ReplaceAllInstructionArgIdxsWithOffset()
{
    for (InstArgData* arg : _argIdxsArgs)
    {
        ArgIdxsInfo* info = arg->GetArgIdxs();
        IL2CPP_ASSERT(info);
        il2cpp::utils::dynamic_array<uint16_t> offsets;
        offsets.resize_initialized(info->count, (uint16_t)0);
        for (uint32_t i = 0; i < info->count; ++i)
        {
            if (info->vars[i] == nullptr)
                continue;
            IL2CPP_ASSERT(info->vars[i]->evalStackOffset != kEvalStackVariableInvalidOffset);
            if (info->vars[i]->evalStackOffset > (uint32_t)UINT16_MAX)
                RaiseTransformException("arg idxs eval stack offset exceeds uint16");
            offsets[i] = (uint16_t)info->vars[i]->evalStackOffset;
        }
        uint16_t* interned = ArgIdxsPool::Intern(info->count > 0 ? offsets.data() : nullptr, info->count, info->forceAtLeastOneSlot);
        BindResolvedData(arg, interned);
    }
}

bool MethodIR::AssignResolvedDataIndices()
{
    // Layout has pruned dead bindings, and call argument tables have been interned.
    // Assign indices in live binding order so only pointers referenced by live IR are copied.
    std::unordered_map<void*, uint32_t> indices;
    for (InstArgData* arg : _resolvedDataArgs)
    {
        void* ptr = arg->GetPtr();
        const uint32_t nextIndex = static_cast<uint32_t>(_resolvedDataUniquePtrs.size());
        const auto inserted = indices.emplace(ptr, nextIndex);
        if (inserted.second)
        {
            // The IMI header stores the count as uint16_t.
            if (nextIndex == UINT16_MAX)
                return false;
            _resolvedDataUniquePtrs.push_back(ptr);
        }
        arg->SetU32(inserted.first->second);
    }
    return true;
}

void MethodIR::FinalizeResolvedData(InterpMethodInfo* result)
{
    if (_resolvedDataUniquePtrs.empty())
    {
        IL2CPP_ASSERT(result->GetResolveDatas() == nullptr);
        return;
    }

    void** resolveDatas = result->GetResolveDatas();
    IL2CPP_ASSERT(resolveDatas);
    std::memcpy(resolveDatas, _resolvedDataUniquePtrs.data(), _resolvedDataUniquePtrs.size() * sizeof(void*));
}

void MethodIR::BuildInstructionBytes(uint32_t totalInstructionSize, uint32_t* words)
{
    IL2CPP_ASSERT(words || totalInstructionSize == 0);
    (void)totalInstructionSize;
    for (BasicBlock* bb = _basicBlocks[0]; bb; bb = bb->nextBlock)
    {
        for (InstructionData* inst : bb->insts)
        {
            uint32_t* ptrInst = words + inst->GetIrOffset() / kInstructionGranularity;
            ir::WriteInstructionToBytes(ptrInst, inst);
        }
    }
}

void MethodIR::SetupDebugInfo(InterpMethodInfo* imi)
{
    metadata::PdbSymbolStore* pdbImage = _image->GetPDBImage();
    if (pdbImage == nullptr || imi == nullptr)
        return;
    il2cpp::utils::dynamic_array<metadata::ILMapper> ilMappers;
    ilMappers.reserve(_body.codeSize / 4);
    for (BasicBlock* bb = _basicBlocks[0]; bb; bb = bb->nextBlock)
    {
        for (InstructionData* inst : bb->insts)
        {
            metadata::ILMapper ilMapper = {inst->GetIrOffset(), inst->GetIlOffset()};
            ilMappers.push_back(ilMapper);
        }
    }
    pdbImage->SetMethodDebugInfo(_methodInfo, imi, ilMappers);
}

InterpMethodInfo* MethodIR::AllocateInterpMethodInfoSlab(uint32_t codeByteSize)
{
    const uint32_t argCount = (uint32_t)_args.size();
    const uint32_t resolveCount = (uint32_t)_resolvedDataUniquePtrs.size();
    const uint32_t ownedBytes = (uint32_t)_ownedDatasBuilder.size();
    const uint32_t exClauseCount = (uint32_t)_body.exceptionClauses.size();
    const uint32_t argStackObjectSize = _totalArgStackObjectSize;
    const uint32_t maxStackSize = _maxEvalStackSize;
    const uint32_t evalStackBaseOffset = _totalArgAndLocalStackObjectSize;
    const uint32_t retStackObjectSize =
        _isVoidReturn ? 0 : (uint32_t)InterpreterUtil::GetTypeArgDesc(_methodInfo->return_type).stackObjectSize;
    const bool initLocals = NeedInitLocals();

    if (argCount > 255u)
        utils::ExceptionUtil::RaiseExecutionEngineException("InterpMethodInfo: argCount exceeds uint8");

    if (resolveCount > (uint32_t)UINT16_MAX || argStackObjectSize > (uint32_t)UINT16_MAX || maxStackSize > (uint32_t)UINT16_MAX ||
        evalStackBaseOffset > (uint32_t)UINT16_MAX || retStackObjectSize > (uint32_t)UINT16_MAX || exClauseCount > (uint32_t)UINT16_MAX)
    {
        utils::ExceptionUtil::RaiseExecutionEngineException("InterpMethodInfo fat field exceeds uint16");
    }
    const size_t headerSize = sizeof(InterpMethodInfo);
    const InterpMethodInfo::SectionLayout layout =
        InterpMethodInfo::ComputeSectionLayout(headerSize, codeByteSize, argCount, resolveCount, ownedBytes, exClauseCount);

    // On 32-bit targets an oversized layout can already have wrapped in size_t.
    const uint64_t payloadBytes = uint64_t(headerSize) + codeByteSize + ownedBytes
        + argCount * sizeof(MethodArgDesc) + resolveCount * sizeof(void*) + exClauseCount * sizeof(InterpExceptionClause);
    if (layout.totalBytes < payloadBytes || layout.totalBytes > UINT32_MAX)
        utils::ExceptionUtil::RaiseExecutionEngineException("InterpMethodInfo slab exceeds uint32");
    uint8_t* slab = (uint8_t*)HYBRIDCLR_MALLOC(layout.totalBytes);
    if (!slab)
    {
        il2cpp::vm::Exception::RaiseOutOfMemoryException();
    }
    std::memset(slab, 0, headerSize);
    InterpMethodInfo* result = reinterpret_cast<InterpMethodInfo*>(slab);

    result->initLocals = initLocals;
    result->argCount = (uint8_t)argCount;
    result->retStackObjectSize = (uint16_t)retStackObjectSize;
    result->resolveCount = (uint16_t)resolveCount;
    result->exClauseCount = (uint16_t)exClauseCount;
    result->argStackObjectSize = (uint16_t)argStackObjectSize;
    result->maxStackSize = (uint16_t)maxStackSize;
    result->evalStackBaseOffset = (uint16_t)evalStackBaseOffset;
    result->codeLength = codeByteSize;
    IL2CPP_ASSERT(layout.argsOff == 0 || (layout.argsOff % 4) == 0);
    IL2CPP_ASSERT(layout.resolveOff == 0 || (layout.resolveOff % 4) == 0);
    IL2CPP_ASSERT(layout.ownedOff == 0 || (layout.ownedOff % 4) == 0);
    IL2CPP_ASSERT(layout.exOff == 0 || (layout.exOff % 4) == 0);
    result->argsOffset = (uint32_t)layout.argsOff;
    result->resolveOffset = (uint32_t)layout.resolveOff;
    result->ownedOffset = (uint32_t)layout.ownedOff;
    result->exClausesOffset = (uint32_t)(exClauseCount ? layout.exOff : layout.totalBytes);

    result->SetSlabBytes((uint32_t)layout.totalBytes);
    HYBRIDCLR_INTERNAL_PROFILER_RECORD_ALLOC(profiler::MemoryTag::ImiSlab, (int64_t)layout.totalBytes);
    return result;
}

void MethodIR::FillMethodArgDescs(InterpMethodInfo* result)
{
    MethodArgDesc* args = result->GetArgs();
    if (!args)
        return;
    for (size_t i = 0; i < _args.size(); i++)
    {
        const Il2CppType* argType = _args[i]->type;
        TypeDesc typeDesc = InterpreterUtil::GetTypeArgDesc(argType);
        MethodArgDesc& argDesc = args[i];
        argDesc.type = typeDesc.type;
        IL2CPP_ASSERT(typeDesc.stackObjectSize < 0x10000);
        argDesc.stackObjectSize = (uint16_t)typeDesc.stackObjectSize;
        argDesc.passbyValWhenInvoke = argType->byref || !metadata::MetadataUtil::IsValueTypeIgnoreByRef(argType);
    }
}

void MethodIR::FillExceptionClauses(InterpMethodInfo* result)
{
    const InterpExceptionClause* exBase = result->GetExClauses();
    if (!exBase)
        return;

    IL2CPP_ASSERT(result->GetExClauseCount() == (uint32_t)_body.exceptionClauses.size());
    InterpExceptionClause* exClauses = const_cast<InterpExceptionClause*>(exBase);
    for (size_t i = 0; i < _body.exceptionClauses.size(); i++)
    {
        const metadata::ExceptionClause& rawExClause = _body.exceptionClauses[i];
        InterpExceptionClause& interpExClause = exClauses[i];
        interpExClause.flags = rawExClause.flags;
        // Exception offsets are InstructionWord indices (same unit as ip - ipBase).
        interpExClause.tryBeginOffset = CheckAndGetIROffsetByILOffset(rawExClause.tryOffset) / kInstructionGranularity;
        interpExClause.tryEndOffset = CheckAndGetIROffsetByILOffset(rawExClause.tryOffset + rawExClause.tryLength) / kInstructionGranularity;
        interpExClause.handlerBeginOffset = CheckAndGetIROffsetByILOffset(rawExClause.handlerOffsets) / kInstructionGranularity;
        interpExClause.handlerEndOffset = CheckAndGetIROffsetByILOffset(rawExClause.handlerOffsets + rawExClause.handlerLength) / kInstructionGranularity;
        if (rawExClause.flags == metadata::CorILExceptionClauseType::Filter)
        {
            interpExClause.filterBeginOffset = CheckAndGetIROffsetByILOffset(rawExClause.classTokenOrFilterOffset) / kInstructionGranularity;
            interpExClause.exKlass = nullptr;
        }
        else if (rawExClause.flags == metadata::CorILExceptionClauseType::Exception)
        {
            interpExClause.filterBeginOffset = 0;
            interpExClause.exKlass =
                _image->GetClassFromToken(_tokenCache, rawExClause.classTokenOrFilterOffset, _klassContainer, _methodContainer, _genericContext);
        }
        else
        {
            interpExClause.filterBeginOffset = 0;
            interpExClause.exKlass = nullptr;
        }
    }
}

InterpMethodInfo* MethodIR::BuildInterpMethodInfo()
{
    uint32_t totalInstructionSize = BuildInstructionIROffsets();
    ReplaceAllInstructionTargetWithOffset();
    ReplaceAllInstructionVariableWithOffset();
    ReplaceAllInstructionArgIdxsWithOffset();

    if (!AssignResolvedDataIndices())
    {
        utils::ExceptionUtil::RaiseExecutionEngineException("resolveDatas: method unique pointers exceed UINT16_MAX");
    }

    InterpMethodInfo* result = AllocateInterpMethodInfoSlab(totalInstructionSize);

    const auto freeUnpublished = [](InterpMethodInfo* imi)
    {
        HYBRIDCLR_INTERNAL_PROFILER_RECORD_FREE(profiler::MemoryTag::ImiSlab, (int64_t)imi->GetSlabBytes());
        HYBRIDCLR_FREE(imi);
    };
    std::unique_ptr<InterpMethodInfo, decltype(freeUnpublished)> owner(result, freeUnpublished);
    FillMethodArgDescs(result);
    FinalizeOwnedDatas(result);
    FinalizeResolvedData(result);
    FillExceptionClauses(result);

    InstructionWord* codes = result->GetCodes();
    if (codes)
        BuildInstructionBytes(totalInstructionSize, (uint32_t*)codes);
    IRDiagnostics::Dump(_methodInfo, *result, _basicBlocks[0]);
    SetupDebugInfo(result);
    profiler::Profiler::NoteImiCreated(result);
    return owner.release();
}

void MethodIR::TransfromBody()
{
    const uint8_t* codesBegin = _body.ilcodes;
    for (; _curBlock;)
    {
        BasicBlock* bb = _curBlock;
        BasicBlockEmitState& emit = EmitOf(bb);
        IL2CPP_ASSERT(!emit.visited);
        emit.visited = true;
        IL2CPP_ASSERT(emit.curEvalStack.IsEmpty());
        if (!emit.inEvalStack.IsEmpty())
            emit.curEvalStack.PushAll(emit.inEvalStack);
        emit.initedEvalStack = true;
        for (uint32_t ilOffsetCur = emit.ilOffsetBegin; ilOffsetCur < emit.ilOffsetEnd;)
        {
            _curILOffset = ilOffsetCur;
            if (_notResetILPrefixAfterCurIL)
                _notResetILPrefixAfterCurIL = false;
            else
                ResetILPrefix();
            OpcodeValue opcode = (OpcodeValue) * (codesBegin + ilOffsetCur);
            switch (opcode)
            {
            case OpcodeValue::NOP:
            {
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::BREAK:
            {
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDARG_0:
            {
                AddLdArg(0);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDARG_1:
            {
                AddLdArg(1);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDARG_2:
            {
                AddLdArg(2);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDARG_3:
            {
                AddLdArg(3);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDLOC_0:
            {
                AddLdLoc(0);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDLOC_1:
            {
                AddLdLoc(1);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDLOC_2:
            {
                AddLdLoc(2);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDLOC_3:
            {
                AddLdLoc(3);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STLOC_0:
            {
                AddStLoc(0);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STLOC_1:
            {
                AddStLoc(1);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STLOC_2:
            {
                AddStLoc(2);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STLOC_3:
            {
                AddStLoc(3);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDNULL:
            {
                AddLdNull();
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDC_I4_M1:
            {
                AddLdcI4(-1);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDC_I4_0:
            {
                AddLdcI4(0);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDC_I4_1:
            {
                AddLdcI4(1);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDC_I4_2:
            {
                AddLdcI4(2);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDC_I4_3:
            {
                AddLdcI4(3);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDC_I4_4:
            {
                AddLdcI4(4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDC_I4_5:
            {
                AddLdcI4(5);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDC_I4_6:
            {
                AddLdcI4(6);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDC_I4_7:
            {
                AddLdcI4(7);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDC_I4_8:
            {
                AddLdcI4(8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::DUP:
            {
                AddDup();
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::POP:
            {
                PopEvalStack();
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::RET:
            {
                AddRet();
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_I1:
            {
                AddLdInd(LdIndKind::I1);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_U1:
            {
                AddLdInd(LdIndKind::U1);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_I2:
            {
                AddLdInd(LdIndKind::I2);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_U2:
            {
                AddLdInd(LdIndKind::U2);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_I4:
            {
                AddLdInd(LdIndKind::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_U4:
            {
                AddLdInd(LdIndKind::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_I8:
            {
                AddLdInd(LdIndKind::I8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_I:
            {
                AddLdInd(LdIndKind::Ref);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_R4:
            {
                AddLdInd(LdIndKind::R4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_R8:
            {
                AddLdInd(LdIndKind::R8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDIND_REF:
            {
                AddLdInd(LdIndKind::Ref);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STIND_REF:
            {
                AddStInd(StIndKind::Ref);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STIND_I1:
            {
                AddStInd(StIndKind::I1);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STIND_I2:
            {
                AddStInd(StIndKind::I2);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STIND_I4:
            {
                AddStInd(StIndKind::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STIND_I8:
            {
                AddStInd(StIndKind::I8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STIND_R4:
            {
                AddStInd(StIndKind::R4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STIND_R8:
            {
                AddStInd(StIndKind::R8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STIND_I:
            {
                AddStInd(StIndKind::I);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::ADD:
            {
                AddBinArithOp(BinArithOpKind::Add);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::SUB:
            {
                AddBinArithOp(BinArithOpKind::Sub);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::MUL:
            {
                AddBinArithOp(BinArithOpKind::Mul);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::DIV:
            {
                AddBinArithOp(BinArithOpKind::Div);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::DIV_UN:
            {
                AddBinArithOp(BinArithOpKind::DivUn);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::REM:
            {
                AddBinArithOp(BinArithOpKind::Rem);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::REM_UN:
            {
                AddBinArithOp(BinArithOpKind::RemUn);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::AND:
            {
                AddBinBitOp(BinBitOpKind::And);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::OR:
            {
                AddBinBitOp(BinBitOpKind::Or);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::XOR:
            {
                AddBinBitOp(BinBitOpKind::Xor);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::SHL:
            {
                AddBitShiftOp(BitShiftOpKind::Shl);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::SHR:
            {
                AddBitShiftOp(BitShiftOpKind::Shr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::SHR_UN:
            {
                AddBitShiftOp(BitShiftOpKind::ShrUn);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::NEG:
            {
                AddNeg();
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::NOT:
            {
                AddNot();
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_I1:
            {
                AddConv(ConvOpKind::ConvI1, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_I2:
            {
                AddConv(ConvOpKind::ConvI2, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_I4:
            {
                AddConv(ConvOpKind::ConvI4, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_I8:
            {
                AddConv(ConvOpKind::ConvI8, EvalStackReduceDataType::I8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_R4:
            {
                AddConv(ConvOpKind::ConvR4, EvalStackReduceDataType::R4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_R8:
            {
                AddConv(ConvOpKind::ConvR8, EvalStackReduceDataType::R8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_U4:
            {
                AddConv(ConvOpKind::ConvU4, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_U8:
            {
                AddConv(ConvOpKind::ConvU8, EvalStackReduceDataType::I8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_R_UN:
            {
                AddConv(ConvOpKind::ConvR8, EvalStackReduceDataType::R8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::THROW:
            {
                AddThrow();
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDLEN:
            {
                AddLdLen();
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_I1:
            {
                AddLdElem(LdElemKind::I1, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_U1:
            {
                AddLdElem(LdElemKind::U1, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_I2:
            {
                AddLdElem(LdElemKind::I2, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_U2:
            {
                AddLdElem(LdElemKind::U2, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_I4:
            {
                AddLdElem(LdElemKind::I4, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_U4:
            {
                AddLdElem(LdElemKind::I4, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_I8:
            {
                AddLdElem(LdElemKind::I8, EvalStackReduceDataType::I8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_I:
            {
                AddLdElem(LdElemKind::I, EvalStackReduceDataType::RefOrPtr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_R4:
            {
                AddLdElem(LdElemKind::R4, EvalStackReduceDataType::R4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_R8:
            {
                AddLdElem(LdElemKind::R8, EvalStackReduceDataType::R8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::LDELEM_REF:
            {
                AddLdElem(LdElemKind::Ref, EvalStackReduceDataType::RefOrPtr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STELEM_I:
            {
                AddStElem(StElemKind::I, EvalStackReduceDataType::RefOrPtr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STELEM_I1:
            {
                AddStElem(StElemKind::I1, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STELEM_I2:
            {
                AddStElem(StElemKind::I2, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STELEM_I4:
            {
                AddStElem(StElemKind::I4, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STELEM_I8:
            {
                AddStElem(StElemKind::I8, EvalStackReduceDataType::I8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STELEM_R4:
            {
                AddStElem(StElemKind::R4, EvalStackReduceDataType::R4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STELEM_R8:
            {
                AddStElem(StElemKind::R8, EvalStackReduceDataType::R8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::STELEM_REF:
            {
                AddStElem(StElemKind::Ref, EvalStackReduceDataType::RefOrPtr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CKFINITE:
            {
                AddCkfinite();
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_U2:
            {
                AddConv(ConvOpKind::ConvU2, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_U1:
            {
                AddConv(ConvOpKind::ConvU1, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_I:
            {
                AddConv(ConvOpKind::ConvI, EvalStackReduceDataType::RefOrPtr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_I:
            {
                AddConv(ConvOpKind::ConvOvfI, EvalStackReduceDataType::RefOrPtr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_U:
            {
                AddConv(ConvOpKind::ConvOvfU, EvalStackReduceDataType::RefOrPtr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::ADD_OVF:
            {
                AddBinArithOp(BinArithOpKind::AddOvf);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::ADD_OVF_UN:
            {
                AddBinArithOp(BinArithOpKind::AddOvfUn);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::MUL_OVF:
            {
                AddBinArithOp(BinArithOpKind::MulOvf);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::MUL_OVF_UN:
            {
                AddBinArithOp(BinArithOpKind::MulOvfUn);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::SUB_OVF:
            {
                AddBinArithOp(BinArithOpKind::SubOvf);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::SUB_OVF_UN:
            {
                AddBinArithOp(BinArithOpKind::SubOvfUn);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::ENDFINALLY:
            {
                AddEndFinally();
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_U:
            {
                AddConv(ConvOpKind::ConvU, EvalStackReduceDataType::RefOrPtr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_I1_UN:
            {
                AddConv(ConvOpKind::ConvOvfI1Un, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_U1_UN:
            {
                AddConv(ConvOpKind::ConvOvfU1Un, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_I2_UN:
            {
                AddConv(ConvOpKind::ConvOvfI2Un, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_U2_UN:
            {
                AddConv(ConvOpKind::ConvOvfU2Un, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_I4_UN:
            {
                AddConv(ConvOpKind::ConvOvfI4Un, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_U4_UN:
            {
                AddConv(ConvOpKind::ConvOvfU4Un, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_I8_UN:
            {
                AddConv(ConvOpKind::ConvOvfI8Un, EvalStackReduceDataType::I8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_U8_UN:
            {
                AddConv(ConvOpKind::ConvOvfU8Un, EvalStackReduceDataType::I8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_I_UN:
            {
                AddConv(ConvOpKind::ConvOvfIUn, EvalStackReduceDataType::RefOrPtr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_U_UN:
            {
                AddConv(ConvOpKind::ConvOvfUUn, EvalStackReduceDataType::RefOrPtr);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_I1:
            {
                AddConv(ConvOpKind::ConvOvfI1, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_U1:
            {
                AddConv(ConvOpKind::ConvOvfU1, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_I2:
            {
                AddConv(ConvOpKind::ConvOvfI2, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_U2:
            {
                AddConv(ConvOpKind::ConvOvfU2, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_I4:
            {
                AddConv(ConvOpKind::ConvOvfI4, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_U4:
            {
                AddConv(ConvOpKind::ConvOvfU4, EvalStackReduceDataType::I4);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_I8:
            {
                AddConv(ConvOpKind::ConvOvfI8, EvalStackReduceDataType::I8);
                ilOffsetCur += 1;
                break;
            }
            case OpcodeValue::CONV_OVF_U8:
            {
                AddConv(ConvOpKind::ConvOvfU8, EvalStackReduceDataType::I8);
                ilOffsetCur += 1;
                break;
            }

            case OpcodeValue::LDARG_S:
            {
                uint8_t argIdx = *(codesBegin + ilOffsetCur + 1);
                AddLdArg(argIdx);
                ilOffsetCur += 2;
                break;
            }
            case OpcodeValue::LDARGA_S:
            {
                uint8_t argIdx = *(codesBegin + ilOffsetCur + 1);
                AddLdArga(argIdx);
                ilOffsetCur += 2;
                break;
            }
            case OpcodeValue::STARG_S:
            {
                uint8_t argIdx = *(codesBegin + ilOffsetCur + 1);
                AddStArg(argIdx);
                ilOffsetCur += 2;
                break;
            }
            case OpcodeValue::LDLOC_S:
            {
                uint8_t localIdx = *(codesBegin + ilOffsetCur + 1);
                AddLdLoc(localIdx);
                ilOffsetCur += 2;
                break;
            }
            case OpcodeValue::LDLOCA_S:
            {
                uint8_t localIdx = *(codesBegin + ilOffsetCur + 1);
                AddLdLoca(localIdx);
                ilOffsetCur += 2;
                break;
            }
            case OpcodeValue::STLOC_S:
            {
                uint8_t localIdx = *(codesBegin + ilOffsetCur + 1);
                AddStLoc(localIdx);
                ilOffsetCur += 2;
                break;
            }
            case OpcodeValue::LDC_I4_S:
            {
                int32_t value = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                AddLdcI4(value);
                ilOffsetCur += 2;
                break;
            }
            case OpcodeValue::LDC_I4:
            {
                int32_t value = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdcI4(value);
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDC_I8:
            {
                int64_t value = utils::ByteOrder::GetI8LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdcI8(value);
                ilOffsetCur += 9;
                break;
            }
            case OpcodeValue::LDC_R4:
            {
                int32_t bits = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                float value;
                std::memcpy(&value, &bits, sizeof(value));
                AddLdcR4(value);
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDC_R8:
            {
                int64_t bits = utils::ByteOrder::GetI8LittleEndian(codesBegin + ilOffsetCur + 1);
                double value;
                std::memcpy(&value, &bits, sizeof(value));
                AddLdcR8(value);
                ilOffsetCur += 9;
                break;
            }
            case OpcodeValue::JMP:
            {
                RaiseTransformException("JMP not supported");
                break;
            }
            case OpcodeValue::CALL:
            {
                uint32_t methodToken = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddCall(GetMethodFromToken(methodToken));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::CALLI:
            {
                uint32_t sigToken = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                metadata::ResolveStandAloneMethodSig methodSig;
                _image->GetStandAloneMethodSigFromToken(sigToken, _klassContainer, _methodContainer, _genericContext, methodSig);
                AddCalli(methodSig);
                ilOffsetCur += 5;
                break;
            }

            case OpcodeValue::BR_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddBr(ilOffsetCur, targetByte);
                break;
            }
            case OpcodeValue::BRFALSE_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddBrTrueOrFalse(ilOffsetCur, targetByte, false);
                break;
            }
            case OpcodeValue::BRTRUE_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddBrTrueOrFalse(ilOffsetCur, targetByte, true);
                break;
            }
            case OpcodeValue::BEQ_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddConditionBranch(ilOffsetCur, targetByte, CondBranchKind::Beq);
                break;
            }
            case OpcodeValue::BGE_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddConditionBranch(ilOffsetCur, targetByte, CondBranchKind::Bge);
                break;
            }
            case OpcodeValue::BGT_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddConditionBranch(ilOffsetCur, targetByte, CondBranchKind::Bgt);
                break;
            }
            case OpcodeValue::BLE_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddConditionBranch(ilOffsetCur, targetByte, CondBranchKind::Ble);
                break;
            }
            case OpcodeValue::BLT_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddConditionBranch(ilOffsetCur, targetByte, CondBranchKind::Blt);
                break;
            }
            case OpcodeValue::BNE_UN_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddConditionBranch(ilOffsetCur, targetByte, CondBranchKind::BneUn);
                break;
            }
            case OpcodeValue::BGE_UN_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddConditionBranch(ilOffsetCur, targetByte, CondBranchKind::BgeUn);
                break;
            }
            case OpcodeValue::BGT_UN_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddConditionBranch(ilOffsetCur, targetByte, CondBranchKind::BgtUn);
                break;
            }
            case OpcodeValue::BLE_UN_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddConditionBranch(ilOffsetCur, targetByte, CondBranchKind::BleUn);
                break;
            }
            case OpcodeValue::BLT_UN_S:
            {
                int8_t targetByte = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddConditionBranch(ilOffsetCur, targetByte, CondBranchKind::BltUn);
                break;
            }
            case OpcodeValue::BR:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddBr(ilOffsetCur, target);
                break;
            }
            case OpcodeValue::BRFALSE:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddBrTrueOrFalse(ilOffsetCur, target, false);
                break;
            }
            case OpcodeValue::BRTRUE:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddBrTrueOrFalse(ilOffsetCur, target, true);
                break;
            }
            case OpcodeValue::BEQ:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddConditionBranch(ilOffsetCur, target, CondBranchKind::Beq);
                break;
            }
            case OpcodeValue::BGE:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddConditionBranch(ilOffsetCur, target, CondBranchKind::Bge);
                break;
            }
            case OpcodeValue::BGT:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddConditionBranch(ilOffsetCur, target, CondBranchKind::Bgt);
                break;
            }
            case OpcodeValue::BLE:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddConditionBranch(ilOffsetCur, target, CondBranchKind::Ble);
                break;
            }
            case OpcodeValue::BLT:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddConditionBranch(ilOffsetCur, target, CondBranchKind::Blt);
                break;
            }
            case OpcodeValue::BNE_UN:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddConditionBranch(ilOffsetCur, target, CondBranchKind::BneUn);
                break;
            }
            case OpcodeValue::BGE_UN:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddConditionBranch(ilOffsetCur, target, CondBranchKind::BgeUn);
                break;
            }
            case OpcodeValue::BGT_UN:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddConditionBranch(ilOffsetCur, target, CondBranchKind::BgtUn);
                break;
            }
            case OpcodeValue::BLE_UN:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddConditionBranch(ilOffsetCur, target, CondBranchKind::BleUn);
                break;
            }
            case OpcodeValue::BLT_UN:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddConditionBranch(ilOffsetCur, target, CondBranchKind::BltUn);
                break;
            }
            case OpcodeValue::CALLVIRT:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddCallVirt(GetMethodFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::CPOBJ:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddCpObj(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDOBJ:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdObj(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDSTR:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdStr(TokenUtil::DecodeTokenRowIndex(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::NEWOBJ:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddNewObj(GetMethodFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::CASTCLASS:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddCastClass(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::ISINST:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddIsInst(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::UNBOX:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddUnbox(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDFLD:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdFld(GetFieldFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDFLDA:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdFlda(GetFieldFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::STFLD:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddStFld(GetFieldFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDSFLD:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdSFld(GetFieldFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDSFLDA:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdSFlda(GetFieldFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::STSFLD:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddStSFld(GetFieldFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::STOBJ:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddStObj(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::BOX:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddBox(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::NEWARR:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddNewArr(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDELEMA:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdElema(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDELEM:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdElemAny(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::STELEM:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddStElemAny(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::UNBOX_ANY:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddUnboxAny(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::REFANYVAL:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddRefAnyVal(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::MKREFANY:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddMkRefAny(GetClassFromToken(token));
                ilOffsetCur += 5;
                break;
            }
            case OpcodeValue::LDTOKEN:
            {
                uint32_t token = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                AddLdToken(token);
                ilOffsetCur += 5;
                break;
            }

            case OpcodeValue::SWITCH:
            {
                uint32_t caseCount = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                const void* casesBegin = codesBegin + ilOffsetCur;
                ilOffsetCur += caseCount * 4;
                if (ilOffsetCur > emit.ilOffsetEnd)
                    RaiseTransformException("switch exceeds basic block");
                AddSwitch(ilOffsetCur, casesBegin, caseCount);
                break;
            }
            case OpcodeValue::LEAVE:
            {
                int32_t target = utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 5;
                AddLeave(ilOffsetCur, target);
                break;
            }
            case OpcodeValue::LEAVE_S:
            {
                int8_t target = *(const int8_t*)(codesBegin + ilOffsetCur + 1);
                ilOffsetCur += 2;
                AddLeave(ilOffsetCur, target);
                break;
            }

            case OpcodeValue::UNUSED99:
            case OpcodeValue::UNUSED58:
            case OpcodeValue::UNUSED1:
            case OpcodeValue::UNUSED5:
            case OpcodeValue::UNUSED6:
            case OpcodeValue::UNUSED7:
            case OpcodeValue::UNUSED8:
            case OpcodeValue::UNUSED9:
            case OpcodeValue::UNUSED10:
            case OpcodeValue::UNUSED11:
            case OpcodeValue::UNUSED12:
            case OpcodeValue::UNUSED13:
            case OpcodeValue::UNUSED14:
            case OpcodeValue::UNUSED15:
            case OpcodeValue::UNUSED16:
            case OpcodeValue::UNUSED17:
            case OpcodeValue::UNUSED50:
            case OpcodeValue::UNUSED18:
            case OpcodeValue::UNUSED19:
            case OpcodeValue::UNUSED20:
            case OpcodeValue::UNUSED21:
            case OpcodeValue::UNUSED22:
            case OpcodeValue::UNUSED23:
            case OpcodeValue::UNUSED24:
            case OpcodeValue::UNUSED25:
            case OpcodeValue::UNUSED59:
            case OpcodeValue::UNUSED60:
            case OpcodeValue::UNUSED61:
            case OpcodeValue::UNUSED62:
            case OpcodeValue::UNUSED63:
            case OpcodeValue::UNUSED64:
            case OpcodeValue::UNUSED65:
            case OpcodeValue::UNUSED66:
            case OpcodeValue::UNUSED67:
            case OpcodeValue::UNUSED26:
            case OpcodeValue::UNUSED27:
            case OpcodeValue::UNUSED28:
            case OpcodeValue::UNUSED29:
            case OpcodeValue::UNUSED30:
            case OpcodeValue::UNUSED31:
            case OpcodeValue::UNUSED32:
            case OpcodeValue::UNUSED33:
            case OpcodeValue::UNUSED34:
            case OpcodeValue::UNUSED35:
            case OpcodeValue::UNUSED36:
            case OpcodeValue::UNUSED37:
            case OpcodeValue::UNUSED38:
            case OpcodeValue::UNUSED39:
            case OpcodeValue::UNUSED40:
            case OpcodeValue::UNUSED41:
            case OpcodeValue::UNUSED42:
            case OpcodeValue::UNUSED43:
            case OpcodeValue::UNUSED44:
            case OpcodeValue::UNUSED45:
            case OpcodeValue::UNUSED46:
            case OpcodeValue::UNUSED47:
            case OpcodeValue::UNUSED48:
            {
                RaiseTransformException("unused opcode");
                break;
            }

            case OpcodeValue::PREFIX7:
            case OpcodeValue::PREFIX6:
            case OpcodeValue::PREFIX5:
            case OpcodeValue::PREFIX4:
            case OpcodeValue::PREFIX3:
            case OpcodeValue::PREFIX2:
            case OpcodeValue::PREFIX1:
            {
                ilOffsetCur += 1;
                OpcodeValue extOpcode = (OpcodeValue) * (codesBegin + ilOffsetCur);
                switch (extOpcode)
                {
                case OpcodeValue::ARGLIST:
                {
                    AddArgList();
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::CEQ:
                {
                    AddBinCompareOp(BinCompareOpKind::Ceq);
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::CGT:
                {
                    AddBinCompareOp(BinCompareOpKind::Cgt);
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::CGT_UN:
                {
                    AddBinCompareOp(BinCompareOpKind::CgtUn);
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::CLT:
                {
                    AddBinCompareOp(BinCompareOpKind::Clt);
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::CLT_UN:
                {
                    AddBinCompareOp(BinCompareOpKind::CltUn);
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::LDFTN:
                {
                    uint32_t methodToken = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                    AddLdFtn(GetMethodFromToken(methodToken));
                    ilOffsetCur += 5;
                    break;
                }
                case OpcodeValue::LDVIRTFTN:
                {
                    uint32_t methodToken = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                    AddLdVirtFtn(GetMethodFromToken(methodToken));
                    ilOffsetCur += 5;
                    break;
                }
                case OpcodeValue::LDARG:
                {
                    uint16_t argIndex = utils::ByteOrder::GetU2LittleEndian(codesBegin + ilOffsetCur + 1);
                    AddLdArg(argIndex);
                    ilOffsetCur += 3;
                    break;
                }
                case OpcodeValue::LDARGA:
                {
                    uint16_t argIndex = utils::ByteOrder::GetU2LittleEndian(codesBegin + ilOffsetCur + 1);
                    AddLdArga(argIndex);
                    ilOffsetCur += 3;
                    break;
                }
                case OpcodeValue::STARG:
                {
                    uint16_t argIndex = utils::ByteOrder::GetU2LittleEndian(codesBegin + ilOffsetCur + 1);
                    AddStArg(argIndex);
                    ilOffsetCur += 3;
                    break;
                }
                case OpcodeValue::LDLOC:
                {
                    uint16_t locIndex = utils::ByteOrder::GetU2LittleEndian(codesBegin + ilOffsetCur + 1);
                    AddLdLoc(locIndex);
                    ilOffsetCur += 3;
                    break;
                }
                case OpcodeValue::LDLOCA:
                {
                    uint16_t locIndex = utils::ByteOrder::GetU2LittleEndian(codesBegin + ilOffsetCur + 1);
                    AddLdLoca(locIndex);
                    ilOffsetCur += 3;
                    break;
                }
                case OpcodeValue::STLOC:
                {
                    uint16_t locIndex = utils::ByteOrder::GetU2LittleEndian(codesBegin + ilOffsetCur + 1);
                    AddStLoc(locIndex);
                    ilOffsetCur += 3;
                    break;
                }
                case OpcodeValue::LOCALLOC:
                {
                    AddLocAlloc();
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::ENDFILTER:
                {
                    AddEndFilter();
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::UNALIGNED_:
                {
                    uint8_t alignment = *(codesBegin + ilOffsetCur + 1);
                    if (alignment != 1 && alignment != 2 && alignment != 4)
                        RaiseTransformException("invalid unaligned prefix");
                    AddPrefix(PrefixFlags::Unaligned);
                    ilOffsetCur += 2;
                    break;
                }
                case OpcodeValue::VOLATILE_:
                {
                    AddPrefix(PrefixFlags::Volatile);
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::TAIL_:
                {
                    SetPrefix(PrefixFlags::Tail);
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::INITOBJ:
                {
                    uint32_t typeToken = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                    AddInitObj(GetClassFromToken(typeToken));
                    ilOffsetCur += 5;
                    break;
                }
                case OpcodeValue::CONSTRAINED_:
                {
                    uint32_t typeToken = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                    SetConstrainedPrefix(GetClassFromToken(typeToken));
                    ilOffsetCur += 5;
                    break;
                }
                case OpcodeValue::CPBLK:
                {
                    AddCpBlk();
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::INITBLK:
                {
                    AddInitBlk();
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::NO_:
                {
                    uint8_t checkType = *(codesBegin + ilOffsetCur + 1);
                    if ((checkType & 0xF8) != 0)
                        RaiseTransformException("invalid no. prefix");
                    AddPrefix(PrefixFlags::No);
                    ilOffsetCur += 2;
                    break;
                }
                case OpcodeValue::RETHROW:
                {
                    AddRethrow();
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::SIZEOF:
                {
                    uint32_t typeToken = (uint32_t)utils::ByteOrder::GetI4LittleEndian(codesBegin + ilOffsetCur + 1);
                    AddSizeOf(GetTypeFromToken(typeToken));
                    ilOffsetCur += 5;
                    break;
                }
                case OpcodeValue::REFANYTYPE:
                {
                    AddRefAnyType();
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::READONLY_:
                {
                    AddPrefix(PrefixFlags::ReadOnly);
                    ilOffsetCur += 1;
                    break;
                }
                case OpcodeValue::UNUSED56:
                case OpcodeValue::UNUSED57:
                default:
                {
                    RaiseTransformException("unsupported PREFIX1 opcode");
                    break;
                }
                }
                break;
            }
            default:
            {
                RaiseTransformException("unsupported IL opcode");
                break;
            }
            }
        }
        // Branch operands have already been popped. The remaining eval stack
        // occupies a contiguous range of slots carried across normal exits.
        emit.outEvalStackTop = emit.curEvalStack.GetTotalEvalStackObjectSize();
        _curBlock = bb->nextBlock;
    }
}

} // namespace interp
} // namespace hybridclr
