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

#include "InterpreterDefs.h"

namespace hybridclr
{
namespace interp
{

class InstructionData;

namespace ir
{

enum class OpcodeEnum : uint16_t
{
    //!!!{{OPCODE_ENUM
    LdLocI4,
    LdLocI8,
    LdNull,
    LdcI4I1,
    LdcI4I2,
    LdcI4I4,
    Br,
    BrTrueI4,
    BrFalseI4,
    AddI4,
    SubI4,
    MulI4,
    LdfldI4,
    LdfldI8,
    StfldI4,
    StfldRef,
    RetVoid,
    RetI4,
    RetI8,
    CallInterp_void,
    CallInterp_ret,
    Nop,
    InitLocals1,
    InitLocals2,
    InitLocals3,
    InitLocals4,
    InitLocals,
    Arglist,
    LdLocI1,
    LdLocU1,
    LdLocI2,
    LdLocU2,
    LdLoc16,
    LdLoc24,
    LdLoc32,
    LdLocAny,
    LdLoca,
    StLocI1,
    StLocI2,
    StLocI4,
    StLocI8,
    StLoc16,
    StLoc24,
    StLoc32,
    StLocAny,
    LdcI8I1,
    LdcI8I2,
    LdcI8I4,
    LdcI8I8,
    StcI4,
    StcI8,
    StcI4I1,
    StcI4I2,
    StcI8I1,
    StcI8I2,
    LdStr,
    BrTrueI8,
    BrFalseI8,
    BeqI4,
    BeqI8,
    BeqR4,
    BeqR8,
    BgeI4,
    BgeI8,
    BgeR4,
    BgeR8,
    BgtI4,
    BgtI8,
    BgtR4,
    BgtR8,
    BleI4,
    BleI8,
    BleR4,
    BleR8,
    BltI4,
    BltI8,
    BltR4,
    BltR8,
    BneUnI4,
    BneUnI8,
    BneUnR4,
    BneUnR8,
    BgeUnI4,
    BgeUnI8,
    BgeUnR4,
    BgeUnR8,
    BgtUnI4,
    BgtUnI8,
    BgtUnR4,
    BgtUnR8,
    BleUnI4,
    BleUnI8,
    BleUnR4,
    BleUnR8,
    BltUnI4,
    BltUnI8,
    BltUnR4,
    BltUnR8,
    Switch,
    LdIndI1,
    LdIndU1,
    LdIndI2,
    LdIndI2Unaligned,
    LdIndU2,
    LdIndU2Unaligned,
    LdIndI4,
    LdIndI4Unaligned,
    LdIndI8,
    LdIndI8Unaligned,
    StIndI1,
    StIndI2,
    StIndI2Unaligned,
    StIndI4,
    StIndI4Unaligned,
    StIndI8,
    StIndI8Unaligned,
    StIndI8I4,
    StIndI8I4Unaligned,
    StIndI8U4,
    StIndI8U4Unaligned,
    StIndRef,
    AddI8,
    AddR4,
    AddR8,
    SubI8,
    SubR4,
    SubR8,
    MulI8,
    MulR4,
    MulR8,
    DivI4,
    DivI8,
    DivR4,
    DivR8,
    DivUnI4,
    DivUnI8,
    RemI4,
    RemI8,
    RemR4,
    RemR8,
    RemUnI4,
    RemUnI8,
    AndI4,
    AndI8,
    OrI4,
    OrI8,
    XorI4,
    XorI8,
    ShlI4,
    ShlI8,
    ShrI4,
    ShrI8,
    ShrUnI4,
    ShrUnI8,
    AddI4Imm,
    AddI8Imm,
    AddR4Imm,
    AddR8Imm,
    SubI4Imm,
    SubI8Imm,
    SubR4Imm,
    SubR8Imm,
    MulI4Imm,
    MulI8Imm,
    MulR4Imm,
    MulR8Imm,
    DivI4Imm,
    DivI8Imm,
    DivR4Imm,
    DivR8Imm,
    RemI4Imm,
    RemI8Imm,
    RemR4Imm,
    RemR8Imm,
    DivUnI4Imm,
    DivUnI8Imm,
    RemUnI4Imm,
    RemUnI8Imm,
    AndI4Imm,
    AndI8Imm,
    OrI4Imm,
    OrI8Imm,
    XorI4Imm,
    XorI8Imm,
    AddI4ImmI1,
    SubI4ImmI1,
    MulI4ImmI1,
    DivI4ImmI1,
    RemI4ImmI1,
    DivUnI4ImmI1,
    RemUnI4ImmI1,
    AndI4ImmI1,
    OrI4ImmI1,
    XorI4ImmI1,
    ShlI4ImmI1,
    ShrI4ImmI1,
    ShrUnI4ImmI1,
    AddI8ImmI1,
    SubI8ImmI1,
    MulI8ImmI1,
    DivI8ImmI1,
    RemI8ImmI1,
    DivUnI8ImmI1,
    RemUnI8ImmI1,
    AndI8ImmI1,
    OrI8ImmI1,
    XorI8ImmI1,
    ShlI8ImmI1,
    ShrI8ImmI1,
    ShrUnI8ImmI1,
    BeqI4Imm,
    BeqI4ImmI1,
    BneUnI4Imm,
    BneUnI4ImmI1,
    BgeI4Imm,
    BgeI4ImmI1,
    BgtI4Imm,
    BgtI4ImmI1,
    BleI4Imm,
    BleI4ImmI1,
    BltI4Imm,
    BltI4ImmI1,
    BgeUnI4Imm,
    BgeUnI4ImmI1,
    BgtUnI4Imm,
    BgtUnI4ImmI1,
    BleUnI4Imm,
    BleUnI4ImmI1,
    BltUnI4Imm,
    BltUnI4ImmI1,
    BeqI8Imm,
    BeqI8ImmI1,
    BneUnI8Imm,
    BneUnI8ImmI1,
    BgeI8Imm,
    BgeI8ImmI1,
    BgtI8Imm,
    BgtI8ImmI1,
    BleI8Imm,
    BleI8ImmI1,
    BltI8Imm,
    BltI8ImmI1,
    BgeUnI8Imm,
    BgeUnI8ImmI1,
    BgtUnI8Imm,
    BgtUnI8ImmI1,
    BleUnI8Imm,
    BleUnI8ImmI1,
    BltUnI8Imm,
    BltUnI8ImmI1,
    NegI4,
    NegI8,
    NegR4,
    NegR8,
    NotI4,
    NotI8,
    AddOvfI4,
    AddOvfI8,
    AddOvfUnI4,
    AddOvfUnI8,
    MulOvfI4,
    MulOvfI8,
    MulOvfUnI4,
    MulOvfUnI8,
    SubOvfI4,
    SubOvfI8,
    SubOvfUnI4,
    SubOvfUnI8,
    ConvI1I4,
    ConvI1I8,
    ConvI1R4,
    ConvI1R8,
    ConvU1I4,
    ConvU1I8,
    ConvU1R4,
    ConvU1R8,
    ConvI2I4,
    ConvI2I8,
    ConvI2R4,
    ConvI2R8,
    ConvU2I4,
    ConvU2I8,
    ConvU2R4,
    ConvU2R8,
    ConvI4I8,
    ConvI4R4,
    ConvI4R8,
    ConvU4I8,
    ConvU4R4,
    ConvU4R8,
    ConvI8I4,
    ConvI8U4,
    ConvI8R4,
    ConvI8R8,
    ConvU8I4,
    ConvU8R4,
    ConvU8R8,
    ConvR4I4,
    ConvR4I8,
    ConvR4R8,
    ConvR8I4,
    ConvR8I8,
    ConvR8R4,
    ConvOvfI1I4,
    ConvOvfI1I8,
    ConvOvfI1R4,
    ConvOvfI1R8,
    ConvOvfU1I4,
    ConvOvfU1I8,
    ConvOvfU1R4,
    ConvOvfU1R8,
    ConvOvfI2I4,
    ConvOvfI2I8,
    ConvOvfI2R4,
    ConvOvfI2R8,
    ConvOvfU2I4,
    ConvOvfU2I8,
    ConvOvfU2R4,
    ConvOvfU2R8,
    ConvOvfI4I8,
    ConvOvfI4R4,
    ConvOvfI4R8,
    ConvOvfU4I4,
    ConvOvfU4I8,
    ConvOvfU4R4,
    ConvOvfU4R8,
    ConvOvfI8R4,
    ConvOvfI8R8,
    ConvOvfU8I4,
    ConvOvfU8I8,
    ConvOvfU8R4,
    ConvOvfU8R8,
    ConvOvfI1UnI4,
    ConvOvfI1UnI8,
    ConvOvfI1UnR4,
    ConvOvfI1UnR8,
    ConvOvfU1UnI4,
    ConvOvfU1UnI8,
    ConvOvfU1UnR4,
    ConvOvfU1UnR8,
    ConvOvfI2UnI4,
    ConvOvfI2UnI8,
    ConvOvfI2UnR4,
    ConvOvfI2UnR8,
    ConvOvfU2UnI4,
    ConvOvfU2UnI8,
    ConvOvfU2UnR4,
    ConvOvfU2UnR8,
    ConvOvfI4UnI4,
    ConvOvfI4UnI8,
    ConvOvfI4UnR4,
    ConvOvfI4UnR8,
    ConvOvfU4UnI8,
    ConvOvfU4UnR4,
    ConvOvfU4UnR8,
    ConvOvfI8UnI8,
    ConvOvfI8UnR4,
    ConvOvfI8UnR8,
    ConvOvfU8UnR4,
    ConvOvfU8UnR8,
    CeqI4,
    CeqI8,
    CeqR4,
    CeqR8,
    CgtI4,
    CgtI8,
    CgtR4,
    CgtR8,
    CgtUnI4,
    CgtUnI8,
    CgtUnR4,
    CgtUnR8,
    CltI4,
    CltI8,
    CltR4,
    CltR8,
    CltUnI4,
    CltUnI8,
    CltUnR4,
    CltUnR8,
    InitObjI1,
    InitObjI2,
    InitObjI2Unaligned,
    InitObjI4,
    InitObjI4Unaligned,
    InitObjI8,
    InitObjI8Unaligned,
    InitObj12,
    InitObj16,
    InitObj20,
    InitObj24,
    InitObjRef,
    InitObjAny,
    InitObjAnyRef,
    CpObjI1,
    CpObjI2,
    CpObjI4,
    CpObjI8,
    CpObj12,
    CpObj16,
    CpObj20,
    CpObj24,
    CpObjRef,
    CpObjAny,
    CpObjAnyRef,
    LdObjI1,
    LdObjI2,
    LdObjI4,
    LdObjI8,
    LdObj12,
    LdObj16,
    LdObj20,
    LdObj24,
    LdObjRef,
    LdObjAny,
    LdObjAnyRef,
    StObjRef,
    StObjAny,
    StObjAnyRef,
    CastClass,
    IsInst,
    Box,
    Unbox,
    UnboxAny,
    NewArr,
    LdLen,
    Ldelema,
    LdelemaReadOnly,
    LdelemI1,
    LdelemU1,
    LdelemI2,
    LdelemU2,
    LdelemI4,
    LdelemI8,
    LdelemR4,
    LdelemR8,
    LdelemRef,
    LdelemRefWithCheck,
    LdelemAny,
    StelemI1,
    StelemI2,
    StelemI4,
    StelemI8,
    StelemR4,
    StelemR8,
    StelemRef,
    StelemRefWithCheck,
    StelemAny,
    StelemAnyRef,
    LdelemaIndexI8,
    LdelemaReadOnlyIndexI8,
    LdelemI1IndexI8,
    LdelemU1IndexI8,
    LdelemI2IndexI8,
    LdelemU2IndexI8,
    LdelemI4IndexI8,
    LdelemI8IndexI8,
    LdelemR4IndexI8,
    LdelemR8IndexI8,
    LdelemRefIndexI8,
    LdelemRefWithCheckIndexI8,
    LdelemAnyIndexI8,
    StelemI1IndexI8,
    StelemI2IndexI8,
    StelemI4IndexI8,
    StelemI8IndexI8,
    StelemR4IndexI8,
    StelemR8IndexI8,
    StelemRefIndexI8,
    StelemRefWithCheckIndexI8,
    StelemAnyIndexI8,
    StelemAnyRefIndexI8,
    MkRefAny,
    RefAnyVal,
    RefAnyType,
    LdToken,
    CkfiniteR4,
    CkfiniteR8,
    LocAllocU4,
    LocAllocU8,
    InitBlk,
    CpBlk,
    MemoryBarrier,
    Ldftn,
    Ldvirtftn,
    LdfldI1,
    LdfldU1,
    LdfldI2,
    LdfldI2Unaligned,
    LdfldU2,
    LdfldU2Unaligned,
    Ldfld8,
    Ldfld8Aligned,
    Ldfld12,
    Ldfld12Aligned,
    Ldfld16,
    Ldfld16Aligned,
    Ldfld20,
    Ldfld24,
    Ldfld28,
    Ldfld32,
    LdfldAny,
    LdvfldI1,
    LdvfldU1,
    LdvfldI2,
    LdvfldI2Unaligned,
    LdvfldU2,
    LdvfldU2Unaligned,
    LdvfldI4,
    LdvfldI8,
    Ldvfld8,
    Ldvfld8Aligned,
    Ldvfld12,
    Ldvfld12Aligned,
    Ldvfld16,
    Ldvfld16Aligned,
    Ldvfld20,
    Ldvfld24,
    Ldvfld28,
    Ldvfld32,
    LdvfldAny,
    Ldflda,
    LdfldRefRefI1,
    LdfldRefRefU1,
    LdfldRefRefI2,
    LdfldRefRefU2,
    LdfldRefRefI4,
    LdfldRefRefI8,
    LdfldRefRef12,
    LdfldRefRef16,
    LdfldRefRef20,
    LdfldRefRef24,
    LdfldRefRef28,
    LdfldRefRef32,
    LdfldRefLdflda,
    LdvfldRefI1,
    LdvfldRefU1,
    LdvfldRefI2,
    LdvfldRefU2,
    LdvfldRefI4,
    LdvfldRefI8,
    LdvfldRef12,
    LdvfldRef16,
    LdvfldRef20,
    LdvfldRef24,
    LdvfldRef28,
    LdvfldRef32,
    StfldI1,
    StfldI2,
    StfldI2Unaligned,
    StfldI8,
    Stfld8,
    Stfld8Aligned,
    Stfld12,
    Stfld12Aligned,
    Stfld16,
    Stfld16Aligned,
    Stfld20,
    Stfld24,
    Stfld28,
    Stfld32,
    StfldAny,
    StfldAnyRef,
    LdsfldI1,
    LdsfldU1,
    LdsfldI2,
    LdsfldU2,
    LdsfldI4,
    LdsfldI8,
    Ldsfld8,
    Ldsfld8Aligned,
    Ldsfld12,
    Ldsfld12Aligned,
    Ldsfld16,
    Ldsfld16Aligned,
    LdsfldAny,
    Ldsflda,
    LdsfldRvaData,
    StsfldI1,
    StsfldI2,
    StsfldI4,
    StsfldI8,
    Stsfld8,
    Stsfld8Aligned,
    Stsfld12,
    Stsfld12Aligned,
    Stsfld16,
    Stsfld16Aligned,
    StsfldRef,
    StsfldAny,
    StsfldAnyRef,
    LdsfldThreadStaticI1,
    LdsfldThreadStaticU1,
    LdsfldThreadStaticI2,
    LdsfldThreadStaticU2,
    LdsfldThreadStaticI4,
    LdsfldThreadStaticI8,
    LdsfldThreadStaticAny,
    LdsfldaThreadStatic,
    StsfldThreadStaticI1,
    StsfldThreadStaticI2,
    StsfldThreadStaticI4,
    StsfldThreadStaticI8,
    StsfldThreadStaticRef,
    StsfldThreadStaticAny,
    StsfldThreadStaticAnyRef,
    RetI1,
    RetI2,
    Ret12,
    Ret16,
    Ret20,
    Ret24,
    Ret28,
    Ret32,
    RetAny,
    CallNativeInstance_void,
    CallNativeStatic_void,
    CallNativeInstance_ret,
    CallNativeStatic_ret,
    CallNativeInstance_ret_expand,
    CallNativeStatic_ret_expand,
    CallVirt_void,
    CallVirt_ret,
    CallVirt_ret_expand,
    CallVirtInterp_void,
    CallVirtInterp_ret,
    CallVirtInterp_ret_expand,
    CallInterpVirtFast_void,
    CallInterpVirtFast_ret,
    CallDelegateInvoke_void,
    CallDelegateInvoke_ret,
    CallDelegateInvoke_ret_expand,
    CallDelegateBeginInvoke,
    CallDelegateEndInvoke_void,
    CallDelegateEndInvoke_ret,
    CallPInvoke_void,
    CallPInvoke_ret,
    CallPInvoke_ret_expand,
    CallInd_void,
    CallInd_ret,
    CallInd_ret_expand,
    BoxRefInplace,
    NewObjInterp,
    NewValueTypeInterp,
    AllocObjectForCtor,
    InitValueTypeForCtor,
    NewObjAot,
    NewValueTypeAot,
    Throw,
    Rethrow,
    LeaveTryWithFinally,
    LeaveCatchWithFinally,
    LeaveCatchWithoutFinally,
    EndFilter,
    EndFinally,
    EndFault,
    NewDelegateFast,
    NewDelegateSlow,
    CallNullableCtor,
    CallNullableGetValueOrDefault,
    CallNullableGetValue,
    CallNullableHasValue,
    CallArrayGetGenericValueImpl,
    CallArraySetGenericValueImpl,
    CallInterlockedCompareExchangeI4,
    CallInterlockedCompareExchangeI8,
    CallInterlockedCompareExchangeRef,
    CallInterlockedExchangeI4,
    CallInterlockedExchangeI8,
    CallInterlockedExchangeRef,
    CallJitHelpersUnsafeEnumCastI4,
    CallJitHelpersUnsafeEnumCastI8,
    CallAssemblyGetExecutingAssembly,
    CallMethodBaseGetCurrentMethod,
    CallUnityEngineVector2Ctor2,
    CallUnityEngineVector3Ctor2,
    CallUnityEngineVector3Ctor3,
    CallUnityEngineVector4Ctor2,
    CallUnityEngineVector4Ctor3,
    CallUnityEngineVector4Ctor4,
    CallActivatorCreateInstanceValueType,
    CallActivatorCreateInstanceReferenceType,
    CallGetEnumLongHashCode,
    NewStringCharArray,
    NewStringRepeatChar,
    NewStringCharArrayRange,
    NewNullable,
    NewMdArrayLengths,
    NewMdArrayLengthsBounds,
    NewSystemObject,
    NewVector2,
    NewVector3_2,
    NewVector3_3,
    NewVector4_2,
    NewVector4_3,
    NewVector4_4,
    GetMdArrayElementI1,
    GetMdArrayElementU1,
    GetMdArrayElementI2,
    GetMdArrayElementU2,
    GetMdArrayElementI4,
    GetMdArrayElementI8,
    GetMdArrayElementN,
    GetMdArrayElementAddress,
    SetMdArrayElementI1,
    SetMdArrayElementU1,
    SetMdArrayElementI2,
    SetMdArrayElementU2,
    SetMdArrayElementI4,
    SetMdArrayElementI8,
    SetMdArrayElementRef,
    SetMdArrayElementN,
    SetMdArrayElementWriteBarrierN,
    LdfldAny_L,
    LdvfldAny_L,
    Ldflda_L,
    StfldRef_L,
    StfldAny_L,
    StfldAnyRef_L,
    CallGeneralStatic_v_0,
    CallGeneralStatic_i1_0,
    CallGeneralStatic_u1_0,
    CallGeneralStatic_i2_0,
    CallGeneralStatic_u2_0,
    CallGeneralStatic_i4_0,
    CallGeneralStatic_i8_0,
    CallGeneralStatic_f4_0,
    CallGeneralStatic_f8_0,
    CallGeneralStatic_v_i1_1,
    CallGeneralStatic_i1_i1_1,
    CallGeneralStatic_v_i1_2,
    CallGeneralStatic_i1_i1_2,
    CallGeneralStatic_v_i1_3,
    CallGeneralStatic_i1_i1_3,
    CallGeneralStatic_v_i1_4,
    CallGeneralStatic_i1_i1_4,
    CallGeneralStatic_v_u1_1,
    CallGeneralStatic_u1_u1_1,
    CallGeneralStatic_v_u1_2,
    CallGeneralStatic_u1_u1_2,
    CallGeneralStatic_v_u1_3,
    CallGeneralStatic_u1_u1_3,
    CallGeneralStatic_v_u1_4,
    CallGeneralStatic_u1_u1_4,
    CallGeneralStatic_v_i2_1,
    CallGeneralStatic_i2_i2_1,
    CallGeneralStatic_v_i2_2,
    CallGeneralStatic_i2_i2_2,
    CallGeneralStatic_v_i2_3,
    CallGeneralStatic_i2_i2_3,
    CallGeneralStatic_v_i2_4,
    CallGeneralStatic_i2_i2_4,
    CallGeneralStatic_v_u2_1,
    CallGeneralStatic_u2_u2_1,
    CallGeneralStatic_v_u2_2,
    CallGeneralStatic_u2_u2_2,
    CallGeneralStatic_v_u2_3,
    CallGeneralStatic_u2_u2_3,
    CallGeneralStatic_v_u2_4,
    CallGeneralStatic_u2_u2_4,
    CallGeneralStatic_v_i4_1,
    CallGeneralStatic_i4_i4_1,
    CallGeneralStatic_v_i4_2,
    CallGeneralStatic_i4_i4_2,
    CallGeneralStatic_v_i4_3,
    CallGeneralStatic_i4_i4_3,
    CallGeneralStatic_v_i4_4,
    CallGeneralStatic_i4_i4_4,
    CallGeneralStatic_v_i8_1,
    CallGeneralStatic_i8_i8_1,
    CallGeneralStatic_v_i8_2,
    CallGeneralStatic_i8_i8_2,
    CallGeneralStatic_v_i8_3,
    CallGeneralStatic_i8_i8_3,
    CallGeneralStatic_v_i8_4,
    CallGeneralStatic_i8_i8_4,
    CallGeneralStatic_v_f4_1,
    CallGeneralStatic_f4_f4_1,
    CallGeneralStatic_v_f4_2,
    CallGeneralStatic_f4_f4_2,
    CallGeneralStatic_v_f4_3,
    CallGeneralStatic_f4_f4_3,
    CallGeneralStatic_v_f4_4,
    CallGeneralStatic_f4_f4_4,
    CallGeneralStatic_v_f8_1,
    CallGeneralStatic_f8_f8_1,
    CallGeneralStatic_v_f8_2,
    CallGeneralStatic_f8_f8_2,
    CallGeneralStatic_v_f8_3,
    CallGeneralStatic_f8_f8_3,
    CallGeneralStatic_v_f8_4,
    CallGeneralStatic_f8_f8_4,
    CallGeneralInstance_v_0,
    CallGeneralInstance_i1_0,
    CallGeneralInstance_u1_0,
    CallGeneralInstance_i2_0,
    CallGeneralInstance_u2_0,
    CallGeneralInstance_i4_0,
    CallGeneralInstance_i8_0,
    CallGeneralInstance_f4_0,
    CallGeneralInstance_f8_0,
    CallGeneralInstance_v_i1_1,
    CallGeneralInstance_i1_i1_1,
    CallGeneralInstance_v_i1_2,
    CallGeneralInstance_i1_i1_2,
    CallGeneralInstance_v_i1_3,
    CallGeneralInstance_i1_i1_3,
    CallGeneralInstance_v_i1_4,
    CallGeneralInstance_i1_i1_4,
    CallGeneralInstance_v_u1_1,
    CallGeneralInstance_u1_u1_1,
    CallGeneralInstance_v_u1_2,
    CallGeneralInstance_u1_u1_2,
    CallGeneralInstance_v_u1_3,
    CallGeneralInstance_u1_u1_3,
    CallGeneralInstance_v_u1_4,
    CallGeneralInstance_u1_u1_4,
    CallGeneralInstance_v_i2_1,
    CallGeneralInstance_i2_i2_1,
    CallGeneralInstance_v_i2_2,
    CallGeneralInstance_i2_i2_2,
    CallGeneralInstance_v_i2_3,
    CallGeneralInstance_i2_i2_3,
    CallGeneralInstance_v_i2_4,
    CallGeneralInstance_i2_i2_4,
    CallGeneralInstance_v_u2_1,
    CallGeneralInstance_u2_u2_1,
    CallGeneralInstance_v_u2_2,
    CallGeneralInstance_u2_u2_2,
    CallGeneralInstance_v_u2_3,
    CallGeneralInstance_u2_u2_3,
    CallGeneralInstance_v_u2_4,
    CallGeneralInstance_u2_u2_4,
    CallGeneralInstance_v_i4_1,
    CallGeneralInstance_i4_i4_1,
    CallGeneralInstance_v_i4_2,
    CallGeneralInstance_i4_i4_2,
    CallGeneralInstance_v_i4_3,
    CallGeneralInstance_i4_i4_3,
    CallGeneralInstance_v_i4_4,
    CallGeneralInstance_i4_i4_4,
    CallGeneralInstance_v_i8_1,
    CallGeneralInstance_i8_i8_1,
    CallGeneralInstance_v_i8_2,
    CallGeneralInstance_i8_i8_2,
    CallGeneralInstance_v_i8_3,
    CallGeneralInstance_i8_i8_3,
    CallGeneralInstance_v_i8_4,
    CallGeneralInstance_i8_i8_4,
    CallGeneralInstance_v_f4_1,
    CallGeneralInstance_f4_f4_1,
    CallGeneralInstance_v_f4_2,
    CallGeneralInstance_f4_f4_2,
    CallGeneralInstance_v_f4_3,
    CallGeneralInstance_f4_f4_3,
    CallGeneralInstance_v_f4_4,
    CallGeneralInstance_f4_f4_4,
    CallGeneralInstance_v_f8_1,
    CallGeneralInstance_f8_f8_1,
    CallGeneralInstance_v_f8_2,
    CallGeneralInstance_f8_f8_2,
    CallGeneralInstance_v_f8_3,
    CallGeneralInstance_f8_f8_3,
    CallGeneralInstance_v_f8_4,
    CallGeneralInstance_f8_f8_4,
    LdsfldDirectI1,
    LdsfldDirectU1,
    LdsfldDirectI2,
    LdsfldDirectU2,
    LdsfldDirectI4,
    LdsfldDirectI8,
    LdsfldDirect8,
    LdsfldDirect12,
    LdsfldDirect16,
    LdsfldaDirect,
    LdsfldDirectAny,
    StsfldDirectI1,
    StsfldDirectI2,
    StsfldDirectI4,
    StsfldDirectI8,
    StsfldDirectRef,
    StsfldDirect8,
    StsfldDirect12,
    StsfldDirect16,
    StsfldDirectAny,
    StsfldDirectAnyRef,

