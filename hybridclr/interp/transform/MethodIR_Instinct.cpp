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

#include <cstring>

#include "hybridclr/interp/MethodBridge.h"
#include "vm/Class.h"
#include "utils/Il2CppHashMap.h"

#include "../InterpreterUtil.h"
#include "../../Il2CppCompatibleDef.h"
#include "../../metadata/TokenUtil.h"
#include "../../metadata/MetadataIndex.h"
#include "../../metadata/MetadataUtil.h"
#include "../../metadata/MemberResolve.h"
#include "../../utils/UnorderedCollectionKeyTypes.h"

namespace hybridclr
{
namespace interp
{

namespace
{

using NamespaceAndNameAndMethod = utils::NamespaceAndNameAndMethod;
using NamespaceAndNameAndMethodHash = utils::NamespaceAndNameAndMethodHash;
using NamespaceAndNameAndMethodEquals = utils::NamespaceAndNameAndMethodEquals;
using NamespaceAndName = utils::NamespaceAndName;
using NamespaceAndNameHash = utils::NamespaceAndNameHash;
using NamespaceAndNameEquals = utils::NamespaceAndNameEquals;

using InstinctHandler = bool (MethodIR::*)(const MethodInfo* method);

struct InstinctHandlerInfo
{
    const char* namespaze;
    const char* name;
    const char* method;
    InstinctHandler handler;
};

struct CtorInstinctHandlerInfo
{
    const char* namespaze;
    const char* name;
    InstinctHandler handler;
};

typedef Il2CppHashMap<NamespaceAndNameAndMethod, InstinctHandler, NamespaceAndNameAndMethodHash, NamespaceAndNameAndMethodEquals> InstinctHandlerMap;
typedef Il2CppHashMap<NamespaceAndName, InstinctHandler, NamespaceAndNameHash, NamespaceAndNameEquals> CtorInstinctHandlerMap;

static InstinctHandlerMap s_instinctHandlerMap;
static CtorInstinctHandlerMap s_ctorInstinctHandlerMap;
static bool s_instinctHandlerMapInited = false;

} // namespace

void MethodIR::InitializeInstinctHandlers()
{
    if (s_instinctHandlerMapInited)
        return;

    // Must live in a member function so private IH_*/CIH_* addresses are accessible.
    static InstinctHandlerInfo s_instinctHandlerInfos[] = {
        {"System", "Object", ".ctor", &MethodIR::IH_Object_Ctor},
        {"System", "Nullable`1", ".ctor", &MethodIR::IH_Nullable_Ctor},
        {"System", "Nullable`1", "GetValueOrDefault", &MethodIR::IH_Nullable_GetValueOrDefault},
        {"System", "Nullable`1", "get_HasValue", &MethodIR::IH_Nullable_get_HasValue},
        {"System", "Nullable`1", "get_Value", &MethodIR::IH_Nullable_get_Value},
        {"System", "Array", "GetGenericValueImpl", &MethodIR::IH_Array_GetGenericValueImpl},
        {"System", "Array", "SetGenericValueImpl", &MethodIR::IH_Array_SetGenericValueImpl},
        {"System", "Array", "UnsafeMov", &MethodIR::IH_Array_UnsafeMov},
        {"System.Threading", "Interlocked", "CompareExchange", &MethodIR::IH_Interlocked_CompareExchange},
        {"System.Threading", "Interlocked", "Exchange", &MethodIR::IH_Interlocked_Exchange},
        {"System.Runtime.CompilerServices", "JitHelpers", "UnsafeEnumCast", &MethodIR::IH_JitHelpers_UnsafeEnumCast},
        {"System.Runtime.CompilerServices", "JitHelpers", "UnsafeEnumCastLong", &MethodIR::IH_JitHelpers_UnsafeEnumCastLong},
        {"System.Runtime.CompilerServices", "JitHelpers", "UnsafeCast", &MethodIR::IH_JitHelpers_UnsafeCast},
        {"System.Reflection", "Assembly", "GetExecutingAssembly", &MethodIR::IH_Assembly_GetExecutingAssembly},
        {"System.Reflection", "MethodBase", "GetCurrentMethod", &MethodIR::IH_MethodBase_GetCurrentMethod},
        {"UnityEngine", "Vector2", ".ctor", &MethodIR::IH_UnityEngine_Vector2_Ctor},
        {"UnityEngine", "Vector3", ".ctor", &MethodIR::IH_UnityEngine_Vector3_Ctor},
        {"UnityEngine", "Vector4", ".ctor", &MethodIR::IH_UnityEngine_Vector4_Ctor},
        {"System", "ByReference`1", "get_Value", &MethodIR::IH_ByReference_get_Value},
        {"System", "Activator", "CreateInstance", &MethodIR::IH_Activator_CreateInstance},
    };

    static CtorInstinctHandlerInfo s_ctorInstinctHandlerInfos[] = {
        {"System", "Object", &MethodIR::CIH_Object},
        {"System", "String", &MethodIR::CIH_String},
        {"System", "Nullable`1", &MethodIR::CIH_Nullable},
        {"UnityEngine", "Vector2", &MethodIR::CIH_UnityEngine_Vector2},
        {"UnityEngine", "Vector3", &MethodIR::CIH_UnityEngine_Vector3},
        {"UnityEngine", "Vector4", &MethodIR::CIH_UnityEngine_Vector4},
        {"System", "ByReference`1", &MethodIR::CIH_ByReference},
    };

    for (InstinctHandlerInfo& handler : s_instinctHandlerInfos)
    {
        NamespaceAndNameAndMethod key = {handler.namespaze, handler.name, handler.method};
        s_instinctHandlerMap.add(key, handler.handler);
    }
    for (CtorInstinctHandlerInfo& handler : s_ctorInstinctHandlerInfos)
    {
        NamespaceAndName key = {handler.namespaze, handler.name};
        s_ctorInstinctHandlerMap.add(key, handler.handler);
    }
    s_instinctHandlerMapInited = true;
}

bool MethodIR::TryAddInstinctInstrumentsByName(const MethodInfo* method)
{
    Il2CppClass* klass = method->klass;
    NamespaceAndNameAndMethod key = {klass->namespaze, klass->name, method->name};
    auto it = s_instinctHandlerMap.find(key);
    if (it == s_instinctHandlerMap.end())
        return false;
    return (this->*(it->second))(method);
}

bool MethodIR::TryAddInstinctInstruments(const MethodInfo* method)
{
    return TryAddInstinctInstrumentsByName(method) || TryAddArrayInstinctInstruments(method);
}

ir::OpcodeEnum MethodIR::CalcGetMdArrayElementOpcode(const Il2CppType* eleType)
{
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(eleType);
    switch (desc.type)
    {
    case ArgOrLocOrFieldReduceType::I1:
        return ir::OpcodeEnum::GetMdArrayElementI1;
    case ArgOrLocOrFieldReduceType::U1:
        return ir::OpcodeEnum::GetMdArrayElementU1;
    case ArgOrLocOrFieldReduceType::I2:
        return ir::OpcodeEnum::GetMdArrayElementI2;
    case ArgOrLocOrFieldReduceType::U2:
        return ir::OpcodeEnum::GetMdArrayElementU2;
    case ArgOrLocOrFieldReduceType::I4:
    case ArgOrLocOrFieldReduceType::R4:
        return ir::OpcodeEnum::GetMdArrayElementI4;
    case ArgOrLocOrFieldReduceType::I8:
    case ArgOrLocOrFieldReduceType::R8:
        return ir::OpcodeEnum::GetMdArrayElementI8;
    case ArgOrLocOrFieldReduceType::Ref:
        return ARCH_ARGUMENT(ir::OpcodeEnum::GetMdArrayElementI4, ir::OpcodeEnum::GetMdArrayElementI8);
    case ArgOrLocOrFieldReduceType::S:
    case ArgOrLocOrFieldReduceType::StructContainsRef:
        return ir::OpcodeEnum::GetMdArrayElementN;
    default:
        RaiseTransformException("CalcGetMdArrayElementOpcode");
        return ir::OpcodeEnum::GetMdArrayElementN;
    }
}

bool MethodIR::TryAddArrayInstinctInstruments(const MethodInfo* method)
{
    Il2CppClass* klass = method->klass;
    if (klass->byval_arg.type != IL2CPP_TYPE_ARRAY)
        return false;

    const char* methodName = method->name;
    int32_t paramCount = method->parameters_count + 1; // include this
    const Il2CppType* eleType = &klass->element_class->byval_arg;
    ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(eleType);

    if (!std::strcmp(methodName, "Get"))
    {
        size_t varCount = CurEvalStack().GetVarCount();
        if (varCount < (size_t)paramCount)
            RaiseTransformException("MdArray.Get stack underflow");
        IL2CPP_ASSERT(paramCount >= 2);
        size_t arrIdx = varCount - paramCount;
        EvalStackVariable* arrVar = CurEvalStack().GetVar(arrIdx);
        EvalStackVariable* lengthIdxsVar = CurEvalStack().GetVar(arrIdx + 1);
        for (int32_t i = 0; i < paramCount; ++i)
            PopEvalStack();
        EvalStackVariable* value = PushTypeToEvalStack(eleType);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(CalcGetMdArrayElementOpcode(eleType), 3);
        BindVariableToInstArgData(inst->GetArg(0), arrVar);
        BindVariableToInstArgData(inst->GetArg(1), lengthIdxsVar);
        BindVariableToInstArgData(inst->GetArg(2), value);
        return true;
    }
    if (!std::strcmp(methodName, "Address"))
    {
        size_t varCount = CurEvalStack().GetVarCount();
        if (varCount < (size_t)paramCount)
            RaiseTransformException("MdArray.Address stack underflow");
        IL2CPP_ASSERT(paramCount >= 2);
        size_t arrIdx = varCount - paramCount;
        EvalStackVariable* arrVar = CurEvalStack().GetVar(arrIdx);
        EvalStackVariable* lengthIdxsVar = CurEvalStack().GetVar(arrIdx + 1);
        for (int32_t i = 0; i < paramCount; ++i)
            PopEvalStack();
        EvalStackVariable* addr = PushRefOrPtrToEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::GetMdArrayElementAddress, 3);
        BindVariableToInstArgData(inst->GetArg(0), addr);
        BindVariableToInstArgData(inst->GetArg(1), arrVar);
        BindVariableToInstArgData(inst->GetArg(2), lengthIdxsVar);
        return true;
    }
    if (!std::strcmp(methodName, "Set"))
    {
        ir::OpcodeEnum op;
        switch (desc.type)
        {
        case ArgOrLocOrFieldReduceType::I1:
            op = ir::OpcodeEnum::SetMdArrayElementI1;
            break;
        case ArgOrLocOrFieldReduceType::U1:
            op = ir::OpcodeEnum::SetMdArrayElementU1;
            break;
        case ArgOrLocOrFieldReduceType::I2:
            op = ir::OpcodeEnum::SetMdArrayElementI2;
            break;
        case ArgOrLocOrFieldReduceType::U2:
            op = ir::OpcodeEnum::SetMdArrayElementU2;
            break;
        case ArgOrLocOrFieldReduceType::I4:
        case ArgOrLocOrFieldReduceType::R4:
            op = ir::OpcodeEnum::SetMdArrayElementI4;
            break;
        case ArgOrLocOrFieldReduceType::I8:
        case ArgOrLocOrFieldReduceType::R8:
            op = ir::OpcodeEnum::SetMdArrayElementI8;
            break;
        case ArgOrLocOrFieldReduceType::Ref:
            op = ir::OpcodeEnum::SetMdArrayElementRef;
            break;
        case ArgOrLocOrFieldReduceType::S:
            op = ir::OpcodeEnum::SetMdArrayElementN;
            break;
        case ArgOrLocOrFieldReduceType::StructContainsRef:
            op = ir::OpcodeEnum::SetMdArrayElementWriteBarrierN;
            break;
        default:
            RaiseTransformException("not support array element type");
            return false;
        }
        size_t varCount = CurEvalStack().GetVarCount();
        if (varCount < (size_t)paramCount)
            RaiseTransformException("MdArray.Set stack underflow");
        IL2CPP_ASSERT(paramCount >= 2);
        size_t arrIdx = varCount - paramCount;
        EvalStackVariable* arrVar = CurEvalStack().GetVar(arrIdx);
        EvalStackVariable* lengthIdxsVar = CurEvalStack().GetVar(arrIdx + 1);
        EvalStackVariable* eleVar = CurEvalStack().GetVar(varCount - 1);
        for (int32_t i = 0; i < paramCount; ++i)
            PopEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
        BindVariableToInstArgData(inst->GetArg(0), arrVar);
        BindVariableToInstArgData(inst->GetArg(1), lengthIdxsVar);
        BindVariableToInstArgData(inst->GetArg(2), eleVar);
        return true;
    }
    return false;
}

bool MethodIR::TryHandleNewObjIntrinsic(const MethodInfo* method)
{
    Il2CppClass* klass = method->klass;

    if (klass->byval_arg.type == IL2CPP_TYPE_ARRAY)
        return CIH_MdArray(method);

    if (il2cpp::vm::Class::HasParent(klass, il2cpp_defaults.multicastdelegate_class))
        return CIH_Delegate(method);

    NamespaceAndName key = {klass->namespaze, klass->name};
    auto it = s_ctorInstinctHandlerMap.find(key);
    if (it == s_ctorInstinctHandlerMap.end())
        return false;
    return (this->*(it->second))(method);
}

bool MethodIR::CIH_Object(const MethodInfo* method)
{
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewSystemObject, 1);
    BindVariableToInstArgData(inst->GetArg(0), dst);
    return true;
}