    //!!!}}OPCODE_ENUM
};

//!!!{{OPCODE_DEFS
struct LdLocI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLocI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLocI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLocI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdNull
{
    OpcodeEnum __opcode;
    uint16_t dst;
};

static_assert(sizeof(LdNull) % 4 == 0, "instruction size must be a multiple of one word");

struct LdcI4I1
{
    OpcodeEnum __opcode;
    int8_t value;
    uint8_t __padding_0;
    uint16_t dst;
    uint8_t __padding_1;
    uint8_t __padding_2;
};

static_assert(sizeof(LdcI4I1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdcI4I2
{
    OpcodeEnum __opcode;
    int16_t value;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdcI4I2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdcI4I4
{
    OpcodeEnum __opcode;
    uint16_t dst;
    int32_t value;
};

static_assert(sizeof(LdcI4I4) % 4 == 0, "instruction size must be a multiple of one word");

struct Br
{
    OpcodeEnum __opcode;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(Br) % 4 == 0, "instruction size must be a multiple of one word");

struct BrTrueI4
{
    OpcodeEnum __opcode;
    uint16_t condition;
    int32_t target;
};

static_assert(sizeof(BrTrueI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BrFalseI4
{
    OpcodeEnum __opcode;
    uint16_t condition;
    int32_t target;
};

static_assert(sizeof(BrFalseI4) % 4 == 0, "instruction size must be a multiple of one word");

struct AddI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(AddI4) % 4 == 0, "instruction size must be a multiple of one word");

struct SubI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(SubI4) % 4 == 0, "instruction size must be a multiple of one word");

struct MulI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(MulI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldI4
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdfldI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldI8
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdfldI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldI4
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(StfldI4) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldRef
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(StfldRef) % 4 == 0, "instruction size must be a multiple of one word");

struct RetVoid
{
    OpcodeEnum __opcode;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(RetVoid) % 4 == 0, "instruction size must be a multiple of one word");

struct RetI4
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(RetI4) % 4 == 0, "instruction size must be a multiple of one word");

struct RetI8
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(RetI8) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInterp_void
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t frame_base;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallInterp_void) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInterp_ret
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t frame_base;
    uint16_t ret;
};

static_assert(sizeof(CallInterp_ret) % 4 == 0, "instruction size must be a multiple of one word");

struct Nop
{
    OpcodeEnum __opcode;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(Nop) % 4 == 0, "instruction size must be a multiple of one word");

struct InitLocals1
{
    OpcodeEnum __opcode;
    uint16_t offset;
};

static_assert(sizeof(InitLocals1) % 4 == 0, "instruction size must be a multiple of one word");

struct InitLocals2
{
    OpcodeEnum __opcode;
    uint16_t offset;
};

static_assert(sizeof(InitLocals2) % 4 == 0, "instruction size must be a multiple of one word");

struct InitLocals3
{
    OpcodeEnum __opcode;
    uint16_t offset;
};

static_assert(sizeof(InitLocals3) % 4 == 0, "instruction size must be a multiple of one word");

struct InitLocals4
{
    OpcodeEnum __opcode;
    uint16_t offset;
};

static_assert(sizeof(InitLocals4) % 4 == 0, "instruction size must be a multiple of one word");

struct InitLocals
{
    OpcodeEnum __opcode;
    uint16_t offset;
    uint16_t size;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(InitLocals) % 4 == 0, "instruction size must be a multiple of one word");

struct Arglist
{
    OpcodeEnum __opcode;
    uint16_t dst;
};

static_assert(sizeof(Arglist) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLocI1
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLocI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLocU1
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLocU1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLocI2
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLocI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLocU2
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLocU2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLoc16
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLoc16) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLoc24
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLoc24) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLoc32
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLoc32) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLocAny
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint16_t size;
};

static_assert(sizeof(LdLocAny) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLoca
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLoca) % 4 == 0, "instruction size must be a multiple of one word");

struct StLocI1
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StLocI1) % 4 == 0, "instruction size must be a multiple of one word");

struct StLocI2
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StLocI2) % 4 == 0, "instruction size must be a multiple of one word");

struct StLocI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StLocI4) % 4 == 0, "instruction size must be a multiple of one word");

struct StLocI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StLocI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StLoc16
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StLoc16) % 4 == 0, "instruction size must be a multiple of one word");

struct StLoc24
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StLoc24) % 4 == 0, "instruction size must be a multiple of one word");

struct StLoc32
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StLoc32) % 4 == 0, "instruction size must be a multiple of one word");

struct StLocAny
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint16_t size;
};

static_assert(sizeof(StLocAny) % 4 == 0, "instruction size must be a multiple of one word");

struct LdcI8I1
{
    OpcodeEnum __opcode;
    int8_t value;
    uint8_t __padding_0;
    uint16_t dst;
    uint8_t __padding_1;
    uint8_t __padding_2;
};

static_assert(sizeof(LdcI8I1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdcI8I2
{
    OpcodeEnum __opcode;
    int16_t value;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdcI8I2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdcI8I4
{
    OpcodeEnum __opcode;
    uint16_t dst;
    int32_t value;
};

static_assert(sizeof(LdcI8I4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdcI8I8
{
    OpcodeEnum __opcode;
    uint16_t dst;
    uint32_t value_lo;
    uint32_t value_hi;
};

static_assert(sizeof(LdcI8I8) % 4 == 0, "instruction size must be a multiple of one word");

struct StcI4
{
    OpcodeEnum __opcode;
    uint16_t dst;
    int32_t value;
};

static_assert(sizeof(StcI4) % 4 == 0, "instruction size must be a multiple of one word");

struct StcI8
{
    OpcodeEnum __opcode;
    uint16_t dst;
    uint32_t value_lo;
    uint32_t value_hi;
};

static_assert(sizeof(StcI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StcI4I1
{
    OpcodeEnum __opcode;
    int8_t value;
    uint8_t __padding_0;
    uint16_t dst;
    uint8_t __padding_1;
    uint8_t __padding_2;
};

static_assert(sizeof(StcI4I1) % 4 == 0, "instruction size must be a multiple of one word");

struct StcI4I2
{
    OpcodeEnum __opcode;
    uint16_t dst;
    int16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StcI4I2) % 4 == 0, "instruction size must be a multiple of one word");

struct StcI8I1
{
    OpcodeEnum __opcode;
    int8_t value;
    uint8_t __padding_0;
    uint16_t dst;
    uint8_t __padding_1;
    uint8_t __padding_2;
};

static_assert(sizeof(StcI8I1) % 4 == 0, "instruction size must be a multiple of one word");

struct StcI8I2
{
    OpcodeEnum __opcode;
    uint16_t dst;
    int16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StcI8I2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdStr
{
    OpcodeEnum __opcode;
    uint16_t str_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdStr) % 4 == 0, "instruction size must be a multiple of one word");

struct BrTrueI8
{
    OpcodeEnum __opcode;
    uint16_t condition;
    int32_t target;
};

static_assert(sizeof(BrTrueI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BrFalseI8
{
    OpcodeEnum __opcode;
    uint16_t condition;
    int32_t target;
};

static_assert(sizeof(BrFalseI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BeqI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BeqI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BeqI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BeqI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BeqR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BeqR4) % 4 == 0, "instruction size must be a multiple of one word");

struct BeqR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BeqR8) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgeI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgeI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgeR4) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgeR8) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgtI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgtI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgtR4) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgtR8) % 4 == 0, "instruction size must be a multiple of one word");

struct BleI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BleI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BleI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BleI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BleR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BleR4) % 4 == 0, "instruction size must be a multiple of one word");