bool MethodIR::CIH_String(const MethodInfo* method)
{
    switch (method->parameters_count)
    {
    case 1:
    {
        const Il2CppType* paramType = method->parameters[0];
        if (paramType->type == IL2CPP_TYPE_SZARRAY && paramType->data.type->type == IL2CPP_TYPE_CHAR)
        {
            EvalStackVariable* chars = PopEvalStack();
            EvalStackVariable* dst = PushRefOrPtrToEvalStack();
            InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewStringCharArray, 2);
            BindVariableToInstArgData(inst->GetSrc(), chars);
            BindVariableToInstArgData(inst->GetDst(), dst);
            return true;
        }
        return false;
    }
    case 2:
    {
        const Il2CppType* paramType1 = method->parameters[0];
        const Il2CppType* paramType2 = method->parameters[1];
        if (paramType1->type == IL2CPP_TYPE_CHAR && paramType2->type == IL2CPP_TYPE_I4)
        {
            EvalStackVariable* count = PopEvalStack();
            EvalStackVariable* ch = PopEvalStack();
            EvalStackVariable* dst = PushRefOrPtrToEvalStack();
            InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewStringRepeatChar, 3);
            BindVariableToInstArgData(inst->GetArg(0), ch);
            BindVariableToInstArgData(inst->GetArg(1), dst);
            BindVariableToInstArgData(inst->GetArg(2), count);
            return true;
        }
        return false;
    }
    case 3:
    {
        const Il2CppType* paramType1 = method->parameters[0];
        const Il2CppType* paramType2 = method->parameters[1];
        const Il2CppType* paramType3 = method->parameters[2];
        if (paramType1->type == IL2CPP_TYPE_SZARRAY && paramType1->data.type->type == IL2CPP_TYPE_CHAR && paramType2->type == IL2CPP_TYPE_I4 &&
            paramType3->type == IL2CPP_TYPE_I4)
        {
            EvalStackVariable* length = PopEvalStack();
            EvalStackVariable* start = PopEvalStack();
            EvalStackVariable* chars = PopEvalStack();
            EvalStackVariable* dst = PushRefOrPtrToEvalStack();
            InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewStringCharArrayRange, 4);
            BindVariableToInstArgData(inst->GetArg(0), chars);
            BindVariableToInstArgData(inst->GetArg(1), dst);
            BindVariableToInstArgData(inst->GetArg(2), start);
            BindVariableToInstArgData(inst->GetArg(3), length);
            return true;
        }
        return false;
    }
    default:
        return false;
    }
}