struct BleR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BleR8) % 4 == 0, "instruction size must be a multiple of one word");

struct BltI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BltI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BltI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BltI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BltR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BltR4) % 4 == 0, "instruction size must be a multiple of one word");

struct BltR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BltR8) % 4 == 0, "instruction size must be a multiple of one word");

struct BneUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BneUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BneUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BneUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BneUnR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BneUnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct BneUnR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BneUnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgeUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgeUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeUnR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgeUnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeUnR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgeUnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgtUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgtUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtUnR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgtUnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtUnR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BgtUnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct BleUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BleUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BleUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BleUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BleUnR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BleUnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct BleUnR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BleUnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct BltUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BltUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct BltUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BltUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct BltUnR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BltUnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct BltUnR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(BltUnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct Switch
{
    OpcodeEnum __opcode;
    uint16_t index;
    uint32_t targets;
};

static_assert(sizeof(Switch) % 4 == 0, "instruction size must be a multiple of one word");

struct LdIndI1
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdIndI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdIndU1
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdIndU1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdIndI2
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdIndI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdIndI2Unaligned
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdIndI2Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct LdIndU2
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdIndU2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdIndU2Unaligned
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdIndU2Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct LdIndI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdIndI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdIndI4Unaligned
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdIndI4Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct LdIndI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdIndI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdIndI8Unaligned
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdIndI8Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI1
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI1) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI2
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI2) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI2Unaligned
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI2Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI4) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI4Unaligned
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI4Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI8Unaligned
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI8Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI8I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI8I4) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI8I4Unaligned
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI8I4Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI8U4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI8U4) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndI8U4Unaligned
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndI8U4Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct StIndRef
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StIndRef) % 4 == 0, "instruction size must be a multiple of one word");

struct AddI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(AddI8) % 4 == 0, "instruction size must be a multiple of one word");

struct AddR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(AddR4) % 4 == 0, "instruction size must be a multiple of one word");

struct AddR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(AddR8) % 4 == 0, "instruction size must be a multiple of one word");

struct SubI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(SubI8) % 4 == 0, "instruction size must be a multiple of one word");

struct SubR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(SubR4) % 4 == 0, "instruction size must be a multiple of one word");

struct SubR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(SubR8) % 4 == 0, "instruction size must be a multiple of one word");

struct MulI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(MulI8) % 4 == 0, "instruction size must be a multiple of one word");

struct MulR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(MulR4) % 4 == 0, "instruction size must be a multiple of one word");

struct MulR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(MulR8) % 4 == 0, "instruction size must be a multiple of one word");

struct DivI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(DivI4) % 4 == 0, "instruction size must be a multiple of one word");

struct DivI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(DivI8) % 4 == 0, "instruction size must be a multiple of one word");

struct DivR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(DivR4) % 4 == 0, "instruction size must be a multiple of one word");

struct DivR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(DivR8) % 4 == 0, "instruction size must be a multiple of one word");

struct DivUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(DivUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct DivUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(DivUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct RemI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(RemI4) % 4 == 0, "instruction size must be a multiple of one word");

struct RemI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(RemI8) % 4 == 0, "instruction size must be a multiple of one word");

struct RemR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(RemR4) % 4 == 0, "instruction size must be a multiple of one word");

struct RemR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(RemR8) % 4 == 0, "instruction size must be a multiple of one word");

struct RemUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(RemUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct RemUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(RemUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct AndI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(AndI4) % 4 == 0, "instruction size must be a multiple of one word");

struct AndI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(AndI8) % 4 == 0, "instruction size must be a multiple of one word");

struct OrI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(OrI4) % 4 == 0, "instruction size must be a multiple of one word");

struct OrI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(OrI8) % 4 == 0, "instruction size must be a multiple of one word");

struct XorI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(XorI4) % 4 == 0, "instruction size must be a multiple of one word");

struct XorI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(XorI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ShlI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(ShlI4) % 4 == 0, "instruction size must be a multiple of one word");

struct ShlI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(ShlI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ShrI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(ShrI4) % 4 == 0, "instruction size must be a multiple of one word");

struct ShrI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(ShrI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ShrUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(ShrUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct ShrUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(ShrUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct AddI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(AddI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct AddI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(AddI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct AddR4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(AddR4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct AddR8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(AddR8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct SubI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(SubI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct SubI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(SubI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct SubR4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(SubR4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct SubR8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(SubR8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct MulI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(MulI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct MulI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(MulI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct MulR4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(MulR4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct MulR8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(MulR8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct DivI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(DivI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct DivI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(DivI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct DivR4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(DivR4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct DivR8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(DivR8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct RemI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(RemI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct RemI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(RemI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct RemR4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(RemR4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct RemR8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(RemR8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct DivUnI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(DivUnI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct DivUnI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(DivUnI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct RemUnI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(RemUnI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct RemUnI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(RemUnI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct AndI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(AndI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct AndI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(AndI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct OrI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(OrI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct OrI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(OrI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct XorI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t imm;
};

static_assert(sizeof(XorI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct XorI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t imm_lo;
    uint32_t imm_hi;
};

static_assert(sizeof(XorI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct AddI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(AddI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct SubI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(SubI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct MulI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(MulI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct DivI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(DivI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct RemI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(RemI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct DivUnI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(DivUnI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct RemUnI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(RemUnI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct AndI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(AndI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct OrI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(OrI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct XorI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(XorI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct ShlI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(ShlI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct ShrI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(ShrI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct ShrUnI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(ShrUnI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct AddI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(AddI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct SubI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(SubI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct MulI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(MulI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct DivI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(DivI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct RemI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(RemI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct DivUnI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(DivUnI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct RemUnI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(RemUnI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct AndI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(AndI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct OrI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(OrI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct XorI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(XorI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct ShlI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(ShlI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct ShrI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(ShrI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct ShrUnI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint16_t dst;
};

static_assert(sizeof(ShrUnI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BeqI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    int32_t imm;
    int32_t target;
};

static_assert(sizeof(BeqI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BeqI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BeqI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BneUnI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    int32_t imm;
    int32_t target;
};

static_assert(sizeof(BneUnI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BneUnI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BneUnI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    int32_t imm;
    int32_t target;
};

static_assert(sizeof(BgeI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BgeI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    int32_t imm;
    int32_t target;
};

static_assert(sizeof(BgtI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BgtI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BleI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    int32_t imm;
    int32_t target;
};

static_assert(sizeof(BleI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BleI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BleI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BltI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    int32_t imm;
    int32_t target;
};

static_assert(sizeof(BltI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BltI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BltI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeUnI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    int32_t imm;
    int32_t target;
};

static_assert(sizeof(BgeUnI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeUnI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BgeUnI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtUnI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    int32_t imm;
    int32_t target;
};

static_assert(sizeof(BgtUnI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtUnI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BgtUnI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BleUnI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    int32_t imm;
    int32_t target;
};

static_assert(sizeof(BleUnI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BleUnI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BleUnI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BltUnI4Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    int32_t imm;
    int32_t target;
};

static_assert(sizeof(BltUnI4Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BltUnI4ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BltUnI4ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BeqI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint32_t imm_lo;
    uint32_t imm_hi;
    int32_t target;
};

static_assert(sizeof(BeqI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BeqI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BeqI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BneUnI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint32_t imm_lo;
    uint32_t imm_hi;
    int32_t target;
};

static_assert(sizeof(BneUnI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BneUnI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BneUnI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint32_t imm_lo;
    uint32_t imm_hi;
    int32_t target;
};

static_assert(sizeof(BgeI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BgeI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint32_t imm_lo;
    uint32_t imm_hi;
    int32_t target;
};

static_assert(sizeof(BgtI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BgtI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BleI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint32_t imm_lo;
    uint32_t imm_hi;
    int32_t target;
};

static_assert(sizeof(BleI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BleI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BleI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BltI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint32_t imm_lo;
    uint32_t imm_hi;
    int32_t target;
};

static_assert(sizeof(BltI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BltI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BltI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeUnI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint32_t imm_lo;
    uint32_t imm_hi;
    int32_t target;
};

static_assert(sizeof(BgeUnI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BgeUnI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BgeUnI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtUnI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint32_t imm_lo;
    uint32_t imm_hi;
    int32_t target;
};

static_assert(sizeof(BgtUnI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BgtUnI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BgtUnI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BleUnI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint32_t imm_lo;
    uint32_t imm_hi;
    int32_t target;
};

static_assert(sizeof(BleUnI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BleUnI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BleUnI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct BltUnI8Imm
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint32_t imm_lo;
    uint32_t imm_hi;
    int32_t target;
};

static_assert(sizeof(BltUnI8Imm) % 4 == 0, "instruction size must be a multiple of one word");

struct BltUnI8ImmI1
{
    OpcodeEnum __opcode;
    int8_t imm;
    uint8_t __padding_0;
    uint16_t arg1;
    uint8_t __padding_1;
    uint8_t __padding_2;
    int32_t target;
};

static_assert(sizeof(BltUnI8ImmI1) % 4 == 0, "instruction size must be a multiple of one word");

struct NegI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NegI4) % 4 == 0, "instruction size must be a multiple of one word");

struct NegI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NegI8) % 4 == 0, "instruction size must be a multiple of one word");

struct NegR4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NegR4) % 4 == 0, "instruction size must be a multiple of one word");

struct NegR8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NegR8) % 4 == 0, "instruction size must be a multiple of one word");

struct NotI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NotI4) % 4 == 0, "instruction size must be a multiple of one word");

struct NotI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NotI8) % 4 == 0, "instruction size must be a multiple of one word");

struct AddOvfI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(AddOvfI4) % 4 == 0, "instruction size must be a multiple of one word");

struct AddOvfI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(AddOvfI8) % 4 == 0, "instruction size must be a multiple of one word");

struct AddOvfUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(AddOvfUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct AddOvfUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(AddOvfUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct MulOvfI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(MulOvfI4) % 4 == 0, "instruction size must be a multiple of one word");

struct MulOvfI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(MulOvfI8) % 4 == 0, "instruction size must be a multiple of one word");

struct MulOvfUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(MulOvfUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct MulOvfUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(MulOvfUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct SubOvfI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(SubOvfI4) % 4 == 0, "instruction size must be a multiple of one word");

struct SubOvfI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(SubOvfI8) % 4 == 0, "instruction size must be a multiple of one word");

struct SubOvfUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(SubOvfUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct SubOvfUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(SubOvfUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI1I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI1I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI1I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI1I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI1R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI1R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI1R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI1R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU1I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU1I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU1I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU1I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU1R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU1R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU1R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU1R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI2I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI2I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI2I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI2I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI2R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI2R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI2R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI2R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU2I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU2I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU2I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU2I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU2R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU2R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU2R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU2R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI4I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI4I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI4R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI4R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI4R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI4R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU4I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU4I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU4R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU4R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU4R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU4R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI8I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI8I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI8U4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI8U4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI8R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI8R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvI8R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvI8R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU8I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU8I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU8R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU8R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvU8R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvU8R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvR4I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvR4I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvR4I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvR4I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvR4R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvR4R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvR8I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvR8I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvR8I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvR8I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvR8R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvR8R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI1I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI1I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI1I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI1I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI1R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI1R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI1R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI1R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU1I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU1I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU1I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU1I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU1R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU1R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU1R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU1R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI2I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI2I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI2I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI2I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI2R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI2R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI2R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI2R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU2I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU2I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU2I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU2I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU2R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU2R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU2R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU2R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI4I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI4I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI4R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI4R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI4R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI4R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU4I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU4I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU4I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU4I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU4R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU4R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU4R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU4R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI8R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI8R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI8R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI8R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU8I4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU8I4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU8I8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU8I8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU8R4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU8R4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU8R8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU8R8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI1UnI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI1UnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI1UnI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI1UnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI1UnR4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI1UnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI1UnR8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI1UnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU1UnI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU1UnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU1UnI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU1UnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU1UnR4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU1UnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU1UnR8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU1UnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI2UnI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI2UnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI2UnI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI2UnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI2UnR4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI2UnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI2UnR8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI2UnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU2UnI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU2UnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU2UnI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU2UnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU2UnR4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU2UnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU2UnR8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU2UnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI4UnI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI4UnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI4UnI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI4UnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI4UnR4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI4UnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI4UnR8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI4UnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU4UnI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU4UnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU4UnR4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU4UnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU4UnR8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU4UnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI8UnI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI8UnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI8UnR4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI8UnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfI8UnR8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfI8UnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU8UnR4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU8UnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct ConvOvfU8UnR8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(ConvOvfU8UnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct CeqI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CeqI4) % 4 == 0, "instruction size must be a multiple of one word");

struct CeqI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CeqI8) % 4 == 0, "instruction size must be a multiple of one word");

struct CeqR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CeqR4) % 4 == 0, "instruction size must be a multiple of one word");

struct CeqR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CeqR8) % 4 == 0, "instruction size must be a multiple of one word");

struct CgtI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CgtI4) % 4 == 0, "instruction size must be a multiple of one word");

struct CgtI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CgtI8) % 4 == 0, "instruction size must be a multiple of one word");

struct CgtR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CgtR4) % 4 == 0, "instruction size must be a multiple of one word");

struct CgtR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CgtR8) % 4 == 0, "instruction size must be a multiple of one word");

struct CgtUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CgtUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct CgtUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CgtUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct CgtUnR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CgtUnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct CgtUnR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CgtUnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct CltI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CltI4) % 4 == 0, "instruction size must be a multiple of one word");

struct CltI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CltI8) % 4 == 0, "instruction size must be a multiple of one word");

struct CltR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CltR4) % 4 == 0, "instruction size must be a multiple of one word");

struct CltR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CltR8) % 4 == 0, "instruction size must be a multiple of one word");

struct CltUnI4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CltUnI4) % 4 == 0, "instruction size must be a multiple of one word");

struct CltUnI8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CltUnI8) % 4 == 0, "instruction size must be a multiple of one word");

struct CltUnR4
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CltUnR4) % 4 == 0, "instruction size must be a multiple of one word");

struct CltUnR8
{
    OpcodeEnum __opcode;
    uint16_t arg1;
    uint16_t arg2;
    uint16_t dst;
};

static_assert(sizeof(CltUnR8) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObjI1
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObjI1) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObjI2
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObjI2) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObjI2Unaligned
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObjI2Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObjI4
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObjI4) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObjI4Unaligned
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObjI4Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObjI8
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObjI8) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObjI8Unaligned
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObjI8Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObj12
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObj12) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObj16
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObj16) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObj20
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObj20) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObj24
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObj24) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObjRef
{
    OpcodeEnum __opcode;
    uint16_t addr;
};

static_assert(sizeof(InitObjRef) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObjAny
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t size;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(InitObjAny) % 4 == 0, "instruction size must be a multiple of one word");

struct InitObjAnyRef
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t size;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(InitObjAnyRef) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObjI1
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CpObjI1) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObjI2
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CpObjI2) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObjI4
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CpObjI4) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObjI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CpObjI8) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObj12
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CpObj12) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObj16
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CpObj16) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObj20
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CpObj20) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObj24
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CpObj24) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObjRef
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CpObjRef) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObjAny
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint16_t size;
};

static_assert(sizeof(CpObjAny) % 4 == 0, "instruction size must be a multiple of one word");

struct CpObjAnyRef
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint16_t size;
};

static_assert(sizeof(CpObjAnyRef) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObjI1
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdObjI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObjI2
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdObjI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObjI4
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdObjI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObjI8
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdObjI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObj12
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdObj12) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObj16
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdObj16) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObj20
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdObj20) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObj24
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdObj24) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObjRef
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdObjRef) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObjAny
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint16_t size;
};

static_assert(sizeof(LdObjAny) % 4 == 0, "instruction size must be a multiple of one word");

struct LdObjAnyRef
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint16_t size;
};

static_assert(sizeof(LdObjAnyRef) % 4 == 0, "instruction size must be a multiple of one word");

struct StObjRef
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t addr;
    uint16_t size;
};

static_assert(sizeof(StObjRef) % 4 == 0, "instruction size must be a multiple of one word");

struct StObjAny
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t addr;
    uint16_t size;
};

static_assert(sizeof(StObjAny) % 4 == 0, "instruction size must be a multiple of one word");

struct StObjAnyRef
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t addr;
    uint16_t size;
};

static_assert(sizeof(StObjAnyRef) % 4 == 0, "instruction size must be a multiple of one word");

struct CastClass
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(CastClass) % 4 == 0, "instruction size must be a multiple of one word");

struct IsInst
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(IsInst) % 4 == 0, "instruction size must be a multiple of one word");

struct Box
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(Box) % 4 == 0, "instruction size must be a multiple of one word");

struct Unbox
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(Unbox) % 4 == 0, "instruction size must be a multiple of one word");

struct UnboxAny
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(UnboxAny) % 4 == 0, "instruction size must be a multiple of one word");

struct NewArr
{
    OpcodeEnum __opcode;
    uint16_t length;
    uint16_t dst;
    uint16_t arr_klass_idx;
};

static_assert(sizeof(NewArr) % 4 == 0, "instruction size must be a multiple of one word");

struct LdLen
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdLen) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldelema
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(Ldelema) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemaReadOnly
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdelemaReadOnly) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemI1
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemU1
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemU1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemI2
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemU2
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemU2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemI4
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemR4
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemR4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemR8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemR8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemRef
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemRef) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemRefWithCheck
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdelemRefWithCheck) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemAny
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdelemAny) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemI1
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemI1) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemI2
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemI2) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemI4
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemI4) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemR4
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemR4) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemR8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemR8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemRef
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemRef) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemRefWithCheck
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StelemRefWithCheck) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemAny
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StelemAny) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemAnyRef
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StelemAnyRef) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemaIndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdelemaIndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemaReadOnlyIndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdelemaReadOnlyIndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemI1IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemI1IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemU1IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemU1IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemI2IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemI2IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemU2IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemU2IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemI4IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemI4IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemI8IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemI8IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemR4IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemR4IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemR8IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemR8IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemRefIndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(LdelemRefIndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemRefWithCheckIndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdelemRefWithCheckIndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdelemAnyIndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdelemAnyIndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemI1IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemI1IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemI2IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemI2IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemI4IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemI4IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemI8IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemI8IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemR4IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemR4IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemR8IndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemR8IndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemRefIndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(StelemRefIndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemRefWithCheckIndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StelemRefWithCheckIndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemAnyIndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StelemAnyIndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StelemAnyRefIndexI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
    uint16_t ele_klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StelemAnyRefIndexI8) % 4 == 0, "instruction size must be a multiple of one word");

struct MkRefAny
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(MkRefAny) % 4 == 0, "instruction size must be a multiple of one word");

struct RefAnyVal
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(RefAnyVal) % 4 == 0, "instruction size must be a multiple of one word");

struct RefAnyType
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(RefAnyType) % 4 == 0, "instruction size must be a multiple of one word");

struct LdToken
{
    OpcodeEnum __opcode;
    uint16_t token_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdToken) % 4 == 0, "instruction size must be a multiple of one word");

struct CkfiniteR4
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(CkfiniteR4) % 4 == 0, "instruction size must be a multiple of one word");

struct CkfiniteR8
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(CkfiniteR8) % 4 == 0, "instruction size must be a multiple of one word");

struct LocAllocU4
{
    OpcodeEnum __opcode;
    uint16_t size;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LocAllocU4) % 4 == 0, "instruction size must be a multiple of one word");

struct LocAllocU8
{
    OpcodeEnum __opcode;
    uint16_t size;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LocAllocU8) % 4 == 0, "instruction size must be a multiple of one word");

struct InitBlk
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t value;
    uint16_t size;
};

static_assert(sizeof(InitBlk) % 4 == 0, "instruction size must be a multiple of one word");

struct CpBlk
{
    OpcodeEnum __opcode;
    uint16_t dst;
    uint16_t src;
    uint16_t size;
};

static_assert(sizeof(CpBlk) % 4 == 0, "instruction size must be a multiple of one word");

struct MemoryBarrier
{
    OpcodeEnum __opcode;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(MemoryBarrier) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldftn
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(Ldftn) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvirtftn
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t method_idx;
    uint16_t dst;
};

static_assert(sizeof(Ldvirtftn) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldI1
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdfldI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldU1
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdfldU1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldI2
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdfldI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldI2Unaligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdfldI2Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldU2
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdfldU2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldU2Unaligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdfldU2Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldfld8
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldfld8) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldfld8Aligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldfld8Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldfld12
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldfld12) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldfld12Aligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldfld12Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldfld16
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldfld16) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldfld16Aligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldfld16Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldfld20
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldfld20) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldfld24
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldfld24) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldfld28
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldfld28) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldfld32
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldfld32) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldAny
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
    uint16_t size;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldAny) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldI1
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdvfldI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldU1
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdvfldU1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldI2
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdvfldI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldI2Unaligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdvfldI2Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldU2
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdvfldU2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldU2Unaligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdvfldU2Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldI4
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdvfldI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldI8
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(LdvfldI8) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvfld8
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldvfld8) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvfld8Aligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldvfld8Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvfld12
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldvfld12) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvfld12Aligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldvfld12Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvfld16
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldvfld16) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvfld16Aligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldvfld16Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvfld20
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldvfld20) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvfld24
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldvfld24) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvfld28
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldvfld28) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldvfld32
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldvfld32) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldAny
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
    uint16_t size;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldAny) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldflda
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint16_t offset;
};

static_assert(sizeof(Ldflda) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRefI1
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRefI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRefU1
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRefU1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRefI2
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRefI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRefU2
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRefU2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRefI4
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRefI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRefI8
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRefI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRef12
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRef12) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRef16
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRef16) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRef20
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRef20) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRef24
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRef24) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRef28
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRef28) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefRef32
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefRef32) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldRefLdflda
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdfldRefLdflda) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRefI1
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRefI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRefU1
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRefU1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRefI2
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRefI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRefU2
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRefU2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRefI4
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRefI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRefI8
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRefI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRef12
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRef12) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRef16
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRef16) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRef20
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRef20) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRef24
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRef24) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRef28
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRef28) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldRef32
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t offset1;
    uint16_t offset2;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdvfldRef32) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldI1
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(StfldI1) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldI2
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(StfldI2) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldI2Unaligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(StfldI2Unaligned) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldI8
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(StfldI8) % 4 == 0, "instruction size must be a multiple of one word");

struct Stfld8
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(Stfld8) % 4 == 0, "instruction size must be a multiple of one word");

struct Stfld8Aligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(Stfld8Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Stfld12
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(Stfld12) % 4 == 0, "instruction size must be a multiple of one word");