bool MethodIR::CIH_Nullable(const MethodInfo* method)
{
    if (method->parameters_count != 1)
        return false;
    Il2CppClass* klass = method->klass;
    il2cpp::vm::Class::SetupFields(klass);
    il2cpp::vm::Class::SetupFields(klass->castClass);
    EvalStackVariable* value = PopEvalStack();
    EvalStackVariable* dst = PushClassToEvalStack(klass);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewNullable, 3);
    BindVariableToInstArgData(inst->GetSrc(), value);
    BindVariableToInstArgData(inst->GetDst(), dst);
    BindResolvedData(inst->GetArg(2), klass);
    return true;
}

bool MethodIR::CIH_MdArray(const MethodInfo* method)
{
    Il2CppClass* klass = method->klass;
    uint8_t paramCount = method->parameters_count;
    if (klass->rank == paramCount)
    {
        EvalStackVariable* lengthsVar = CurEvalStack().GetVar(CurEvalStack().GetVarCount() - paramCount);
        for (uint8_t i = 0; i < paramCount; ++i)
            PopEvalStack();
        EvalStackVariable* dst = PushRefOrPtrToEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewMdArrayLengths, 3);
        BindVariableToInstArgData(inst->GetArg(0), lengthsVar);
        BindVariableToInstArgData(inst->GetArg(1), dst);
        BindResolvedData(inst->GetArg(2), klass);
        return true;
    }
    if (klass->rank * 2 == paramCount)
    {
        size_t varCount = CurEvalStack().GetVarCount();
        EvalStackVariable* lengthsVar = CurEvalStack().GetVar(varCount - paramCount);
        EvalStackVariable* boundsVar = CurEvalStack().GetVar(varCount - klass->rank);
        for (uint8_t i = 0; i < paramCount; ++i)
            PopEvalStack();
        EvalStackVariable* dst = PushRefOrPtrToEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewMdArrayLengthsBounds, 4);
        BindVariableToInstArgData(inst->GetArg(0), lengthsVar);
        BindVariableToInstArgData(inst->GetArg(1), boundsVar);
        BindVariableToInstArgData(inst->GetArg(2), dst);
        BindResolvedData(inst->GetArg(3), klass);
        return true;
    }
    RaiseTransformException("not support array ctor");
    return true;
}

bool MethodIR::CIH_Delegate(const MethodInfo* method)
{
    Il2CppClass* klass = method->klass;
    if (CurEvalStack().GetVarCount() < 2)
        RaiseTransformException("Delegate ctor stack");
    EvalStackVariable* methodArg = PopEvalStack();
    EvalStackVariable* target = PopEvalStack();
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    const MethodInfo* ctor = il2cpp::vm::Class::GetMethodFromName(klass, ".ctor", 2);
    if (ctor)
    {
        MethodBridge::SetupInterpreterImplementationForAotGeneratedMethod(ctor);
    }
    if (ctor && ctor->methodPointer && !MethodBridge::IsMethodPointerImplementedByInterp(ctor))
    {
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewDelegateSlow, 4);
        BindVariableToInstArgData(inst->GetArg(0), target);
        BindResolvedData(inst->GetArg(1), (void*)ctor);
        BindVariableToInstArgData(inst->GetArg(2), methodArg);
        BindVariableToInstArgData(inst->GetArg(3), dst);
    }
    else
    {
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewDelegateFast, 4);
        BindVariableToInstArgData(inst->GetArg(0), target);
        BindResolvedData(inst->GetArg(1), klass);
        BindVariableToInstArgData(inst->GetArg(2), methodArg);
        BindVariableToInstArgData(inst->GetArg(3), dst);
    }
    return true;
}