struct Stfld12Aligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(Stfld12Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Stfld16
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(Stfld16) % 4 == 0, "instruction size must be a multiple of one word");

struct Stfld16Aligned
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(Stfld16Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Stfld20
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(Stfld20) % 4 == 0, "instruction size must be a multiple of one word");

struct Stfld24
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(Stfld24) % 4 == 0, "instruction size must be a multiple of one word");

struct Stfld28
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(Stfld28) % 4 == 0, "instruction size must be a multiple of one word");

struct Stfld32
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
};

static_assert(sizeof(Stfld32) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldAny
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
    uint16_t size;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StfldAny) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldAnyRef
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint16_t offset;
    uint16_t size;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StfldAnyRef) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldI1
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldU1
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldU1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldI2
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldU2
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldU2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldI4
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldI8
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldI8) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldsfld8
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(Ldsfld8) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldsfld8Aligned
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(Ldsfld8Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldsfld12
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(Ldsfld12) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldsfld12Aligned
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(Ldsfld12Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldsfld16
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(Ldsfld16) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldsfld16Aligned
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(Ldsfld16Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldAny
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t size;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldAny) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldsflda
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(Ldsflda) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldRvaData
{
    OpcodeEnum __opcode;
    uint16_t data;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldRvaData) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldI1
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(StsfldI1) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldI2
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(StsfldI2) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldI4
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(StsfldI4) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldI8
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(StsfldI8) % 4 == 0, "instruction size must be a multiple of one word");

struct Stsfld8
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(Stsfld8) % 4 == 0, "instruction size must be a multiple of one word");

struct Stsfld8Aligned
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(Stsfld8Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Stsfld12
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(Stsfld12) % 4 == 0, "instruction size must be a multiple of one word");

struct Stsfld12Aligned
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(Stsfld12Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct Stsfld16
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(Stsfld16) % 4 == 0, "instruction size must be a multiple of one word");

struct Stsfld16Aligned
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(Stsfld16Aligned) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldRef
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(StsfldRef) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldAny
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t size;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldAny) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldAnyRef
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t size;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldAnyRef) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldThreadStaticI1
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldThreadStaticI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldThreadStaticU1
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldThreadStaticU1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldThreadStaticI2
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldThreadStaticI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldThreadStaticU2
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldThreadStaticU2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldThreadStaticI4
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldThreadStaticI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldThreadStaticI8
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldThreadStaticI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldThreadStaticAny
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t size;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldThreadStaticAny) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldaThreadStatic
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t dst;
};

static_assert(sizeof(LdsfldaThreadStatic) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldThreadStaticI1
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(StsfldThreadStaticI1) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldThreadStaticI2
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(StsfldThreadStaticI2) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldThreadStaticI4
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(StsfldThreadStaticI4) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldThreadStaticI8
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(StsfldThreadStaticI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldThreadStaticRef
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t value;
};

static_assert(sizeof(StsfldThreadStaticRef) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldThreadStaticAny
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t size;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldThreadStaticAny) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldThreadStaticAnyRef
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t offset;
    uint16_t size;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldThreadStaticAnyRef) % 4 == 0, "instruction size must be a multiple of one word");

struct RetI1
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(RetI1) % 4 == 0, "instruction size must be a multiple of one word");

struct RetI2
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(RetI2) % 4 == 0, "instruction size must be a multiple of one word");

struct Ret12
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(Ret12) % 4 == 0, "instruction size must be a multiple of one word");

struct Ret16
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(Ret16) % 4 == 0, "instruction size must be a multiple of one word");

struct Ret20
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(Ret20) % 4 == 0, "instruction size must be a multiple of one word");

struct Ret24
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(Ret24) % 4 == 0, "instruction size must be a multiple of one word");

struct Ret28
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(Ret28) % 4 == 0, "instruction size must be a multiple of one word");

struct Ret32
{
    OpcodeEnum __opcode;
    uint16_t src;
};

static_assert(sizeof(Ret32) % 4 == 0, "instruction size must be a multiple of one word");

struct RetAny
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t size;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(RetAny) % 4 == 0, "instruction size must be a multiple of one word");

struct CallNativeInstance_void
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallNativeInstance_void) % 4 == 0, "instruction size must be a multiple of one word");

struct CallNativeStatic_void
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallNativeStatic_void) % 4 == 0, "instruction size must be a multiple of one word");

struct CallNativeInstance_ret
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallNativeInstance_ret) % 4 == 0, "instruction size must be a multiple of one word");

struct CallNativeStatic_ret
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallNativeStatic_ret) % 4 == 0, "instruction size must be a multiple of one word");

struct CallNativeInstance_ret_expand
{
    OpcodeEnum __opcode;
    uint8_t ret_location_type;
    uint8_t __padding_0;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint8_t __padding_1;
    uint8_t __padding_2;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallNativeInstance_ret_expand) % 4 == 0, "instruction size must be a multiple of one word");

struct CallNativeStatic_ret_expand
{
    OpcodeEnum __opcode;
    uint8_t ret_location_type;
    uint8_t __padding_0;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint8_t __padding_1;
    uint8_t __padding_2;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallNativeStatic_ret_expand) % 4 == 0, "instruction size must be a multiple of one word");

struct CallVirt_void
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallVirt_void) % 4 == 0, "instruction size must be a multiple of one word");

struct CallVirt_ret
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallVirt_ret) % 4 == 0, "instruction size must be a multiple of one word");

struct CallVirt_ret_expand
{
    OpcodeEnum __opcode;
    uint8_t ret_location_type;
    uint8_t __padding_0;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint8_t __padding_1;
    uint8_t __padding_2;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallVirt_ret_expand) % 4 == 0, "instruction size must be a multiple of one word");

struct CallVirtInterp_void
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallVirtInterp_void) % 4 == 0, "instruction size must be a multiple of one word");

struct CallVirtInterp_ret
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallVirtInterp_ret) % 4 == 0, "instruction size must be a multiple of one word");

struct CallVirtInterp_ret_expand
{
    OpcodeEnum __opcode;
    uint8_t ret_location_type;
    uint8_t __padding_0;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint8_t __padding_1;
    uint8_t __padding_2;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallVirtInterp_ret_expand) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInterpVirtFast_void
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t frame_base;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallInterpVirtFast_void) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInterpVirtFast_ret
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t frame_base;
    uint16_t ret;
};

static_assert(sizeof(CallInterpVirtFast_ret) % 4 == 0, "instruction size must be a multiple of one word");

struct CallDelegateInvoke_void
{
    OpcodeEnum __opcode;
    uint16_t invoke_param_count;
    uint16_t arg_idxs_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t managed2Native_static_idx;
    uint32_t managed2Native_instance_idx;
};

static_assert(sizeof(CallDelegateInvoke_void) % 4 == 0, "instruction size must be a multiple of one word");

struct CallDelegateInvoke_ret
{
    OpcodeEnum __opcode;
    uint16_t ret;
    uint16_t invoke_param_count;
    uint16_t ret_type_stack_object_size;
    uint16_t arg_idxs_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t managed2Native_static_idx;
    uint32_t managed2Native_instance_idx;
};

static_assert(sizeof(CallDelegateInvoke_ret) % 4 == 0, "instruction size must be a multiple of one word");

struct CallDelegateInvoke_ret_expand
{
    OpcodeEnum __opcode;
    uint8_t ret_location_type;
    uint8_t __padding_0;
    uint16_t ret;
    uint16_t invoke_param_count;
    uint16_t arg_idxs_idx;
    uint8_t __padding_1;
    uint8_t __padding_2;
    uint32_t managed2Native_static_idx;
    uint32_t managed2Native_instance_idx;
};

static_assert(sizeof(CallDelegateInvoke_ret_expand) % 4 == 0, "instruction size must be a multiple of one word");

struct CallDelegateBeginInvoke
{
    OpcodeEnum __opcode;
    uint16_t result;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
};

static_assert(sizeof(CallDelegateBeginInvoke) % 4 == 0, "instruction size must be a multiple of one word");

struct CallDelegateEndInvoke_void
{
    OpcodeEnum __opcode;
    uint16_t arg_idxs_idx;
    uint16_t method_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallDelegateEndInvoke_void) % 4 == 0, "instruction size must be a multiple of one word");

struct CallDelegateEndInvoke_ret
{
    OpcodeEnum __opcode;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint16_t method_idx;
};

static_assert(sizeof(CallDelegateEndInvoke_ret) % 4 == 0, "instruction size must be a multiple of one word");

struct CallPInvoke_void
{
    OpcodeEnum __opcode;
    uint16_t managed2Native_fp_idx;
    uint16_t pinvoke_method_ptr_idx;
    uint16_t arg_idxs_idx;
};

static_assert(sizeof(CallPInvoke_void) % 4 == 0, "instruction size must be a multiple of one word");

struct CallPInvoke_ret
{
    OpcodeEnum __opcode;
    uint16_t ret;
    uint16_t managed2Native_fp_idx;
    uint16_t pinvoke_method_ptr_idx;
    uint16_t arg_idxs_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallPInvoke_ret) % 4 == 0, "instruction size must be a multiple of one word");

struct CallPInvoke_ret_expand
{
    OpcodeEnum __opcode;
    uint8_t ret_location_type;
    uint8_t __padding_0;
    uint16_t ret;
    uint16_t managed2Native_fp_idx;
    uint16_t pinvoke_method_ptr_idx;
    uint16_t arg_idxs_idx;
};

static_assert(sizeof(CallPInvoke_ret_expand) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInd_void
{
    OpcodeEnum __opcode;
    uint8_t is_method_info_pointer;
    uint8_t __padding_0;
    uint16_t managed2Native_fp_idx;
    uint16_t method_ptr;
    uint16_t arg_idxs_idx;
    uint8_t __padding_1;
    uint8_t __padding_2;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallInd_void) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInd_ret
{
    OpcodeEnum __opcode;
    uint8_t is_method_info_pointer;
    uint8_t __padding_0;
    uint16_t managed2Native_fp_idx;
    uint16_t method_ptr;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallInd_ret) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInd_ret_expand
{
    OpcodeEnum __opcode;
    uint8_t is_method_info_pointer;
    uint8_t ret_location_type;
    uint16_t managed2Native_fp_idx;
    uint16_t method_ptr;
    uint16_t arg_idxs_idx;
    uint16_t ret;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(CallInd_ret_expand) % 4 == 0, "instruction size must be a multiple of one word");

struct BoxRefInplace
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(BoxRefInplace) % 4 == 0, "instruction size must be a multiple of one word");

struct NewObjInterp
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t frame_base;
    uint16_t total_params_stack_object_size;
};

static_assert(sizeof(NewObjInterp) % 4 == 0, "instruction size must be a multiple of one word");

struct NewValueTypeInterp
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t frame_base;
    uint16_t total_params_stack_object_size;
};

static_assert(sizeof(NewValueTypeInterp) % 4 == 0, "instruction size must be a multiple of one word");

struct AllocObjectForCtor
{
    OpcodeEnum __opcode;
    uint16_t storage;
    uint16_t receiver;
    uint16_t klass_idx;
};

static_assert(sizeof(AllocObjectForCtor) % 4 == 0, "instruction size must be a multiple of one word");

struct InitValueTypeForCtor
{
    OpcodeEnum __opcode;
    uint16_t storage;
    uint16_t receiver;
    uint16_t slot_count;
};

static_assert(sizeof(InitValueTypeForCtor) % 4 == 0, "instruction size must be a multiple of one word");