bool MethodIR::CIH_UnityEngine_Vector2(const MethodInfo* method)
{
    if (method->parameters_count != 2)
        return false;
    EvalStackVariable* y = PopEvalStack();
    EvalStackVariable* x = PopEvalStack();
    EvalStackVariable* dst = PushClassToEvalStack(method->klass);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewVector2, 3);
    BindVariableToInstArgData(inst->GetArg(0), dst);
    BindVariableToInstArgData(inst->GetArg(1), x);
    BindVariableToInstArgData(inst->GetArg(2), y);
    return true;
}

bool MethodIR::CIH_UnityEngine_Vector3(const MethodInfo* method)
{
    switch (method->parameters_count)
    {
    case 2:
    {
        EvalStackVariable* y = PopEvalStack();
        EvalStackVariable* x = PopEvalStack();
        EvalStackVariable* dst = PushClassToEvalStack(method->klass);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewVector3_2, 3);
        BindVariableToInstArgData(inst->GetArg(0), dst);
        BindVariableToInstArgData(inst->GetArg(1), x);
        BindVariableToInstArgData(inst->GetArg(2), y);
        return true;
    }
    case 3:
    {
        EvalStackVariable* z = PopEvalStack();
        EvalStackVariable* y = PopEvalStack();
        EvalStackVariable* x = PopEvalStack();
        EvalStackVariable* dst = PushClassToEvalStack(method->klass);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewVector3_3, 4);
        BindVariableToInstArgData(inst->GetArg(0), dst);
        BindVariableToInstArgData(inst->GetArg(1), x);
        BindVariableToInstArgData(inst->GetArg(2), y);
        BindVariableToInstArgData(inst->GetArg(3), z);
        return true;
    }
    default:
        return false;
    }
}

bool MethodIR::CIH_UnityEngine_Vector4(const MethodInfo* method)
{
    switch (method->parameters_count)
    {
    case 2:
    {
        EvalStackVariable* y = PopEvalStack();
        EvalStackVariable* x = PopEvalStack();
        EvalStackVariable* dst = PushClassToEvalStack(method->klass);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewVector4_2, 3);
        BindVariableToInstArgData(inst->GetArg(0), dst);
        BindVariableToInstArgData(inst->GetArg(1), x);
        BindVariableToInstArgData(inst->GetArg(2), y);
        return true;
    }
    case 3:
    {
        EvalStackVariable* z = PopEvalStack();
        EvalStackVariable* y = PopEvalStack();
        EvalStackVariable* x = PopEvalStack();
        EvalStackVariable* dst = PushClassToEvalStack(method->klass);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewVector4_3, 4);
        BindVariableToInstArgData(inst->GetArg(0), dst);
        BindVariableToInstArgData(inst->GetArg(1), x);
        BindVariableToInstArgData(inst->GetArg(2), y);
        BindVariableToInstArgData(inst->GetArg(3), z);
        return true;
    }
    case 4:
    {
        EvalStackVariable* w = PopEvalStack();
        EvalStackVariable* z = PopEvalStack();
        EvalStackVariable* y = PopEvalStack();
        EvalStackVariable* x = PopEvalStack();
        EvalStackVariable* dst = PushClassToEvalStack(method->klass);
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::NewVector4_4, 5);
        BindVariableToInstArgData(inst->GetArg(0), dst);
        BindVariableToInstArgData(inst->GetArg(1), x);
        BindVariableToInstArgData(inst->GetArg(2), y);
        BindVariableToInstArgData(inst->GetArg(3), z);
        BindVariableToInstArgData(inst->GetArg(4), w);
        return true;
    }
    default:
        return false;
    }
}

bool MethodIR::CIH_ByReference(const MethodInfo* method)
{
    // new ByReference<T>(ref T value): argument is already the result; no IR needed.
    if (CurEvalStack().IsEmpty())
        RaiseTransformException("ByReference ctor stack empty");
    PopEvalStack();
    PushRefOrPtrToEvalStack();
    return true;
}

bool MethodIR::IH_Object_Ctor(const MethodInfo* method)
{
    PopEvalStack(); // this
    return true;
}

bool MethodIR::IH_Nullable_Ctor(const MethodInfo* method)
{
    if (method->parameters_count != 1)
        return false;
    Il2CppClass* klass = method->klass;
    il2cpp::vm::Class::SetupFields(klass);
    il2cpp::vm::Class::SetupFields(klass->castClass);
    EvalStackVariable* data = PopEvalStack();
    EvalStackVariable* self = PopEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallNullableCtor, 3);
    BindVariableToInstArgData(inst->GetArg(0), data);
    BindVariableToInstArgData(inst->GetArg(1), self);
    BindResolvedData(inst->GetArg(2), klass);
    return true;
}

bool MethodIR::IH_Nullable_GetValueOrDefault(const MethodInfo* method)
{
    if (method->parameters_count != 0)
        return false;
    Il2CppClass* klass = method->klass;
    il2cpp::vm::Class::SetupFields(klass);
    il2cpp::vm::Class::SetupFields(klass->castClass);
    EvalStackVariable* self = PopEvalStack();
    EvalStackVariable* dst = PushTypeToEvalStack(&klass->castClass->byval_arg);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallNullableGetValueOrDefault, 3);
    BindVariableToInstArgData(inst->GetArg(0), self);
    BindVariableToInstArgData(inst->GetArg(1), dst);
    BindResolvedData(inst->GetArg(2), klass);
    return true;
}

bool MethodIR::IH_Nullable_get_HasValue(const MethodInfo* method)
{
    if (method->parameters_count != 0)
        return false;
    Il2CppClass* klass = method->klass;
    il2cpp::vm::Class::SetupFields(klass);
    il2cpp::vm::Class::SetupFields(klass->castClass);
    EvalStackVariable* self = PopEvalStack();
    EvalStackVariable* dst = PushI4ToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallNullableHasValue, 3);
    BindVariableToInstArgData(inst->GetArg(0), self);
    BindVariableToInstArgData(inst->GetArg(1), dst);
    BindResolvedData(inst->GetArg(2), klass);
    return true;
}

bool MethodIR::IH_Nullable_get_Value(const MethodInfo* method)
{
    if (method->parameters_count != 0)
        return false;
    Il2CppClass* klass = method->klass;
    il2cpp::vm::Class::SetupFields(klass);
    il2cpp::vm::Class::SetupFields(klass->castClass);
    EvalStackVariable* self = PopEvalStack();
    EvalStackVariable* dst = PushTypeToEvalStack(&klass->castClass->byval_arg);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallNullableGetValue, 3);
    BindVariableToInstArgData(inst->GetArg(0), self);
    BindVariableToInstArgData(inst->GetArg(1), dst);
    BindResolvedData(inst->GetArg(2), klass);
    return true;
}

bool MethodIR::IH_Array_GetGenericValueImpl(const MethodInfo* method)
{
    if (method->parameters_count != 2)
        return false;
    EvalStackVariable* value = PopEvalStack();
    EvalStackVariable* index = PopEvalStack();
    EvalStackVariable* arr = PopEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallArrayGetGenericValueImpl, 3);
    BindVariableToInstArgData(inst->GetArg(0), arr);
    BindVariableToInstArgData(inst->GetArg(1), index);
    BindVariableToInstArgData(inst->GetArg(2), value);
    return true;
}

bool MethodIR::IH_Array_SetGenericValueImpl(const MethodInfo* method)
{
    if (method->parameters_count != 2)
        return false;
    EvalStackVariable* value = PopEvalStack();
    EvalStackVariable* index = PopEvalStack();
    EvalStackVariable* arr = PopEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallArraySetGenericValueImpl, 3);
    BindVariableToInstArgData(inst->GetArg(0), arr);
    BindVariableToInstArgData(inst->GetArg(1), index);
    BindVariableToInstArgData(inst->GetArg(2), value);
    return true;
}

bool MethodIR::IH_Array_UnsafeMov(const MethodInfo* method)
{
    if (!method->is_inflated)
        return false;
    const Il2CppType* dstType = method->genericMethod->context.method_inst->type_argv[1];
    PopEvalStack();
    PushTypeToEvalStack(dstType);
    return true;
}

bool MethodIR::IH_Interlocked_CompareExchange(const MethodInfo* method)
{
    if (method->parameters_count != 3)
        return false;
    const Il2CppType* paramType = method->parameters[1];
    if (paramType->byref)
        return false;

    // int/uint/float -> I4; long/ulong/double -> I8; reference -> Ref; other structs unsupported.
    ir::OpcodeEnum op;
    switch (paramType->type)
    {
    case IL2CPP_TYPE_I4:
    case IL2CPP_TYPE_U4:
    case IL2CPP_TYPE_R4:
        op = ir::OpcodeEnum::CallInterlockedCompareExchangeI4;
        break;
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
    case IL2CPP_TYPE_R8:
        op = ir::OpcodeEnum::CallInterlockedCompareExchangeI8;
        break;
    default:
    {
        Il2CppClass* paramKlass = il2cpp::vm::Class::FromIl2CppType(paramType);
        if (!paramKlass || metadata::MetadataUtil::IsClassValueType(paramKlass))
            return false;
        op = ir::OpcodeEnum::CallInterlockedCompareExchangeRef;
        break;
    }
    }

    EvalStackVariable* comparand = PopEvalStack();
    EvalStackVariable* value = PopEvalStack();
    EvalStackVariable* location = PopEvalStack();
    EvalStackVariable* ret = PushTypeToEvalStack(paramType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 4);
    BindVariableToInstArgData(inst->GetArg(0), ret);
    BindVariableToInstArgData(inst->GetArg(1), location);
    BindVariableToInstArgData(inst->GetArg(2), value);
    BindVariableToInstArgData(inst->GetArg(3), comparand);
    return true;
}