struct NewObjAot
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(NewObjAot) % 4 == 0, "instruction size must be a multiple of one word");

struct NewValueTypeAot
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t method_idx;
    uint16_t arg_idxs_idx;
    uint32_t managed2Native_idx;
};

static_assert(sizeof(NewValueTypeAot) % 4 == 0, "instruction size must be a multiple of one word");

struct Throw
{
    OpcodeEnum __opcode;
    uint16_t ex;
};

static_assert(sizeof(Throw) % 4 == 0, "instruction size must be a multiple of one word");

struct Rethrow
{
    OpcodeEnum __opcode;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(Rethrow) % 4 == 0, "instruction size must be a multiple of one word");

struct LeaveTryWithFinally
{
    OpcodeEnum __opcode;
    uint8_t first_finally_clause_index;
    uint8_t finally_clauses_count;
    int32_t target;
};

static_assert(sizeof(LeaveTryWithFinally) % 4 == 0, "instruction size must be a multiple of one word");

struct LeaveCatchWithFinally
{
    OpcodeEnum __opcode;
    uint8_t first_finally_clause_index;
    uint8_t finally_clauses_count;
    int32_t target;
};

static_assert(sizeof(LeaveCatchWithFinally) % 4 == 0, "instruction size must be a multiple of one word");

struct LeaveCatchWithoutFinally
{
    OpcodeEnum __opcode;
    uint8_t __padding_0;
    uint8_t __padding_1;
    int32_t target;
};

static_assert(sizeof(LeaveCatchWithoutFinally) % 4 == 0, "instruction size must be a multiple of one word");

struct EndFilter
{
    OpcodeEnum __opcode;
    uint16_t cond;
};

static_assert(sizeof(EndFilter) % 4 == 0, "instruction size must be a multiple of one word");

struct EndFinally
{
    OpcodeEnum __opcode;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(EndFinally) % 4 == 0, "instruction size must be a multiple of one word");

struct EndFault
{
    OpcodeEnum __opcode;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(EndFault) % 4 == 0, "instruction size must be a multiple of one word");

struct NewDelegateFast
{
    OpcodeEnum __opcode;
    uint16_t target;
    uint16_t klass_idx;
    uint16_t method_info_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NewDelegateFast) % 4 == 0, "instruction size must be a multiple of one word");

struct NewDelegateSlow
{
    OpcodeEnum __opcode;
    uint16_t target;
    uint16_t ctor_idx;
    uint16_t method_info_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NewDelegateSlow) % 4 == 0, "instruction size must be a multiple of one word");

struct CallNullableCtor
{
    OpcodeEnum __opcode;
    uint16_t data;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(CallNullableCtor) % 4 == 0, "instruction size must be a multiple of one word");

struct CallNullableGetValueOrDefault
{
    OpcodeEnum __opcode;
    uint16_t data;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(CallNullableGetValueOrDefault) % 4 == 0, "instruction size must be a multiple of one word");

struct CallNullableGetValue
{
    OpcodeEnum __opcode;
    uint16_t data;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(CallNullableGetValue) % 4 == 0, "instruction size must be a multiple of one word");

struct CallNullableHasValue
{
    OpcodeEnum __opcode;
    uint16_t data;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(CallNullableHasValue) % 4 == 0, "instruction size must be a multiple of one word");

struct CallArrayGetGenericValueImpl
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t dst;
};

static_assert(sizeof(CallArrayGetGenericValueImpl) % 4 == 0, "instruction size must be a multiple of one word");

struct CallArraySetGenericValueImpl
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t index;
    uint16_t value;
};

static_assert(sizeof(CallArraySetGenericValueImpl) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInterlockedCompareExchangeI4
{
    OpcodeEnum __opcode;
    uint16_t ret;
    uint16_t location;
    uint16_t value;
    uint16_t comparand;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallInterlockedCompareExchangeI4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInterlockedCompareExchangeI8
{
    OpcodeEnum __opcode;
    uint16_t ret;
    uint16_t location;
    uint16_t value;
    uint16_t comparand;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallInterlockedCompareExchangeI8) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInterlockedCompareExchangeRef
{
    OpcodeEnum __opcode;
    uint16_t ret;
    uint16_t location;
    uint16_t value;
    uint16_t comparand;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallInterlockedCompareExchangeRef) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInterlockedExchangeI4
{
    OpcodeEnum __opcode;
    uint16_t ret;
    uint16_t location;
    uint16_t value;
};

static_assert(sizeof(CallInterlockedExchangeI4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInterlockedExchangeI8
{
    OpcodeEnum __opcode;
    uint16_t ret;
    uint16_t location;
    uint16_t value;
};

static_assert(sizeof(CallInterlockedExchangeI8) % 4 == 0, "instruction size must be a multiple of one word");

struct CallInterlockedExchangeRef
{
    OpcodeEnum __opcode;
    uint16_t ret;
    uint16_t location;
    uint16_t value;
};

static_assert(sizeof(CallInterlockedExchangeRef) % 4 == 0, "instruction size must be a multiple of one word");

struct CallJitHelpersUnsafeEnumCastI4
{
    OpcodeEnum __opcode;
    uint8_t enum_type;
    uint8_t __padding_0;
    uint16_t src;
    uint16_t dst;
};

static_assert(sizeof(CallJitHelpersUnsafeEnumCastI4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallJitHelpersUnsafeEnumCastI8
{
    OpcodeEnum __opcode;
    uint16_t src;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallJitHelpersUnsafeEnumCastI8) % 4 == 0, "instruction size must be a multiple of one word");

struct CallAssemblyGetExecutingAssembly
{
    OpcodeEnum __opcode;
    uint16_t dst;
};

static_assert(sizeof(CallAssemblyGetExecutingAssembly) % 4 == 0, "instruction size must be a multiple of one word");

struct CallMethodBaseGetCurrentMethod
{
    OpcodeEnum __opcode;
    uint16_t dst;
};

static_assert(sizeof(CallMethodBaseGetCurrentMethod) % 4 == 0, "instruction size must be a multiple of one word");

struct CallUnityEngineVector2Ctor2
{
    OpcodeEnum __opcode;
    uint16_t x;
    uint16_t y;
    uint16_t dst;
};

static_assert(sizeof(CallUnityEngineVector2Ctor2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallUnityEngineVector3Ctor2
{
    OpcodeEnum __opcode;
    uint16_t x;
    uint16_t y;
    uint16_t dst;
};

static_assert(sizeof(CallUnityEngineVector3Ctor2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallUnityEngineVector3Ctor3
{
    OpcodeEnum __opcode;
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallUnityEngineVector3Ctor3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallUnityEngineVector4Ctor2
{
    OpcodeEnum __opcode;
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallUnityEngineVector4Ctor2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallUnityEngineVector4Ctor3
{
    OpcodeEnum __opcode;
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallUnityEngineVector4Ctor3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallUnityEngineVector4Ctor4
{
    OpcodeEnum __opcode;
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t w;
    uint16_t dst;
};

static_assert(sizeof(CallUnityEngineVector4Ctor4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallActivatorCreateInstanceValueType
{
    OpcodeEnum __opcode;
    uint16_t klass_idx;
    uint16_t dst;
    uint16_t size;
};

static_assert(sizeof(CallActivatorCreateInstanceValueType) % 4 == 0, "instruction size must be a multiple of one word");

struct CallActivatorCreateInstanceReferenceType
{
    OpcodeEnum __opcode;
    uint16_t type;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(CallActivatorCreateInstanceReferenceType) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGetEnumLongHashCode
{
    OpcodeEnum __opcode;
    uint16_t value_addr;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGetEnumLongHashCode) % 4 == 0, "instruction size must be a multiple of one word");

struct NewStringCharArray
{
    OpcodeEnum __opcode;
    uint16_t chars;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NewStringCharArray) % 4 == 0, "instruction size must be a multiple of one word");

struct NewStringRepeatChar
{
    OpcodeEnum __opcode;
    uint16_t ch;
    uint16_t dst;
    uint16_t count;
};

static_assert(sizeof(NewStringRepeatChar) % 4 == 0, "instruction size must be a multiple of one word");

struct NewStringCharArrayRange
{
    OpcodeEnum __opcode;
    uint16_t chars;
    uint16_t dst;
    uint16_t start;
    uint16_t length;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NewStringCharArrayRange) % 4 == 0, "instruction size must be a multiple of one word");

struct NewNullable
{
    OpcodeEnum __opcode;
    uint16_t value;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(NewNullable) % 4 == 0, "instruction size must be a multiple of one word");

struct NewMdArrayLengths
{
    OpcodeEnum __opcode;
    uint16_t lengths;
    uint16_t dst;
    uint16_t klass_idx;
};

static_assert(sizeof(NewMdArrayLengths) % 4 == 0, "instruction size must be a multiple of one word");

struct NewMdArrayLengthsBounds
{
    OpcodeEnum __opcode;
    uint16_t lengths;
    uint16_t bounds;
    uint16_t dst;
    uint16_t klass_idx;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NewMdArrayLengthsBounds) % 4 == 0, "instruction size must be a multiple of one word");

struct NewSystemObject
{
    OpcodeEnum __opcode;
    uint16_t dst;
};

static_assert(sizeof(NewSystemObject) % 4 == 0, "instruction size must be a multiple of one word");

struct NewVector2
{
    OpcodeEnum __opcode;
    uint16_t dst;
    uint16_t x;
    uint16_t y;
};

static_assert(sizeof(NewVector2) % 4 == 0, "instruction size must be a multiple of one word");

struct NewVector3_2
{
    OpcodeEnum __opcode;
    uint16_t dst;
    uint16_t x;
    uint16_t y;
};

static_assert(sizeof(NewVector3_2) % 4 == 0, "instruction size must be a multiple of one word");

struct NewVector3_3
{
    OpcodeEnum __opcode;
    uint16_t dst;
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NewVector3_3) % 4 == 0, "instruction size must be a multiple of one word");

struct NewVector4_2
{
    OpcodeEnum __opcode;
    uint16_t dst;
    uint16_t x;
    uint16_t y;
};

static_assert(sizeof(NewVector4_2) % 4 == 0, "instruction size must be a multiple of one word");

struct NewVector4_3
{
    OpcodeEnum __opcode;
    uint16_t dst;
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(NewVector4_3) % 4 == 0, "instruction size must be a multiple of one word");

struct NewVector4_4
{
    OpcodeEnum __opcode;
    uint16_t dst;
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t w;
};

static_assert(sizeof(NewVector4_4) % 4 == 0, "instruction size must be a multiple of one word");

struct GetMdArrayElementI1
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t value;
};

static_assert(sizeof(GetMdArrayElementI1) % 4 == 0, "instruction size must be a multiple of one word");

struct GetMdArrayElementU1
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t value;
};

static_assert(sizeof(GetMdArrayElementU1) % 4 == 0, "instruction size must be a multiple of one word");

struct GetMdArrayElementI2
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t value;
};

static_assert(sizeof(GetMdArrayElementI2) % 4 == 0, "instruction size must be a multiple of one word");

struct GetMdArrayElementU2
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t value;
};

static_assert(sizeof(GetMdArrayElementU2) % 4 == 0, "instruction size must be a multiple of one word");

struct GetMdArrayElementI4
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t value;
};

static_assert(sizeof(GetMdArrayElementI4) % 4 == 0, "instruction size must be a multiple of one word");

struct GetMdArrayElementI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t value;
};

static_assert(sizeof(GetMdArrayElementI8) % 4 == 0, "instruction size must be a multiple of one word");

struct GetMdArrayElementN
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t value;
};

static_assert(sizeof(GetMdArrayElementN) % 4 == 0, "instruction size must be a multiple of one word");

struct GetMdArrayElementAddress
{
    OpcodeEnum __opcode;
    uint16_t addr;
    uint16_t arr;
    uint16_t length_idxs;
};

static_assert(sizeof(GetMdArrayElementAddress) % 4 == 0, "instruction size must be a multiple of one word");

struct SetMdArrayElementI1
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t ele;
};

static_assert(sizeof(SetMdArrayElementI1) % 4 == 0, "instruction size must be a multiple of one word");

struct SetMdArrayElementU1
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t ele;
};

static_assert(sizeof(SetMdArrayElementU1) % 4 == 0, "instruction size must be a multiple of one word");

struct SetMdArrayElementI2
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t ele;
};