bool MethodIR::IH_Interlocked_Exchange(const MethodInfo* method)
{
    if (method->parameters_count != 2)
        return false;
    const Il2CppType* paramType = method->parameters[1];
    if (paramType->byref)
        return false;

    // int/uint/float -> I4; long/ulong/double -> I8; reference -> Ref; other structs unsupported.
    ir::OpcodeEnum op;
    switch (paramType->type)
    {
    case IL2CPP_TYPE_I4:
    case IL2CPP_TYPE_U4:
    case IL2CPP_TYPE_R4:
        op = ir::OpcodeEnum::CallInterlockedExchangeI4;
        break;
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
    case IL2CPP_TYPE_R8:
        op = ir::OpcodeEnum::CallInterlockedExchangeI8;
        break;
    default:
    {
        Il2CppClass* paramKlass = il2cpp::vm::Class::FromIl2CppType(paramType);
        if (!paramKlass || metadata::MetadataUtil::IsClassValueType(paramKlass))
            return false;
        op = ir::OpcodeEnum::CallInterlockedExchangeRef;
        break;
    }
    }

    EvalStackVariable* value = PopEvalStack();
    EvalStackVariable* location = PopEvalStack();
    EvalStackVariable* ret = PushTypeToEvalStack(paramType);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(op, 3);
    BindVariableToInstArgData(inst->GetArg(0), ret);
    BindVariableToInstArgData(inst->GetArg(1), location);
    BindVariableToInstArgData(inst->GetArg(2), value);
    return true;
}

bool MethodIR::IH_JitHelpers_UnsafeEnumCast(const MethodInfo* method)
{
    if (!method->is_inflated)
        return false;
    EvalStackVariable* src = PopEvalStack();
    EvalStackVariable* dst = PushI4ToEvalStack();
    const Il2CppType* srcType = method->genericMethod->context.method_inst->type_argv[0];
    uint8_t enumType;
    if (srcType->type == IL2CPP_TYPE_VALUETYPE || srcType->type == IL2CPP_TYPE_GENERICINST)
    {
        Il2CppClass* srcKlass = il2cpp::vm::Class::FromIl2CppType(srcType);
        if (!srcKlass->enumtype)
            RaiseTransformException("not support UnsafeEnumCast src type");
        enumType = (uint8_t)srcKlass->castClass->byval_arg.type;
    }
    else
        enumType = (uint8_t)srcType->type;
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallJitHelpersUnsafeEnumCastI4, 3);
    inst->GetArg(0).SetU32(enumType);
    BindVariableToInstArgData(inst->GetArg(1), src);
    BindVariableToInstArgData(inst->GetArg(2), dst);
    return true;
}

bool MethodIR::IH_JitHelpers_UnsafeEnumCastLong(const MethodInfo* method)
{
    if (!method->is_inflated)
        return false;
    EvalStackVariable* src = PopEvalStack();
    EvalStackVariable* dst = PushPrimitiveToEvalStack(EvalStackReduceDataType::I8);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallJitHelpersUnsafeEnumCastI8, 2);
    BindVariableToInstArgData(inst->GetSrc(), src);
    BindVariableToInstArgData(inst->GetDst(), dst);
    return true;
}

bool MethodIR::IH_JitHelpers_UnsafeCast(const MethodInfo* method)
{
    if (!method->is_inflated)
        return false;
    const Il2CppType* dstType = method->genericMethod->context.method_inst->type_argv[0];
    PopEvalStack();
    PushTypeToEvalStack(dstType);
    return true;
}

bool MethodIR::IH_Assembly_GetExecutingAssembly(const MethodInfo* method)
{
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallAssemblyGetExecutingAssembly, 1);
    BindVariableToInstArgData(inst->GetArg(0), dst);
    return true;
}

bool MethodIR::IH_MethodBase_GetCurrentMethod(const MethodInfo* method)
{
    EvalStackVariable* dst = PushRefOrPtrToEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallMethodBaseGetCurrentMethod, 1);
    BindVariableToInstArgData(inst->GetArg(0), dst);
    return true;
}

bool MethodIR::IH_UnityEngine_Vector2_Ctor(const MethodInfo* method)
{
    if (method->parameters_count != 2)
        return false;
    EvalStackVariable* y = PopEvalStack();
    EvalStackVariable* x = PopEvalStack();
    EvalStackVariable* self = PopEvalStack();
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallUnityEngineVector2Ctor2, 3);
    BindVariableToInstArgData(inst->GetArg(0), x);
    BindVariableToInstArgData(inst->GetArg(1), y);
    BindVariableToInstArgData(inst->GetArg(2), self);
    return true;
}

bool MethodIR::IH_UnityEngine_Vector3_Ctor(const MethodInfo* method)
{
    uint8_t paramCount = method->parameters_count;
    if (paramCount == 2)
    {
        EvalStackVariable* y = PopEvalStack();
        EvalStackVariable* x = PopEvalStack();
        EvalStackVariable* self = PopEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallUnityEngineVector3Ctor2, 3);
        BindVariableToInstArgData(inst->GetArg(0), x);
        BindVariableToInstArgData(inst->GetArg(1), y);
        BindVariableToInstArgData(inst->GetArg(2), self);
        return true;
    }
    if (paramCount == 3)
    {
        EvalStackVariable* z = PopEvalStack();
        EvalStackVariable* y = PopEvalStack();
        EvalStackVariable* x = PopEvalStack();
        EvalStackVariable* self = PopEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallUnityEngineVector3Ctor3, 4);
        BindVariableToInstArgData(inst->GetArg(0), x);
        BindVariableToInstArgData(inst->GetArg(1), y);
        BindVariableToInstArgData(inst->GetArg(2), z);
        BindVariableToInstArgData(inst->GetArg(3), self);
        return true;
    }
    return false;
}

bool MethodIR::IH_UnityEngine_Vector4_Ctor(const MethodInfo* method)
{
    uint8_t paramCount = method->parameters_count;
    if (paramCount == 2)
    {
        EvalStackVariable* y = PopEvalStack();
        EvalStackVariable* x = PopEvalStack();
        EvalStackVariable* self = PopEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallUnityEngineVector4Ctor2, 4);
        BindVariableToInstArgData(inst->GetArg(0), x);
        BindVariableToInstArgData(inst->GetArg(1), y);
        inst->GetArg(2).SetU32(0);
        BindVariableToInstArgData(inst->GetArg(3), self);
        return true;
    }
    if (paramCount == 3)
    {
        EvalStackVariable* z = PopEvalStack();
        EvalStackVariable* y = PopEvalStack();
        EvalStackVariable* x = PopEvalStack();
        EvalStackVariable* self = PopEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallUnityEngineVector4Ctor3, 4);
        BindVariableToInstArgData(inst->GetArg(0), x);
        BindVariableToInstArgData(inst->GetArg(1), y);
        BindVariableToInstArgData(inst->GetArg(2), z);
        BindVariableToInstArgData(inst->GetArg(3), self);
        return true;
    }
    if (paramCount == 4)
    {
        EvalStackVariable* w = PopEvalStack();
        EvalStackVariable* z = PopEvalStack();
        EvalStackVariable* y = PopEvalStack();
        EvalStackVariable* x = PopEvalStack();
        EvalStackVariable* self = PopEvalStack();
        InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallUnityEngineVector4Ctor4, 5);
        BindVariableToInstArgData(inst->GetArg(0), x);
        BindVariableToInstArgData(inst->GetArg(1), y);
        BindVariableToInstArgData(inst->GetArg(2), z);
        BindVariableToInstArgData(inst->GetArg(3), w);
        BindVariableToInstArgData(inst->GetArg(4), self);
        return true;
    }
    return false;
}

bool MethodIR::IH_ByReference_get_Value(const MethodInfo* method)
{
    AddLdInd(ARCH_ARGUMENT(LdIndKind::I4, LdIndKind::I8));
    return true;
}

bool MethodIR::IH_Activator_CreateInstance(const MethodInfo* method)
{
    if (!method->is_inflated || method->genericMethod->context.method_inst->type_argc != 1 || method->parameters_count != 0)
        return false;
    const Il2CppType* instType = method->genericMethod->context.method_inst->type_argv[0];
    Il2CppClass* instanceKlass = il2cpp::vm::Class::FromIl2CppType(instType);
    if (!instanceKlass || !metadata::MetadataUtil::IsClassValueType(instanceKlass))
        return false;
    if (instanceKlass->castClass->byval_arg.type < IL2CPP_TYPE_I4)
        return false;
    uint32_t objSize = (uint32_t)metadata::MetadataUtil::GetTypeValueSize(instanceKlass);
    EvalStackVariable* dst = PushClassToEvalStack(instanceKlass);
    InstructionData* inst = CreateInstructionAndAddCurrentBlock(ir::OpcodeEnum::CallActivatorCreateInstanceValueType, 3);
    BindResolvedData(inst->GetArg(0), instanceKlass);
    BindVariableToInstArgData(inst->GetArg(1), dst);
    inst->GetArg(2).SetU32(objSize);
    return true;
}

} // namespace interp
} // namespace hybridclr