static_assert(sizeof(SetMdArrayElementI2) % 4 == 0, "instruction size must be a multiple of one word");

struct SetMdArrayElementU2
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t ele;
};

static_assert(sizeof(SetMdArrayElementU2) % 4 == 0, "instruction size must be a multiple of one word");

struct SetMdArrayElementI4
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t ele;
};

static_assert(sizeof(SetMdArrayElementI4) % 4 == 0, "instruction size must be a multiple of one word");

struct SetMdArrayElementI8
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t ele;
};

static_assert(sizeof(SetMdArrayElementI8) % 4 == 0, "instruction size must be a multiple of one word");

struct SetMdArrayElementRef
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t ele;
};

static_assert(sizeof(SetMdArrayElementRef) % 4 == 0, "instruction size must be a multiple of one word");

struct SetMdArrayElementN
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t ele;
};

static_assert(sizeof(SetMdArrayElementN) % 4 == 0, "instruction size must be a multiple of one word");

struct SetMdArrayElementWriteBarrierN
{
    OpcodeEnum __opcode;
    uint16_t arr;
    uint16_t length_idxs;
    uint16_t ele;
};

static_assert(sizeof(SetMdArrayElementWriteBarrierN) % 4 == 0, "instruction size must be a multiple of one word");

struct LdfldAny_L
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t offset;
    uint32_t size;
};

static_assert(sizeof(LdfldAny_L) % 4 == 0, "instruction size must be a multiple of one word");

struct LdvfldAny_L
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t offset;
    uint32_t size;
};

static_assert(sizeof(LdvfldAny_L) % 4 == 0, "instruction size must be a multiple of one word");

struct Ldflda_L
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t offset;
};

static_assert(sizeof(Ldflda_L) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldRef_L
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t offset;
};

static_assert(sizeof(StfldRef_L) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldAny_L
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t offset;
    uint32_t size;
};

static_assert(sizeof(StfldAny_L) % 4 == 0, "instruction size must be a multiple of one word");

struct StfldAnyRef_L
{
    OpcodeEnum __opcode;
    uint16_t obj;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
    uint32_t offset;
    uint32_t size;
};

static_assert(sizeof(StfldAnyRef_L) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
};

static_assert(sizeof(CallGeneralStatic_v_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i1_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i1_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_u1_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_u1_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i2_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i2_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_u2_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_u2_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i4_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i4_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i8_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i8_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_f4_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_f4_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_f8_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_f8_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i1_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_i1_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i1_i1_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_i1_i1_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i1_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
};

static_assert(sizeof(CallGeneralStatic_v_i1_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i1_i1_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i1_i1_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i1_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_i1_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i1_i1_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_i1_i1_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i1_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
};

static_assert(sizeof(CallGeneralStatic_v_i1_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i1_i1_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i1_i1_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_u1_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_u1_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_u1_u1_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_u1_u1_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_u1_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
};

static_assert(sizeof(CallGeneralStatic_v_u1_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_u1_u1_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_u1_u1_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_u1_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_u1_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_u1_u1_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_u1_u1_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_u1_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
};

static_assert(sizeof(CallGeneralStatic_v_u1_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_u1_u1_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_u1_u1_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i2_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_i2_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i2_i2_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_i2_i2_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i2_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
};

static_assert(sizeof(CallGeneralStatic_v_i2_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i2_i2_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i2_i2_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i2_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_i2_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i2_i2_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_i2_i2_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i2_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
};

static_assert(sizeof(CallGeneralStatic_v_i2_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i2_i2_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i2_i2_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_u2_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_u2_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_u2_u2_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_u2_u2_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_u2_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
};

static_assert(sizeof(CallGeneralStatic_v_u2_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_u2_u2_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_u2_u2_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_u2_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_u2_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_u2_u2_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_u2_u2_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_u2_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
};

static_assert(sizeof(CallGeneralStatic_v_u2_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_u2_u2_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_u2_u2_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i4_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_i4_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i4_i4_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_i4_i4_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i4_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
};

static_assert(sizeof(CallGeneralStatic_v_i4_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i4_i4_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i4_i4_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i4_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_i4_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i4_i4_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_i4_i4_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i4_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
};

static_assert(sizeof(CallGeneralStatic_v_i4_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i4_i4_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i4_i4_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i8_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_i8_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i8_i8_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_i8_i8_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i8_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
};

static_assert(sizeof(CallGeneralStatic_v_i8_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i8_i8_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i8_i8_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i8_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_i8_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i8_i8_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_i8_i8_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_i8_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
};

static_assert(sizeof(CallGeneralStatic_v_i8_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_i8_i8_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_i8_i8_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_f4_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_f4_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_f4_f4_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_f4_f4_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_f4_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
};

static_assert(sizeof(CallGeneralStatic_v_f4_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_f4_f4_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_f4_f4_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_f4_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_f4_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_f4_f4_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_f4_f4_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_f4_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
};

static_assert(sizeof(CallGeneralStatic_v_f4_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_f4_f4_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_f4_f4_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_f8_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_f8_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_f8_f8_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_f8_f8_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_f8_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
};

static_assert(sizeof(CallGeneralStatic_v_f8_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_f8_f8_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_f8_f8_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_f8_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_v_f8_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_f8_f8_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralStatic_f8_f8_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_v_f8_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
};

static_assert(sizeof(CallGeneralStatic_v_f8_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralStatic_f8_f8_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralStatic_f8_f8_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i1_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i1_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_u1_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_u1_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i2_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i2_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_u2_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_u2_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i4_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i4_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i8_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i8_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_f4_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_f4_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_f8_0
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_f8_0) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i1_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
};

static_assert(sizeof(CallGeneralInstance_v_i1_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i1_i1_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_i1_i1_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i1_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_i1_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i1_i1_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i1_i1_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i1_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
};

static_assert(sizeof(CallGeneralInstance_v_i1_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i1_i1_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_i1_i1_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i1_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_i1_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i1_i1_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i1_i1_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_u1_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
};

static_assert(sizeof(CallGeneralInstance_v_u1_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_u1_u1_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_u1_u1_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_u1_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_u1_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_u1_u1_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_u1_u1_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_u1_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
};

static_assert(sizeof(CallGeneralInstance_v_u1_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_u1_u1_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_u1_u1_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_u1_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_u1_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_u1_u1_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_u1_u1_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i2_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
};

static_assert(sizeof(CallGeneralInstance_v_i2_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i2_i2_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_i2_i2_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i2_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_i2_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i2_i2_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i2_i2_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i2_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
};

static_assert(sizeof(CallGeneralInstance_v_i2_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i2_i2_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_i2_i2_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i2_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_i2_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i2_i2_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i2_i2_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_u2_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
};

static_assert(sizeof(CallGeneralInstance_v_u2_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_u2_u2_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_u2_u2_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_u2_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_u2_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_u2_u2_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_u2_u2_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_u2_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
};

static_assert(sizeof(CallGeneralInstance_v_u2_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_u2_u2_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_u2_u2_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_u2_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_u2_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_u2_u2_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_u2_u2_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i4_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
};

static_assert(sizeof(CallGeneralInstance_v_i4_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i4_i4_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_i4_i4_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i4_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_i4_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i4_i4_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i4_i4_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i4_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
};

static_assert(sizeof(CallGeneralInstance_v_i4_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i4_i4_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_i4_i4_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i4_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_i4_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i4_i4_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i4_i4_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i8_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
};

static_assert(sizeof(CallGeneralInstance_v_i8_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i8_i8_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_i8_i8_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i8_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_i8_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i8_i8_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i8_i8_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i8_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
};

static_assert(sizeof(CallGeneralInstance_v_i8_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i8_i8_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_i8_i8_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_i8_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_i8_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_i8_i8_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_i8_i8_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_f4_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
};

static_assert(sizeof(CallGeneralInstance_v_f4_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_f4_f4_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_f4_f4_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_f4_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_f4_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_f4_f4_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_f4_f4_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_f4_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
};

static_assert(sizeof(CallGeneralInstance_v_f4_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_f4_f4_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_f4_f4_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_f4_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_f4_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_f4_f4_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_f4_f4_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_f8_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
};

static_assert(sizeof(CallGeneralInstance_v_f8_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_f8_f8_1
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_f8_f8_1) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_f8_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_f8_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_f8_f8_2
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_f8_f8_2) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_f8_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
};

static_assert(sizeof(CallGeneralInstance_v_f8_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_f8_f8_3
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t ret;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_f8_f8_3) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_v_f8_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(CallGeneralInstance_v_f8_4) % 4 == 0, "instruction size must be a multiple of one word");

struct CallGeneralInstance_f8_f8_4
{
    OpcodeEnum __opcode;
    uint16_t method_idx;
    uint16_t self;
    uint16_t param0;
    uint16_t param1;
    uint16_t param2;
    uint16_t param3;
    uint16_t ret;
};

static_assert(sizeof(CallGeneralInstance_f8_f8_4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldDirectI1
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldDirectI1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldDirectU1
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldDirectU1) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldDirectI2
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldDirectI2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldDirectU2
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldDirectU2) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldDirectI4
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldDirectI4) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldDirectI8
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldDirectI8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldDirect8
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldDirect8) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldDirect12
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldDirect12) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldDirect16
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldDirect16) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldaDirect
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(LdsfldaDirect) % 4 == 0, "instruction size must be a multiple of one word");

struct LdsfldDirectAny
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t dst;
    uint16_t size;
};

static_assert(sizeof(LdsfldDirectAny) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldDirectI1
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldDirectI1) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldDirectI2
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldDirectI2) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldDirectI4
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldDirectI4) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldDirectI8
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldDirectI8) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldDirectRef
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldDirectRef) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldDirect8
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldDirect8) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldDirect12
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldDirect12) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldDirect16
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t value;
    uint8_t __padding_0;
    uint8_t __padding_1;
};

static_assert(sizeof(StsfldDirect16) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldDirectAny
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t value;
    uint16_t size;
};

static_assert(sizeof(StsfldDirectAny) % 4 == 0, "instruction size must be a multiple of one word");

struct StsfldDirectAnyRef
{
    OpcodeEnum __opcode;
    uint16_t addr_idx;
    uint16_t value;
    uint16_t size;
};

static_assert(sizeof(StsfldDirectAnyRef) % 4 == 0, "instruction size must be a multiple of one word");

//!!!}}OPCODE_DEFS

extern ParamMetaInfo g_paramMetaInfos[];
extern InstructionMetaInfo g_instructionMetaInfos[]; // OpcodeEnum -> InstructionMetaInfo
extern OpcodeVariantInfo g_opcodeVariantInfos[];     // OpcodeEnum -> family short/standard/long

void WriteInstructionToBytes(uint32_t* instWords, const InstructionData* instData);
} // namespace ir
} // namespace interp
} // namespace hybridclr
