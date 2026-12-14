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

// Private header: only included by Interpreter.cpp (opcode helpers for generated handlers).

#include <cmath>
#include <cstring>
#include <cstdlib>

#include "il2cpp-config.h"
#include "vm/Object.h"
#include "vm/Class.h"
#include "vm/ClassInlines.h"
#include "vm/Array.h"
#include "vm/String.h"
#include "vm/Exception.h"
#include "vm/Thread.h"
#include "vm/Reflection.h"
#include "os/Atomic.h"
#include "vm-utils/icalls/mscorlib/System.Threading/Interlocked.h"

#include "Engine.h"
#include "Interpreter.h"
#include "InterpreterUtil.h"
#include "MethodBridge.h"

#include "../interop/Il2CppApi.h"
#include "../interop/HybridClrApi.h"
#include "../utils/MemoryUtil.h"
#include "../utils/ExceptionUtil.h"

namespace hybridclr
{
namespace interp
{

class InterpreterHelperInternal
{
  public:
#pragma region type / class

    // Type & class queries, cctor init.

    IL2CPP_FORCE_INLINE static bool IsClassValueType(const Il2CppClass* klass)
    {
        return metadata::MetadataUtil::IsClassValueType(klass);
    }

    IL2CPP_FORCE_INLINE static bool IsInstanceMethod(const MethodInfo* method)
    {
        return metadata::MetadataUtil::IsInstanceMethod(method);
    }

    IL2CPP_FORCE_INLINE static bool IsAssignableFrom(Il2CppClass* klass, Il2CppClass* oklass)
    {
        return il2cpp::vm::Class::IsAssignableFrom(klass, oklass);
    }

    IL2CPP_FORCE_INLINE static int32_t GetTypeValueSize(const Il2CppClass* klass)
    {
        return metadata::MetadataUtil::GetTypeValueSize(klass);
    }

    IL2CPP_FORCE_INLINE static void INIT_CLASS(Il2CppClass* klass)
    {
        il2cpp::vm::ClassInlines::InitFromCodegen(klass);
    }

    IL2CPP_FORCE_INLINE static void InitClassCCtorWithoutUpdateIp(const Il2CppClass* klass)
    {
        InterpreterUtil::RuntimeInitClassCCtor(const_cast<Il2CppClass*>(klass));
    }

    IL2CPP_FORCE_INLINE static void RuntimeInitClassCCtorWithoutInitClass(InterpFrame* frame, InstructionWord* ip, const Il2CppClass* klass)
    {
        if (HYBRIDCLR_UNLIKELY(!interop::Il2CppApi::IsCctorFinishOrNoCctor(klass)))
        {
            frame->ip = ip;
            il2cpp_codegen_runtime_class_init(const_cast<Il2CppClass*>(klass));
        }
    }

    IL2CPP_FORCE_INLINE static void RuntimeInitClassCCtorWithoutInitClass(InterpFrame* frame, InstructionWord* ip, const MethodInfo* method)
    {
        RuntimeInitClassCCtorWithoutInitClass(frame, ip, method->klass);
    }

#pragma endregion

#pragma region method bridge

    // Interp/AOT method pointer & M2N bridge.

    IL2CPP_FORCE_INLINE static bool HasInterpreterILBody(const MethodInfo* method)
    {
        return MethodBridge::HasInterpreterILBody(method);
    }

    IL2CPP_FORCE_INLINE static bool IsMethodPointerValid(const MethodInfo* method)
    {
        return MethodBridge::IsMethodPointerValid(method);
    }

    IL2CPP_FORCE_INLINE static bool IsMethodInfoPointer(void* methodPointer)
    {
        return MethodBridge::IsMethodInfoPointer(methodPointer);
    }

    IL2CPP_FORCE_INLINE static void SetupInterpreterImplementationForAotGeneratedMethod(const MethodInfo* method)
    {
        MethodBridge::SetupInterpreterImplementationForAotGeneratedMethod(method);
    }

    IL2CPP_FORCE_INLINE static Managed2NativeCallMethod GetManaged2NativeMethodByBridgeId(uint16_t methodBridgeId)
    {
        return MethodBridge::GetManaged2NativeMethodByBridgeId(methodBridgeId);
    }

    IL2CPP_FORCE_INLINE static Managed2NativeCallMethod GetManaged2NativeCallByReflectionInvoke()
    {
        return MethodBridge::Managed2NativeCallByReflectionInvoke;
    }

    // Contiguous eval-stack arg layout for instance calls (this @ frameBase, then params in order).
    IL2CPP_FORCE_INLINE static void FillContiguousInstanceCallArgIdxs(uint16_t* idxs, const MethodInfo* method, uint16_t frameBase)
    {
        IL2CPP_ASSERT(idxs && method);
        uint16_t off = frameBase;
        idxs[0] = off;
        off += 1; // this is always one StackObject (obj or byref) for callvirt
        for (uint8_t i = 0; i < method->parameters_count; ++i)
        {
            idxs[i + 1] = off;
            ArgOrLocOrFieldDescInfo desc = InterpreterUtil::ComputeArgOrLocOrFieldDescInfo(method->parameters[i]);
            off = (uint16_t)(off + InterpreterUtil::GetStackObjectSizeByByteSize((uint32_t)desc.byteSize));
        }
    }

    // Rare cold path for CallInterpVirtFast_* when actual override is AOT.
    IL2CPP_FORCE_INLINE static void CallManaged2NativeFromContiguousInstanceFrame(InterpFrame* frame, InstructionWord* ip,
                                                                                 const MethodInfo* method, StackObject* localVarBase,
                                                                                 uint16_t frameBase, void* ret)
    {
        (void)frame;
        (void)ip;
        SetupInterpreterImplementationForAotGeneratedMethod(method);
        uint32_t totalArgNum = (uint32_t)method->parameters_count + 1;
        uint16_t* argIdxs = (uint16_t*)alloca(sizeof(uint16_t) * totalArgNum);
        FillContiguousInstanceCallArgIdxs(argIdxs, method, frameBase);
        Managed2NativeCallMethod m2n = MethodBridge::GetManaged2NativeMethodPointer(method, false, true);
        if (!IsMethodPointerValid(method))
            m2n = MethodBridge::Managed2NativeCallByReflectionInvoke;
        m2n(method, argIdxs, localVarBase, ret);
    }

#pragma endregion

#pragma region gc

    // Write barriers.

    IL2CPP_FORCE_INLINE static void SetWriteBarrier(void** dst)
    {
        interop::Il2CppApi::SetWriteBarrier(dst);
    }

    IL2CPP_FORCE_INLINE static void SetWriteBarrier(void** dst, size_t size)
    {
        interop::Il2CppApi::SetWriteBarrier(dst, size);
    }

#pragma endregion

#pragma region object memory

    template<size_t Alignment, typename T>
    IL2CPP_FORCE_INLINE static T* AssumeObjectAlignment(T* address)
    {
#if defined(__clang__) || defined(__GNUC__)
        return static_cast<T*>(__builtin_assume_aligned(address, Alignment));
#elif defined(_MSC_VER)
        __assume((reinterpret_cast<uintptr_t>(address) & (Alignment - 1)) == 0);
#endif
        return address;
    }

    template<size_t Size>
    IL2CPP_FORCE_INLINE static void InitObject(void* dst)
    {
        std::memset(dst, 0, Size);
    }

    template<size_t Size, size_t Alignment>
    IL2CPP_FORCE_INLINE static void InitObjectAligned(void* dst)
    {
        static_assert(Size % Alignment == 0, "Object size must be a multiple of its initialization alignment");
        const auto misalignment = reinterpret_cast<uintptr_t>(dst) & (Alignment - 1);
        if (misalignment != 0)
        {
            // The opcode records type alignment, but the address may point into packed storage.
            InitObject<Size>(dst);
            return;
        }
        InitObject<Size>(AssumeObjectAlignment<Alignment>(dst));
    }

    IL2CPP_FORCE_INLINE static void InitObject(void* dst, size_t size)
    {
        std::memset(dst, 0, size);
    }

    IL2CPP_FORCE_INLINE static void InitObjectReference(void* dst)
    {
        InitObjectAligned<PTR_SIZE, PTR_SIZE>(dst);
        SetWriteBarrier(static_cast<void**>(dst));
    }

    IL2CPP_FORCE_INLINE static void InitObjectWithReferences(void* dst, size_t size)
    {
        InitObject(dst, size);
        SetWriteBarrier(static_cast<void**>(dst), size);
    }

    template<size_t Size, size_t Alignment, bool Reverse>
    IL2CPP_FORCE_INLINE static void CopyAlignedObjectUnits(uint8_t* dst, const uint8_t* src)
    {
        constexpr size_t units = Size / Alignment;
        static_assert(units >= 1 && units <= 5, "Expected one to five aligned copy units");
        if (Reverse)
        {
            dst += Size - Alignment;
            src += Size - Alignment;
        }
        constexpr ptrdiff_t step = Reverse ? -static_cast<ptrdiff_t>(Alignment) : static_cast<ptrdiff_t>(Alignment);
        std::memcpy(dst, src, Alignment);
        if (units >= 2)
        {
            std::memcpy(dst + step, src + step, Alignment);
        }
        if (units >= 3)
        {
            std::memcpy(dst + 2 * step, src + 2 * step, Alignment);
        }
        if (units >= 4)
        {
            std::memcpy(dst + 3 * step, src + 3 * step, Alignment);
        }
        if (units >= 5)
        {
            std::memcpy(dst + 4 * step, src + 4 * step, Alignment);
        }
    }

    template<size_t Size, size_t Alignment>
    IL2CPP_FORCE_INLINE static void CopyObject(void* dst, const void* src)
    {
        static_assert(Size % Alignment == 0, "Object size must be a multiple of its copy alignment");
        const auto dstAddress = reinterpret_cast<uintptr_t>(dst);
        const auto srcAddress = reinterpret_cast<uintptr_t>(src);
        if ((dstAddress | srcAddress) & (Alignment - 1))
        {
            std::memmove(dst, src, Size);
            return;
        }
        auto* dstBytes = AssumeObjectAlignment<Alignment>(static_cast<uint8_t*>(dst));
        const auto* srcBytes = AssumeObjectAlignment<Alignment>(static_cast<const uint8_t*>(src));
        if (Size == Alignment)
        {
            // Load the whole unit first so copying onto itself is still well defined.
            uint8_t value[Size];
            std::memcpy(value, srcBytes, Size);
            std::memcpy(dstBytes, value, Size);
            return;
        }
        if (dstAddress == srcAddress)
        {
            return;
        }

        // Aligned units cannot partially overlap. Visit them in the direction
        // that leaves every source unit intact until it has been read.
        if (dstAddress < srcAddress)
        {
            CopyAlignedObjectUnits<Size, Alignment, false>(dstBytes, srcBytes);
        }
        else
        {
            CopyAlignedObjectUnits<Size, Alignment, true>(dstBytes, srcBytes);
        }
    }

    IL2CPP_FORCE_INLINE static void CopyObject(void* dst, const void* src, size_t size)
    {
        std::memmove(dst, src, size);
    }

    IL2CPP_FORCE_INLINE static void CopyObjectReference(void* dst, const void* src)
    {
        CopyObject<PTR_SIZE, PTR_SIZE>(dst, src);
        SetWriteBarrier(static_cast<void**>(dst));
    }

    IL2CPP_FORCE_INLINE static void CopyObjectWithReferences(void* dst, const void* src, size_t size)
    {
        CopyObject(dst, src, size);
        SetWriteBarrier(static_cast<void**>(dst), size);
    }

#pragma endregion

#pragma region overflow (arith)

    // Add/sub/mul overflow checks.

    IL2CPP_FORCE_INLINE static bool CheckAddOverflow(int32_t a, int32_t b)
    {
        return b >= 0 ? (INT32_MAX - b < a) : (INT32_MIN - b > a);
    }

    IL2CPP_FORCE_INLINE static bool CheckSubOverflow(int32_t a, int32_t b)
    {
        return b < 0 ? (INT32_MAX + b < a) : (INT32_MIN + b > a);
    }

    IL2CPP_FORCE_INLINE static bool CheckAddOverflowUn(uint32_t a, uint32_t b)
    {
        return UINT32_MAX - b < a;
    }

    IL2CPP_FORCE_INLINE static bool CheckSubOverflowUn(uint32_t a, uint32_t b)
    {
        return a < b;
    }

    IL2CPP_FORCE_INLINE static bool CheckAddOverflow64(int64_t a, int64_t b)
    {
        return b >= 0 ? (INT64_MAX - b < a) : (INT64_MIN - b > a);
    }

    IL2CPP_FORCE_INLINE static bool CheckSubOverflow64(int64_t a, int64_t b)
    {
        return b < 0 ? (INT64_MAX + b < a) : (INT64_MIN + b > a);
    }

    IL2CPP_FORCE_INLINE static bool CheckAddOverflow64Un(uint64_t a, uint64_t b)
    {
        return UINT64_MAX - b < a;
    }

    IL2CPP_FORCE_INLINE static bool CheckSubOverflow64Un(uint64_t a, uint64_t b)
    {
        return a < b;
    }

    IL2CPP_FORCE_INLINE static bool CheckMulOverflow(int32_t a, int32_t b)
    {
        int64_t c = (int64_t)a * (int64_t)b;
        return c < INT32_MIN || c > INT32_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckMulOverflowUn(uint32_t a, uint32_t b)
    {
        return (uint64_t)a * (uint64_t)b > UINT32_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckMulOverflow64(int64_t a, int64_t b)
    {
        if (a == 0 || b == 0)
        {
            return false;
        }
        if (a > 0 && b == -1)
        {
            return false;
        }
        if (a < 0 && b == -1)
        {
            return a == INT64_MIN;
        }
        if (a > 0 && b > 0)
        {
            return a > INT64_MAX / b;
        }
        if (a > 0 && b < 0)
        {
            return a > INT64_MIN / b;
        }
        if (a < 0 && b > 0)
        {
            return a < INT64_MIN / b;
        }
        return a < INT64_MAX / b;
    }

    IL2CPP_FORCE_INLINE static bool CheckMulOverflow64Un(uint64_t a, uint64_t b)
    {
        return a != 0 && b > UINT64_MAX / a;
    }

#pragma endregion

#pragma region overflow (convert)

    // Numeric conversion overflow checks.

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i4_i1(int32_t x)
    {
        return ((x < INT8_MIN) || (x > INT8_MAX));
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i4_u1(int32_t x)
    {
        return (uint32_t)x > UINT8_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i4_i2(int32_t x)
    {
        return ((x < INT16_MIN) || (x > INT16_MAX));
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i4_u2(int32_t x)
    {
        return (uint32_t)x > UINT16_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i4_i4(int32_t x)
    {
        return false;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i4_u4(int32_t x)
    {
        return x < 0;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i4_i8(int32_t x)
    {
        return false;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i4_u8(int32_t x)
    {
        return x < 0;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u4_i1(uint32_t x)
    {
        return x > INT8_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u4_u1(uint32_t x)
    {
        return x > UINT8_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u4_i2(uint32_t x)
    {
        return x > INT16_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u4_u2(uint32_t x)
    {
        return x > UINT16_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u4_i4(uint32_t x)
    {
        return x > INT32_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u4_u4(uint32_t x)
    {
        return false;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u4_i8(uint32_t x)
    {
        return false;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u4_u8(uint32_t x)
    {
        return false;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i8_i1(int64_t x)
    {
        return ((x < INT8_MIN) || (x > INT8_MAX));
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i8_u1(int64_t x)
    {
        return (uint64_t)x > UINT8_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i8_i2(int64_t x)
    {
        return ((x < INT16_MIN) || (x > INT16_MAX));
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i8_u2(int64_t x)
    {
        return (uint64_t)x > UINT16_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i8_i4(int64_t x)
    {
        return ((x < INT32_MIN) || (x > INT32_MAX));
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i8_u4(int64_t x)
    {
        return (uint64_t)x > UINT32_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i8_i8(int64_t x)
    {
        return false;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_i8_u8(int64_t x)
    {
        return x < 0;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u8_i1(uint64_t x)
    {
        return x > INT8_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u8_u1(uint64_t x)
    {
        return x > UINT8_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u8_i2(uint64_t x)
    {
        return x > INT16_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u8_u2(uint64_t x)
    {
        return x > UINT16_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u8_i4(uint64_t x)
    {
        return x > INT32_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u8_u4(uint64_t x)
    {
        return x > UINT32_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u8_i8(uint64_t x)
    {
        return x > INT64_MAX;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_u8_u8(uint64_t x)
    {
        return false;
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f4_i1(float x)
    {
        return !(x > -129.0f && x < 128.0f);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f4_u1(float x)
    {
        return !(x > -1.0f && x < 256.0f);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f4_i2(float x)
    {
        return !(x > -32769.0f && x < 32768.0f);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f4_u2(float x)
    {
        return !(x > -1.0f && x < 65536.0f);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f4_i4(float x)
    {
        return !(x >= -2147483648.0f && x < 2147483648.0f);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f4_u4(float x)
    {
        return !(x > -1.0f && x < 4294967296.0f);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f4_i8(float x)
    {
        return !(x >= -9223372036854775808.0f && x < 9223372036854775808.0f);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f4_u8(float x)
    {
        return !(x > -1.0f && x < 18446744073709551616.0f);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f8_i1(double x)
    {
        return !(x > -129.0 && x < 128.0);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f8_u1(double x)
    {
        return !(x > -1.0 && x < 256.0);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f8_i2(double x)
    {
        return !(x > -32769.0 && x < 32768.0);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f8_u2(double x)
    {
        return !(x > -1.0 && x < 65536.0);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f8_i4(double x)
    {
        return !(x > -2147483649.0 && x < 2147483648.0);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f8_u4(double x)
    {
        return !(x > -1.0 && x < 4294967296.0);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f8_i8(double x)
    {
        return !(x >= -9223372036854775808.0 && x < 9223372036854775808.0);
    }

    IL2CPP_FORCE_INLINE static bool CheckConvertOverflow_f8_u8(double x)
    {
        return !(x > -1.0 && x < 18446744073709551616.0);
    }

#pragma endregion

#pragma region arith ops

    // Div/rem/shr/finite helpers used by opcodes.

    IL2CPP_FORCE_INLINE static int32_t HiDiv(InterpFrame* frame, InstructionWord* ip, int32_t a, int32_t b)
    {
        if (HYBRIDCLR_UNLIKELY(b == 0))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseDivideByZeroException();
        }
        else if (HYBRIDCLR_UNLIKELY(a == kIl2CppInt32Min && b == -1))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseOverflowException();
        }
        return a / b;
    }

    IL2CPP_FORCE_INLINE static int64_t HiDiv(InterpFrame* frame, InstructionWord* ip, int64_t a, int64_t b)
    {
        if (HYBRIDCLR_UNLIKELY(b == 0))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseDivideByZeroException();
        }
        else if (HYBRIDCLR_UNLIKELY(a == kIl2CppInt64Min && b == -1))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseOverflowException();
        }
        return a / b;
    }

    IL2CPP_FORCE_INLINE static float HiDiv(InterpFrame* frame, InstructionWord* ip, float a, float b)
    {
        return a / b;
    }

    IL2CPP_FORCE_INLINE static double HiDiv(InterpFrame* frame, InstructionWord* ip, double a, double b)
    {
        return a / b;
    }

    IL2CPP_FORCE_INLINE static int32_t HiMulUn(int32_t a, int32_t b)
    {
        return (uint32_t)a * (uint32_t)b;
    }

    IL2CPP_FORCE_INLINE static int64_t HiMulUn(int64_t a, int64_t b)
    {
        return (uint64_t)a * (uint64_t)b;
    }

    IL2CPP_FORCE_INLINE static int32_t HiDivUn(InterpFrame* frame, InstructionWord* ip, int32_t a, int32_t b)
    {
        if (HYBRIDCLR_UNLIKELY(b == 0))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseDivideByZeroException();
        }
        return (uint32_t)a / (uint32_t)b;
    }

    IL2CPP_FORCE_INLINE static int64_t HiDivUn(InterpFrame* frame, InstructionWord* ip, int64_t a, int64_t b)
    {
        if (HYBRIDCLR_UNLIKELY(b == 0))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseDivideByZeroException();
        }
        return (uint64_t)a / (uint64_t)b;
    }

    IL2CPP_FORCE_INLINE static float HiRem(InterpFrame* frame, InstructionWord* ip, float a, float b)
    {
        return std::fmod(a, b);
    }

    IL2CPP_FORCE_INLINE static double HiRem(InterpFrame* frame, InstructionWord* ip, double a, double b)
    {
        return std::fmod(a, b);
    }

    IL2CPP_FORCE_INLINE static int32_t HiRem(InterpFrame* frame, InstructionWord* ip, int32_t a, int32_t b)
    {
        if (HYBRIDCLR_UNLIKELY(b == 0))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseDivideByZeroException();
        }
        else if (HYBRIDCLR_UNLIKELY(a == kIl2CppInt32Min && b == -1))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseOverflowException();
        }
        return a % b;
    }

    IL2CPP_FORCE_INLINE static int64_t HiRem(InterpFrame* frame, InstructionWord* ip, int64_t a, int64_t b)
    {
        if (HYBRIDCLR_UNLIKELY(b == 0))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseDivideByZeroException();
        }
        else if (HYBRIDCLR_UNLIKELY(a == kIl2CppInt64Min && b == -1))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseOverflowException();
        }
        return a % b;
    }

    IL2CPP_FORCE_INLINE static uint32_t HiRemUn(InterpFrame* frame, InstructionWord* ip, int32_t a, int32_t b)
    {
        if (HYBRIDCLR_UNLIKELY(b == 0))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseDivideByZeroException();
        }
        return (uint32_t)a % (uint32_t)b;
    }

    IL2CPP_FORCE_INLINE static uint64_t HiRemUn(InterpFrame* frame, InstructionWord* ip, int64_t a, int64_t b)
    {
        if (HYBRIDCLR_UNLIKELY(b == 0))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseDivideByZeroException();
        }
        return (uint64_t)a % (uint64_t)b;
    }

    IL2CPP_FORCE_INLINE static uint32_t HiShrUn(int32_t a, int64_t b)
    {
        return (uint32_t)a >> b;
    }

    IL2CPP_FORCE_INLINE static uint32_t HiShrUn(int32_t a, int32_t b)
    {
        return (uint32_t)a >> b;
    }

    IL2CPP_FORCE_INLINE static uint64_t HiShrUn(int64_t a, int32_t b)
    {
        return (uint64_t)a >> b;
    }

    IL2CPP_FORCE_INLINE static uint64_t HiShrUn(int64_t a, int64_t b)
    {
        return (uint64_t)a >> b;
    }

    IL2CPP_FORCE_INLINE static void HiCheckFinite(InterpFrame* frame, InstructionWord* ip, float x)
    {
        if (HYBRIDCLR_UNLIKELY(std::isinf(x) || std::isnan(x)))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseOverflowException();
        }
    }

    IL2CPP_FORCE_INLINE static void HiCheckFinite(InterpFrame* frame, InstructionWord* ip, double x)
    {
        if (HYBRIDCLR_UNLIKELY(std::isinf(x) || std::isnan(x)))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseOverflowException();
        }
    }

#pragma endregion

#pragma region compare

    // Comparison helpers (ceq/cgt/...).

    template <typename T>
    IL2CPP_FORCE_INLINE static bool CompareCeq(T a, T b)
    {
        return a == b;
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static bool CompareCne(T a, T b)
    {
        return a != b;
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static bool CompareCgt(T a, T b)
    {
        return a > b;
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static bool CompareCge(T a, T b)
    {
        return a >= b;
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static bool CompareClt(T a, T b)
    {
        return a < b;
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static bool CompareCle(T a, T b)
    {
        return a <= b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCneUn(int32_t a, int32_t b)
    {
        return (uint32_t)a != (uint32_t)b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCgtUn(int32_t a, int32_t b)
    {
        return (uint32_t)a > (uint32_t)b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCgeUn(int32_t a, int32_t b)
    {
        return (uint32_t)a >= (uint32_t)b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCltUn(int32_t a, int32_t b)
    {
        return (uint32_t)a < (uint32_t)b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCleUn(int32_t a, int32_t b)
    {
        return (uint32_t)a <= (uint32_t)b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCneUn(int64_t a, int64_t b)
    {
        return (uint64_t)a != (uint64_t)b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCgtUn(int64_t a, int64_t b)
    {
        return (uint64_t)a > (uint64_t)b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCgeUn(int64_t a, int64_t b)
    {
        return (uint64_t)a >= (uint64_t)b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCltUn(int64_t a, int64_t b)
    {
        return (uint64_t)a < (uint64_t)b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCleUn(int64_t a, int64_t b)
    {
        return (uint64_t)a <= (uint64_t)b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCneUn(float a, float b)
    {
        return a != b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCgtUn(float a, float b)
    {
        return a > b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCgeUn(float a, float b)
    {
        return a >= b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCltUn(float a, float b)
    {
        return a < b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCleUn(float a, float b)
    {
        return a <= b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCneUn(double a, double b)
    {
        return a != b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCgtUn(double a, double b)
    {
        return a > b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCgeUn(double a, double b)
    {
        return a >= b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCltUn(double a, double b)
    {
        return a < b;
    }

    IL2CPP_FORCE_INLINE static bool CompareCleUn(double a, double b)
    {
        return a <= b;
    }

#pragma endregion

#pragma region null / type checks

    // Null, bounds, and type-match checks.

    IL2CPP_FORCE_INLINE static void CHECK_NOT_NULL_THROW(InterpFrame* frame, InstructionWord* ip, const void* ptr)
    {
        if (HYBRIDCLR_UNLIKELY(!ptr))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::RaiseNullReferenceException();
        }
    }

    IL2CPP_FORCE_INLINE static void CHECK_NOT_NULL_AND_ARRAY_BOUNDARY(InterpFrame* frame, InstructionWord* ip, Il2CppArray* arr, int64_t index)
    {
        CHECK_NOT_NULL_THROW(frame, ip, arr);
        if (HYBRIDCLR_UNLIKELY(arr->max_length <= (il2cpp_array_size_t)index))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetIndexOutOfRangeException());
        }
    }

    IL2CPP_FORCE_INLINE static void CHECK_NOT_NULL_AND_ARRAY_BOUNDARY(InterpFrame* frame, InstructionWord* ip, Il2CppArray* arr, int32_t startIndex, int32_t length)
    {
        CHECK_NOT_NULL_THROW(frame, ip, arr);
        if (HYBRIDCLR_UNLIKELY(arr->max_length <= (il2cpp_array_size_t)startIndex || arr->max_length - (il2cpp_array_size_t)startIndex < (il2cpp_array_size_t)length))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetIndexOutOfRangeException());
        }
    }

    IL2CPP_FORCE_INLINE static void CHECK_NOT_NULL_AND_ARRAY_BOUNDARY2(InterpFrame* frame, InstructionWord* ip, Il2CppArray* arr, int32_t startIndex, int32_t length)
    {
        CHECK_NOT_NULL_THROW(frame, ip, arr);
        if (HYBRIDCLR_UNLIKELY(arr->max_length <= (il2cpp_array_size_t)startIndex || arr->max_length - (il2cpp_array_size_t)startIndex < (il2cpp_array_size_t)length))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArgumentOutOfRangeException(""));
        }
    }

    IL2CPP_FORCE_INLINE static void CHECK_TYPE_MATCH_ELSE_THROW(InterpFrame* frame, InstructionWord* ip, Il2CppClass* klass1, Il2CppClass* klass2)
    {
        if (HYBRIDCLR_UNLIKELY(klass1 != klass2))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArrayTypeMismatchException());
        }
    }

    IL2CPP_FORCE_INLINE static void CheckArrayElementTypeMatch(InterpFrame* frame, InstructionWord* ip, Il2CppClass* arrKlass, Il2CppClass* eleKlass)
    {
        if (HYBRIDCLR_UNLIKELY(il2cpp::vm::Class::GetElementClass(arrKlass) != eleKlass))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArrayTypeMismatchException());
        }
    }

    IL2CPP_FORCE_INLINE static void CheckArrayElementTypeCompatible(InterpFrame* frame, InstructionWord* ip, Il2CppArray* arr, Il2CppObject* ele)
    {
        if (HYBRIDCLR_UNLIKELY(ele && !il2cpp::vm::Class::IsAssignableFrom(arr->klass->element_class, ele->klass)))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetArrayTypeMismatchException());
        }
    }

#pragma endregion

#pragma region object

    // Box/unbox/cast/virtual method / object data.

    // CallVirt*/Ldvirtftn only: transform already lowers non-virtual/sealed to direct Call/Ldftn.
    IL2CPP_FORCE_INLINE static MethodInfo* GET_OBJECT_VIRTUAL_METHOD(InterpFrame* frame, InstructionWord* ip, Il2CppObject* obj, const MethodInfo* method)
    {
        CHECK_NOT_NULL_THROW(frame, ip, obj);
        IL2CPP_ASSERT(hybridclr::metadata::MetadataUtil::IsVirtualMethod(method->flags));
        const MethodInfo* result;
        if (hybridclr::metadata::MetadataUtil::IsInterface(method->klass->flags))
        {
            result = il2cpp_codegen_get_interface_invoke_data(method->slot, obj, method->klass).method;
        }
        else
        {
            result = il2cpp_codegen_get_virtual_invoke_data(method->slot, obj).method;
        }
        IL2CPP_ASSERT(!method->genericMethod || method->is_inflated);
        if (method->genericMethod && method->genericMethod->context.method_inst /* && method->genericMethod*/)
        {
            result = interop::Il2CppApi::GetGenericVirtualMethod(result, method);
        }
        return const_cast<MethodInfo*>(result);
    }

    // CallInterpVirtFast* only: declaring method is interpreter + non-interface (transform-guaranteed).
    IL2CPP_FORCE_INLINE static MethodInfo* GET_OBJECT_VIRTUAL_METHOD_FAST(InterpFrame* frame, InstructionWord* ip, Il2CppObject* obj, const MethodInfo* method)
    {
        CHECK_NOT_NULL_THROW(frame, ip, obj);
        IL2CPP_ASSERT(hybridclr::metadata::MetadataUtil::IsVirtualMethod(method->flags));
        IL2CPP_ASSERT(!hybridclr::metadata::MetadataUtil::IsInterface(method->klass->flags));
        const MethodInfo* result = il2cpp_codegen_get_virtual_invoke_data(method->slot, obj).method;
        IL2CPP_ASSERT(!method->genericMethod || method->is_inflated);
        if (method->genericMethod && method->genericMethod->context.method_inst)
        {
            result = interop::Il2CppApi::GetGenericVirtualMethod(result, method);
        }
        return const_cast<MethodInfo*>(result);
    }

    IL2CPP_FORCE_INLINE static Il2CppObject* Box(Il2CppClass* klass, void* data)
    {
        return il2cpp::vm::Object::Box(klass, data);
    }

    IL2CPP_FORCE_INLINE static Il2CppObject* ObjectNew(Il2CppClass* klass)
    {
        return il2cpp::vm::Object::New(klass);
    }

    IL2CPP_FORCE_INLINE static void HiCastClass(InterpFrame* frame, InstructionWord* ip, Il2CppObject* obj, Il2CppClass* klass)
    {
        if (HYBRIDCLR_UNLIKELY(obj != nullptr && !il2cpp::vm::Class::IsAssignableFrom(klass, obj->klass)))
        {
            frame->ip = ip;
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetInvalidCastException("cast fail"), nullptr);
        }
    }

    IL2CPP_FORCE_INLINE static void* HiUnbox(InterpFrame* frame, InstructionWord* ip, Il2CppObject* obj, Il2CppClass* klass)
    {
        frame->ip = ip;
        if (il2cpp::vm::Class::IsNullable(klass))
        {
            if (!obj)
            {
                return nullptr;
            }
            klass = il2cpp::vm::Class::GetNullableArgument(klass);
        }
        return UnBox(obj, klass);
    }

    IL2CPP_FORCE_INLINE static void HiUnboxAny2StackObject(InterpFrame* frame, InstructionWord* ip, Il2CppObject* obj, Il2CppClass* klass, void* data)
    {
        frame->ip = ip;
        if (il2cpp::vm::Class::IsNullable(klass))
        {
            // il2cpp modify argument meaning in 2021
            UnBoxNullable(obj, klass, data);
        }
        else
        {
            CopyObjectData2StackDataByType(data, UnBox(obj, klass), klass);
        }
    }

    static void CopyObjectData2StackDataByType(void* dst, void* src, Il2CppClass* klass)
    {
        IL2CPP_ASSERT(IsClassValueType(klass));
        Il2CppTypeEnum type = klass->enumtype ? klass->castClass->byval_arg.type : klass->byval_arg.type;
        switch (type)
        {
        case IL2CPP_TYPE_BOOLEAN:
        case IL2CPP_TYPE_I1:
            *(int32_t*)dst = *(int8_t*)src;
            break;
        case IL2CPP_TYPE_U1:
            *(int32_t*)dst = *(uint8_t*)src;
            break;
        case IL2CPP_TYPE_I2:
            *(int32_t*)dst = *(int16_t*)src;
            break;
        case IL2CPP_TYPE_U2:
        case IL2CPP_TYPE_CHAR:
            *(int32_t*)dst = *(uint16_t*)src;
            break;
        case IL2CPP_TYPE_I4:
        case IL2CPP_TYPE_U4:
        case IL2CPP_TYPE_R4:
            *(int32_t*)dst = *(int32_t*)src;
            break;
        case IL2CPP_TYPE_I8:
        case IL2CPP_TYPE_U8:
        case IL2CPP_TYPE_R8:
            *(int64_t*)dst = *(int64_t*)src;
            break;
        case IL2CPP_TYPE_I:
        case IL2CPP_TYPE_U:
#if HYBRIDCLR_ARCH_64
            *(int64_t*)dst = *(int64_t*)src;
#else
            *(int32_t*)dst = *(int32_t*)src;
#endif
            break;
        default:
            int32_t dataSize = klass->instance_size - sizeof(Il2CppObject);
            if (dataSize <= sizeof(StackObject))
            {
                *(StackObject*)dst = *(StackObject*)src;
            }
            else
            {
                std::memmove(dst, src, dataSize);
            }
            break;
        }
    }

#pragma endregion

#pragma region typedref

    // TypedReference helpers.

    IL2CPP_FORCE_INLINE static Il2CppTypedRef MAKE_TYPEDREFERENCE(Il2CppClass* klazz, void* ptr)
    {
        return Il2CppTypedRef{&klazz->byval_arg, ptr, klazz};
    }

    IL2CPP_FORCE_INLINE static void* RefAnyType(Il2CppTypedRef ref)
    {
        return (void*)ref.type;
    }

    IL2CPP_FORCE_INLINE static void* RefAnyValue(InterpFrame* frame, InstructionWord* ip, Il2CppTypedRef ref, Il2CppClass* klass)
    {
        if (klass != ref.klass)
        {
            frame->ip = ip;
            il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetInvalidCastException(klass->name));
        }
        return ref.value;
    }

#pragma endregion

#pragma region array

    // SZ / MD array helpers.

    static constexpr int MAX_DIMENSION = 10;

    IL2CPP_FORCE_INLINE static Il2CppArray* ArrayNewSpecific(Il2CppClass* arrayClass, il2cpp_array_size_t n)
    {
        return il2cpp::vm::Array::NewSpecific(arrayClass, n);
    }

    IL2CPP_FORCE_INLINE static char* ArrayGetFirstElementAddress(Il2CppArray* arr)
    {
        return il2cpp::vm::Array::GetFirstElementAddress(arr);
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static T ArrayGet(Il2CppArray* arr, il2cpp_array_size_t index)
    {
        return il2cpp_array_get(arr, T, index);
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static void ArraySet(Il2CppArray* arr, il2cpp_array_size_t index, T value)
    {
        il2cpp_array_set(arr, T, index, value);
    }

    IL2CPP_FORCE_INLINE static void ArraySetRef(Il2CppArray* arr, il2cpp_array_size_t index, Il2CppObject* value)
    {
        il2cpp_array_setref(arr, index, value);
    }

    IL2CPP_FORCE_INLINE static void* ArrayAddrWithSize(Il2CppArray* arr, int32_t size, il2cpp_array_size_t index)
    {
        return (void*)il2cpp_array_addr_with_size(arr, size, index);
    }

    IL2CPP_FORCE_INLINE static void ArraySetRefWithSize(Il2CppArray* arr, int32_t size, il2cpp_array_size_t index, void* value)
    {
        il2cpp_array_setrefwithsize(arr, size, index, value);
    }

    IL2CPP_FORCE_INLINE static void SetArrayElementWithSize(Il2CppArray* array, uint32_t elementSize, int32_t index, void* value)
    {
        void* __p = (void*)il2cpp_array_addr_with_size(array, elementSize, index);
        memcpy(__p, value, elementSize);
    }

    static Il2CppArray* NewMdArray(Il2CppClass* fullArrKlass, StackObject* lengths, StackObject* lowerBounds)
    {
        il2cpp_array_size_t arrLengths[MAX_DIMENSION];
        il2cpp_array_size_t arrLowerBounds[MAX_DIMENSION];

        switch (fullArrKlass->rank)
        {
        case 1:
        {
            arrLengths[0] = lengths[0].i32;
            if (lowerBounds)
            {
                arrLowerBounds[0] = lowerBounds[0].i32;
            }
            break;
        }
        case 2:
        {
            arrLengths[0] = lengths[0].i32;
            arrLengths[1] = lengths[1].i32;
            if (lowerBounds)
            {
                arrLowerBounds[0] = lowerBounds[0].i32;
                arrLowerBounds[1] = lowerBounds[1].i32;
            }
            break;
        }
        default:
        {
            for (uint8_t i = 0; i < fullArrKlass->rank; i++)
            {
                arrLengths[i] = lengths[i].i32;
                if (lowerBounds)
                {
                    arrLowerBounds[i] = lowerBounds[i].i32;
                }
            }
            break;
        }
        }
        return il2cpp::vm::Array::NewFull(fullArrKlass, arrLengths, lowerBounds ? arrLowerBounds : nullptr);
    }

    IL2CPP_FORCE_INLINE static void* GetMdArrayElementAddress(InterpFrame* frame, InstructionWord* ip, Il2CppArray* arr, StackObject* indexs)
    {
        CHECK_NOT_NULL_THROW(frame, ip, arr);
        Il2CppClass* klass = arr->klass;
        uint32_t eleSize = klass->element_size;
        Il2CppArrayBounds* bounds = arr->bounds;
        char* arrayStart = il2cpp::vm::Array::GetFirstElementAddress(arr);
        switch (klass->rank)
        {
        case 1:
        {
            Il2CppArrayBounds& bound = bounds[0];
            il2cpp_array_size_t idx = (il2cpp_array_size_t)(indexs[0].i32 - bound.lower_bound);
            if (HYBRIDCLR_UNLIKELY(idx >= bound.length))
            {
                frame->ip = ip;
                utils::ExceptionUtil::RaiseGetIndexOutOfRangeException();
            }
            return arrayStart + (idx * eleSize);
        }
        case 2:
        {
            Il2CppArrayBounds& bound0 = bounds[0];
            il2cpp_array_size_t idx0 = (il2cpp_array_size_t)(indexs[0].i32 - bound0.lower_bound);
            Il2CppArrayBounds& bound1 = bounds[1];
            il2cpp_array_size_t idx1 = (il2cpp_array_size_t)(indexs[1].i32 - bound1.lower_bound);
            if (HYBRIDCLR_UNLIKELY(!(idx0 < bound0.length && idx1 < bound1.length)))
            {
                frame->ip = ip;
                utils::ExceptionUtil::RaiseGetIndexOutOfRangeException();
            }
            return arrayStart + ((idx0 * bound1.length) + idx1) * eleSize;
        }
        case 3:
        {
            Il2CppArrayBounds& bound0 = bounds[0];
            il2cpp_array_size_t idx0 = (il2cpp_array_size_t)(indexs[0].i32 - bound0.lower_bound);
            Il2CppArrayBounds& bound1 = bounds[1];
            il2cpp_array_size_t idx1 = (il2cpp_array_size_t)(indexs[1].i32 - bound1.lower_bound);
            Il2CppArrayBounds& bound2 = bounds[2];
            il2cpp_array_size_t idx2 = (il2cpp_array_size_t)(indexs[2].i32 - bound2.lower_bound);
            if (HYBRIDCLR_UNLIKELY(!(idx0 < bound0.length && idx1 < bound1.length && idx2 < bound2.length)))
            {
                frame->ip = ip;
                utils::ExceptionUtil::RaiseGetIndexOutOfRangeException();
            }
            return arrayStart + ((idx0 * bound1.length + idx1) * bound2.length + idx2) * eleSize;
        }
        default:
        {
            IL2CPP_ASSERT(klass->rank > 0);
            il2cpp_array_size_t totalIdx = 0;
            for (uint8_t i = 0; i < klass->rank; i++)
            {
                Il2CppArrayBounds& bound = bounds[i];
                il2cpp_array_size_t idx = (il2cpp_array_size_t)(indexs[i].i32 - bound.lower_bound);
                if (HYBRIDCLR_UNLIKELY(idx >= bound.length))
                {
                    frame->ip = ip;
                    utils::ExceptionUtil::RaiseGetIndexOutOfRangeException();
                }
                totalIdx = totalIdx * bound.length + idx;
            }
            return arrayStart + totalIdx * eleSize;
        }
        }
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static void GetMdArrayElementExpandToStack(InterpFrame* frame, InstructionWord* ip, Il2CppArray* arr, StackObject* indexs, void* value)
    {
        CHECK_NOT_NULL_THROW(frame, ip, arr);
        *(int32_t*)value = *(T*)GetMdArrayElementAddress(frame, ip, arr, indexs);
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static void GetMdArrayElementCopyToStack(InterpFrame* frame, InstructionWord* ip, Il2CppArray* arr, StackObject* indexs, void* value)
    {
        CHECK_NOT_NULL_THROW(frame, ip, arr);
        *(T*)value = *(T*)GetMdArrayElementAddress(frame, ip, arr, indexs);
    }

    IL2CPP_FORCE_INLINE static void GetMdArrayElementBySize(InterpFrame* frame, InstructionWord* ip, Il2CppArray* arr, StackObject* indexs, void* value)
    {
        CHECK_NOT_NULL_THROW(frame, ip, arr);
        utils::MemoryUtil::CopyBySize(value, GetMdArrayElementAddress(frame, ip, arr, indexs), arr->klass->element_size);
    }

    IL2CPP_FORCE_INLINE static void SetMdArrayElement(InterpFrame* frame, InstructionWord* ip, Il2CppArray* arr, StackObject* indexs, void* value)
    {
        CHECK_NOT_NULL_THROW(frame, ip, arr);
        utils::MemoryUtil::CopyBySize(GetMdArrayElementAddress(frame, ip, arr, indexs), value, arr->klass->element_size);
    }

    IL2CPP_FORCE_INLINE static void SetMdArrayElementWriteBarrier(InterpFrame* frame, InstructionWord* ip, Il2CppArray* arr, StackObject* indexs, void* value)
    {
        CHECK_NOT_NULL_THROW(frame, ip, arr);
        void* dst = GetMdArrayElementAddress(frame, ip, arr, indexs);
        uint32_t eleSize = arr->klass->element_size;
        utils::MemoryUtil::CopyBySize(dst, value, eleSize);
        interop::Il2CppApi::SetWriteBarrier((void**)dst, eleSize);
    }

#pragma endregion

#pragma region nullable

    // Nullable<T> helpers.

    IL2CPP_FORCE_INLINE static void InitNullableValueType(void* nullableValueTypeObj, void* data, Il2CppClass* klass)
    {
        IL2CPP_ASSERT(klass->castClass->size_inited);
        uint32_t size = klass->castClass->instance_size - sizeof(Il2CppObject);
        void* dataPtr = interop::Il2CppApi::GetNulllableDataOffset(nullableValueTypeObj, klass);
        std::memmove(dataPtr, data, size);
#if HYBRIDCLR_ENABLE_WRITE_BARRIERS
        if (klass->castClass->has_references)
        {
            interop::Il2CppApi::SetWriteBarrier((void**)dataPtr, size);
        }
#endif
        *interop::Il2CppApi::GetNulllableHasValueOffset(nullableValueTypeObj, klass) = 1;
    }

    IL2CPP_FORCE_INLINE static void NewNullableValueType(void* nullableValueTypeObj, void* data, Il2CppClass* klass)
    {
        IL2CPP_ASSERT(klass->castClass->size_inited);
        uint32_t size = klass->castClass->instance_size - sizeof(Il2CppObject);
        std::memmove(interop::Il2CppApi::GetNulllableDataOffset(nullableValueTypeObj, klass), data, size);
        *interop::Il2CppApi::GetNulllableHasValueOffset(nullableValueTypeObj, klass) = 1;
    }

    IL2CPP_FORCE_INLINE static bool IsNullableHasValue(void* nullableValueObj, Il2CppClass* klass)
    {
        IL2CPP_ASSERT(klass->castClass->size_inited);
        return *(interop::Il2CppApi::GetNulllableHasValueOffset(nullableValueObj, klass));
    }

    static void GetNullableValueOrDefault2StackDataByType(InterpFrame* frame, InstructionWord* ip, void* dst, void* nullableValueObj, Il2CppClass* klass)
    {
        Il2CppClass* eleClass = klass->castClass;
        IL2CPP_ASSERT(eleClass->size_inited);
        uint32_t size = eleClass->instance_size - sizeof(Il2CppObject);
        bool notNull = *interop::Il2CppApi::GetNulllableHasValueOffset(nullableValueObj, klass);
        void* srcData = interop::Il2CppApi::GetNulllableDataOffset(nullableValueObj, klass);

    LabelGet:
        IL2CPP_ASSERT(interop::Il2CppApi::IsClassValueType(eleClass));
        switch (eleClass->byval_arg.type)
        {
        case IL2CPP_TYPE_BOOLEAN:
        {
            *(int32_t*)dst = notNull ? *(uint8_t*)srcData : 0;
            break;
        }
        case IL2CPP_TYPE_I1:
        {
            *(int32_t*)dst = notNull ? *(int8_t*)srcData : 0;
            break;
        }
        case IL2CPP_TYPE_U1:
        {
            *(int32_t*)dst = notNull ? *(uint8_t*)srcData : 0;
            break;
        }
        case IL2CPP_TYPE_I2:
        {
            *(int32_t*)dst = notNull ? *(int16_t*)srcData : 0;
            break;
        }
        case IL2CPP_TYPE_U2:
        case IL2CPP_TYPE_CHAR:
        {
            *(int32_t*)dst = notNull ? *(uint16_t*)srcData : 0;
            break;
        }
        case IL2CPP_TYPE_I4:
        case IL2CPP_TYPE_U4:
        {
            *(int32_t*)dst = notNull ? *(int32_t*)srcData : 0;
            break;
        }
        case IL2CPP_TYPE_I8:
        case IL2CPP_TYPE_U8:
        {
            *(int64_t*)dst = notNull ? *(int64_t*)srcData : 0;
            break;
        }
        case IL2CPP_TYPE_R4:
        {
            *(float*)dst = notNull ? *(float*)srcData : 0;
            break;
        }
        case IL2CPP_TYPE_R8:
        {
            *(double*)dst = notNull ? *(double*)srcData : 0.0;
            break;
        }
        case IL2CPP_TYPE_I:
        case IL2CPP_TYPE_U:
        {
#if HYBRIDCLR_ARCH_64
            *(int64_t*)dst = notNull ? *(int64_t*)srcData : 0;
#else
            *(int32_t*)dst = notNull ? *(int32_t*)srcData : 0;
#endif
            break;
        }
        case IL2CPP_TYPE_VALUETYPE:
        case IL2CPP_TYPE_GENERICINST:
        {
            if (eleClass->enumtype)
            {
                eleClass = eleClass->castClass;
                goto LabelGet;
            }
            if (notNull)
            {
                std::memmove(dst, srcData, size);
            }
            else
            {
                std::memset(dst, 0, size);
            }
            break;
        }
        default:
        {
            frame->ip = ip;
            InterpreterHelperInternal::RaiseExecutionEngineException(frame, ip, "GetNullableValueOrDefault2StackDataByType");
        }
        }
    }

    static void GetNullableValueOrDefault2StackDataByType(InterpFrame* frame, InstructionWord* ip, void* dst, void* nullableValueObj, void* defaultData,
                                                          Il2CppClass* klass)
    {
        Il2CppClass* eleClass = klass->castClass;
        IL2CPP_ASSERT(eleClass->size_inited);
        uint32_t size = eleClass->instance_size - sizeof(Il2CppObject);
        void* srcData;
        bool notNull = *interop::Il2CppApi::GetNulllableHasValueOffset(nullableValueObj, klass);
        if (notNull)
        {
            srcData = interop::Il2CppApi::GetNulllableDataOffset(nullableValueObj, klass);
        }
        else
        {
            if (defaultData == nullptr)
            {
                frame->ip = ip;
                utils::ExceptionUtil::RaiseGetInvalidOperationException("Nullable object must have a value.");
            }
            srcData = defaultData;
        }
    LabelGet:
        switch (eleClass->byval_arg.type)
        {
        case IL2CPP_TYPE_BOOLEAN:
        {
            *(int32_t*)dst = *(uint8_t*)srcData;
            break;
        }
        case IL2CPP_TYPE_CHAR:
        {
            *(int32_t*)dst = *(uint16_t*)srcData;
            break;
        }
        case IL2CPP_TYPE_I1:
        {
            *(int32_t*)dst = *(int8_t*)srcData;
            break;
        }
        case IL2CPP_TYPE_U1:
        {
            *(int32_t*)dst = *(uint8_t*)srcData;
            break;
        }
        case IL2CPP_TYPE_I2:
        {
            *(int32_t*)dst = *(int16_t*)srcData;
            break;
        }
        case IL2CPP_TYPE_U2:
        {
            *(int32_t*)dst = *(uint16_t*)srcData;
            break;
        }
        case IL2CPP_TYPE_I4:
        case IL2CPP_TYPE_U4:
        {
            *(int32_t*)dst = *(int32_t*)srcData;
            break;
        }
        case IL2CPP_TYPE_I8:
        case IL2CPP_TYPE_U8:
        {
            *(int64_t*)dst = *(int64_t*)srcData;
            break;
        }
        case IL2CPP_TYPE_R4:
        {
            *(float*)dst = *(float*)srcData;
            break;
        }
        case IL2CPP_TYPE_R8:
        {
            *(double*)dst = *(double*)srcData;
            break;
        }
        case IL2CPP_TYPE_I:
        case IL2CPP_TYPE_U:
        {
#if HYBRIDCLR_ARCH_64
            *(int64_t*)dst = *(int64_t*)srcData;
#else
            *(int32_t*)dst = *(int32_t*)srcData;
#endif
            break;
        }
        case IL2CPP_TYPE_VALUETYPE:
        case IL2CPP_TYPE_GENERICINST:
        {
            if (eleClass->enumtype)
            {
                eleClass = eleClass->castClass;
                goto LabelGet;
            }
            std::memmove(dst, srcData, size);
            break;
        }
        default:
        {
            frame->ip = ip;
            InterpreterHelperInternal::RaiseExecutionEngineException(frame, ip, "GetNullableValue2StackDataByType");
        }
        }
    }

#pragma endregion

#pragma region interlocked

    // Interlocked compare/exchange.

    IL2CPP_FORCE_INLINE static int32_t HiInterlockedCompareExchange(int32_t* location, int32_t newValue, int32_t oldValue)
    {
        return il2cpp::icalls::mscorlib::System::Threading::Interlocked::CompareExchange(location, newValue, oldValue);
    }

    IL2CPP_FORCE_INLINE static int64_t HiInterlockedCompareExchange(int64_t* location, int64_t newValue, int64_t oldValue)
    {
        return il2cpp::icalls::mscorlib::System::Threading::Interlocked::CompareExchange64(location, newValue, oldValue);
    }

    IL2CPP_FORCE_INLINE static void* HiInterlockedCompareExchange(void** location, void* newValue, void* oldValue)
    {
        return il2cpp::icalls::mscorlib::System::Threading::Interlocked::CompareExchange_T(location, newValue, oldValue);
    }

    IL2CPP_FORCE_INLINE static int32_t HiInterlockedExchange(int32_t* location, int32_t newValue)
    {
        return il2cpp::icalls::mscorlib::System::Threading::Interlocked::Exchange(location, newValue);
    }

    IL2CPP_FORCE_INLINE static int64_t HiInterlockedExchange(int64_t* location, int64_t newValue)
    {
        return il2cpp::icalls::mscorlib::System::Threading::Interlocked::Exchange64(location, newValue);
    }

    IL2CPP_FORCE_INLINE static void* HiInterlockedExchange(void** location, void* newValue)
    {
        return il2cpp::icalls::mscorlib::System::Threading::Interlocked::ExchangePointer(location, newValue);
    }

#pragma endregion

#pragma region enum

    // Enum cast / hash.

    IL2CPP_FORCE_INLINE static int32_t UnsafeEnumCast(InterpFrame* frame, InstructionWord* ip, void* src, uint16_t type)
    {
        switch ((Il2CppTypeEnum)type)
        {
        case IL2CPP_TYPE_BOOLEAN:
            return *(int8_t*)src;
        case IL2CPP_TYPE_CHAR:
            return *(uint16_t*)src;
        case IL2CPP_TYPE_I1:
            return *(int8_t*)src;
        case IL2CPP_TYPE_U1:
            return *(uint8_t*)src;
        case IL2CPP_TYPE_I2:
            return *(int16_t*)src;
        case IL2CPP_TYPE_U2:
            return *(uint16_t*)src;
        case IL2CPP_TYPE_I4:
            return *(int32_t*)src;
        case IL2CPP_TYPE_U4:
            return *(uint32_t*)src;
        default:
            frame->ip = ip;
            InterpreterHelperInternal::RaiseExecutionEngineException(frame, ip, "UnsafeEnumCast not support type");
            return -1;
        }
    }

    IL2CPP_FORCE_INLINE static int32_t GetEnumLongHashCode(void* data)
    {
        int64_t value = *((int64_t*)data);
        return (int32_t)(value & 0xffffffff) ^ (int32_t)(value >> 32);
    }

#pragma endregion

#pragma region delegate

    // Delegate construct & invoke.

    IL2CPP_FORCE_INLINE static void ConstructDelegate(Il2CppDelegate* delegate, Il2CppObject* target, const MethodInfo* method)
    {
        interop::Il2CppApi::ConstructDelegate(delegate, target, method);
    }

    IL2CPP_FORCE_INLINE static void ConstructorDelegate2(MethodInfo* ctor, Il2CppDelegate* del, Il2CppObject* target, MethodInfo* method)
    {
        void* ctorArgs[2] = {target, (void*)&method};
        ctor->invoker_method(ctor->methodPointer, ctor, del, ctorArgs, NULL);
    }

    static void InvokeSingleDelegate(InterpFrame* frame, InstructionWord* ip, uint16_t invokeParamCount, const MethodInfo* method, Il2CppObject* obj,
                                     Managed2NativeCallMethod staticM2NMethod, Managed2NativeCallMethod instanceM2NMethod, uint16_t* argIdxs,
                                     StackObject* localVarBase, void* ret)
    {
        interop::HybridClrApi::SetupInterpreterImplementationForAotGeneratedMethod(method);
        if (MethodBridge::IsInterpreterDelegateRuntimeMethod(method) || !MethodBridge::IsValidNative2ManagedMethodPointer(method->methodPointer))
        {
            instanceM2NMethod = staticM2NMethod = MethodBridge::Managed2NativeCallByReflectionInvoke;
        }
        StackObject* target;
        switch ((int32_t)invokeParamCount - (int32_t)method->parameters_count)
        {
        case 0:
        {
            if (IsInstanceMethod(method))
            {
                CHECK_NOT_NULL_THROW(frame, ip, obj);
                target = localVarBase + argIdxs[0];
                target->obj = obj + interop::Il2CppApi::IsClassValueType(method->klass);
                instanceM2NMethod(method, argIdxs, localVarBase, ret);
            }
            else
            {
                InitClassCCtorWithoutUpdateIp(method->klass);
                staticM2NMethod(method, argIdxs + 1, localVarBase, ret);
            }
            break;
        }
        case -1:
        {
            IL2CPP_ASSERT(!IsInstanceMethod(method));
            target = localVarBase + argIdxs[0];
            target->obj = obj;
            instanceM2NMethod(method, argIdxs, localVarBase, ret);
            break;
        }
        case 1:
        {
            IL2CPP_ASSERT(invokeParamCount == method->parameters_count + 1);
            IL2CPP_ASSERT(IsInstanceMethod(method));
            target = localVarBase + argIdxs[1];
            CHECK_NOT_NULL_THROW(frame, ip, target->obj);
            staticM2NMethod(method, argIdxs + 1, localVarBase, ret);
            break;
        }
        default:
        {
            frame->ip = ip;
            InterpreterHelperInternal::RaiseExecutionEngineException(frame, ip, "bad delegate");
        }
        }
    }

    static Il2CppObject* InvokeDelegateBeginInvoke(InterpFrame* frame, InstructionWord* ip, const MethodInfo* method, uint16_t* argIdxs,
                                                   StackObject* localVarBase)
    {
        int32_t paramCount = method->parameters_count;
        RuntimeDelegate* del = (RuntimeDelegate*)localVarBase[argIdxs[0]].obj;
        CHECK_NOT_NULL_THROW(frame, ip, del);
        RuntimeDelegate* callBack = (RuntimeDelegate*)localVarBase[argIdxs[paramCount - 1]].obj;
        RuntimeObject* ctx = (RuntimeObject*)localVarBase[argIdxs[paramCount]].obj;
        IL2CPP_ASSERT(paramCount > 0);
        void** newArgs = (void**)alloca(sizeof(void*) * paramCount);
        newArgs[paramCount - 1] = {};
        for (int i = 0; i < paramCount - 2; i++)
        {
            const Il2CppType* argType = method->parameters[i];
            StackObject* argSrc = localVarBase + argIdxs[i + 1];
            void** argDst = newArgs + i;
            if (argType->byref)
            {
                argSrc = (StackObject*)argSrc->ptr;
            }
            if (hybridclr::metadata::MetadataUtil::IsValueTypeIgnoreByRef(argType))
            {
                *argDst = il2cpp::vm::Object::Box(il2cpp::vm::Class::FromIl2CppType(argType), argSrc);
            }
            else
            {
                *argDst = argSrc->ptr;
            }
        }
        return (RuntimeObject*)il2cpp_codegen_delegate_begin_invoke((RuntimeDelegate*)del, (void**)newArgs, callBack, ctx);
    }

    static void InvokeDelegateEndInvoke(InterpFrame* frame, InstructionWord* ip, const MethodInfo* method,
                                        const uint16_t* argIdxs, StackObject* localVarBase, void* ret)
    {
        void** args = static_cast<void**>(alloca(sizeof(void*) * method->parameters_count));
        for (int i = 0; i < method->parameters_count; ++i)
            args[i] = localVarBase[argIdxs[i + 1]].ptr;

        Il2CppObject* result = MethodBridge::FinishDelegateEndInvoke(method, args);
        if (!ret)
            return;
        if (metadata::MetadataUtil::IsValueTypeIgnoreByRef(method->return_type))
            HiUnboxAny2StackObject(frame, ip, result, il2cpp::vm::Class::FromIl2CppType(method->return_type), ret);
        else
            *static_cast<Il2CppObject**>(ret) = result;
    }

#pragma endregion

#pragma region exception flow

    // Interp exception-flow stack.

    static constexpr int EXCEPTION_FLOW_INFO_ALLOC_BATCH_NUM = 3;

    IL2CPP_FORCE_INLINE static void PushExceptionFlowInfo(InterpFrame* frame, MachineState& machine, const ExceptionFlowInfo& newExFlowInfo)
    {
        InterpFrameExtra* extra = EnsureInterpFrameExtra(frame, machine);
        if (extra->exFlowCount >= extra->exFlowCapaticy)
        {
            ExceptionFlowInfo* newEfi = machine.AllocExceptionFlow(EXCEPTION_FLOW_INFO_ALLOC_BATCH_NUM);
            if (extra->exFlowBase == nullptr)
            {
                extra->exFlowBase = newEfi;
            }
            extra->exFlowCapaticy += EXCEPTION_FLOW_INFO_ALLOC_BATCH_NUM;
        }
        extra->exFlowBase[extra->exFlowCount++] = newExFlowInfo;
    }

    IL2CPP_FORCE_INLINE static void PopPrevExceptionFlowInfo(InterpFrame* frame, ExceptionFlowInfo** curEx)
    {
        InterpFrameExtra* extra = frame->extra;
        IL2CPP_ASSERT(extra != nullptr);
        if (extra->exFlowCount >= 2)
        {
            extra->exFlowBase[extra->exFlowCount - 2] = extra->exFlowBase[extra->exFlowCount - 1];
            extra->exFlowBase[--extra->exFlowCount] = {};
            if (curEx)
            {
                *curEx = extra->exFlowBase + extra->exFlowCount - 1;
            }
        }
    }

    IL2CPP_FORCE_INLINE static void PopCurExceptionFlowInfo(InterpFrame* frame)
    {
        InterpFrameExtra* extra = frame->extra;
        IL2CPP_ASSERT(extra != nullptr);
        if (extra->exFlowCount >= 1)
        {
            extra->exFlowBase[--extra->exFlowCount] = {};
        }
    }

#pragma endregion

#pragma region exception raise

    // Raise / prepare exceptions (sets frame->ip when needed).

    IL2CPP_FORCE_INLINE static void RaiseExecutionEngineException(InterpFrame* frame, InstructionWord* ip, const char* msg)
    {
        frame->ip = ip;
        utils::ExceptionUtil::RaiseExecutionEngineException(msg);
    }

    IL2CPP_FORCE_INLINE static void RaiseAOTGenericMethodNotInstantiatedException(InterpFrame* frame, InstructionWord* ip, const MethodInfo* method)
    {
        frame->ip = ip;
        utils::ExceptionUtil::RaiseAOTGenericMethodNotInstantiatedException(method);
    }

    IL2CPP_FORCE_INLINE static void RaiseOverflowException(InterpFrame* frame, InstructionWord* ip)
    {
        frame->ip = ip;
        il2cpp::vm::Exception::RaiseOverflowException();
    }

    IL2CPP_FORCE_INLINE static void RaiseArgumentOutOfRangeException(InterpFrame* frame, InstructionWord* ip, const char* msg)
    {
        frame->ip = ip;
        il2cpp::vm::Exception::RaiseArgumentOutOfRangeException(msg);
    }

    IL2CPP_FORCE_INLINE static void PrepareExceptionForThrow(Il2CppException* ex, MethodInfo* lastManagedFrame)
    {
        il2cpp::vm::Exception::PrepareExceptionForThrow(ex, lastManagedFrame);
    }

    IL2CPP_FORCE_INLINE static void RaiseException(Il2CppException* ex, MethodInfo* lastManagedFrame)
    {
        il2cpp::vm::Exception::Raise(ex, lastManagedFrame);
    }

#pragma endregion

#pragma region stack data

    // Location/stack object expand & copy.

    IL2CPP_FORCE_INLINE static void ExpandLocationData2StackDataByType(void* retValue, LocationDataType type)
    {
        InterpreterUtil::ExpandLocationData2StackDataByType(retValue, type);
    }

    IL2CPP_FORCE_INLINE static void CopyLocationData2StackDataByType(StackObject* dst, StackObject* src, LocationDataType type)
    {
        InterpreterUtil::CopyLocationData2StackDataByType(dst, src, type);
    }

    IL2CPP_FORCE_INLINE static void CopyStackObject(StackObject* dst, StackObject* src, uint32_t n)
    {
        InterpreterUtil::CopyStackObject(dst, src, n);
    }

    IL2CPP_FORCE_INLINE static uint32_t GetStackObjectSizeByByteSize(uint32_t size)
    {
        return InterpreterUtil::GetStackObjectSizeByByteSize(size);
    }

#pragma endregion

#pragma region memory

    // Sized copy / unaligned / init / float casts.

    template <typename T>
    IL2CPP_FORCE_INLINE static T CastDoubleToInt(double value)
    {
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
        return ConvFloatingPoint<T, double>::Conv(value);
#else
        return il2cpp_codegen_cast_double_to_int<T>(value);
#endif
    }

    template <typename TInput, typename TOutput, typename TFloat>
    IL2CPP_FORCE_INLINE static TOutput CastFloatingPoint(TFloat value)
    {
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
#if IL2CPP_TARGET_ARM64
        // Match the AOT unsigned conversion before storing the result in a signed stack slot.
        if (std::is_unsigned<TInput>::value && sizeof(TInput) >= sizeof(uint32_t))
        {
            return static_cast<TOutput>(ConvFloatingPoint<TInput, TFloat>::Conv(value));
        }
#endif
        // TInput is the IL destination. TOutput is the signed stack slot used to store it.
        if (value < 0)
            return static_cast<TOutput>(static_cast<TInput>(ConvFloatingPoint<TOutput, TFloat>::Conv(value)));
        return static_cast<TOutput>(static_cast<TInput>(value));
#else
        return il2cpp_codegen_cast_floating_point<TInput, TOutput, TFloat>(value);
#endif
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static T UnalignedRead(const void* src)
    {
        return utils::MemoryUtil::UnalignedRead<T>(src);
    }

    template <typename T>
    IL2CPP_FORCE_INLINE static void UnalignedWrite(void* dst, T value)
    {
        utils::MemoryUtil::UnalignedWrite<T>(dst, value);
    }

    IL2CPP_FORCE_INLINE static void Copy1(void* dst, void* src)
    {
        utils::MemoryUtil::Copy1(dst, src);
    }

    IL2CPP_FORCE_INLINE static void Copy2(void* dst, void* src)
    {
        utils::MemoryUtil::Copy2(dst, src);
    }

    IL2CPP_FORCE_INLINE static void Copy4(void* dst, void* src)
    {
        utils::MemoryUtil::Copy4(dst, src);
    }

    IL2CPP_FORCE_INLINE static void Copy8(void* dst, void* src)
    {
        utils::MemoryUtil::Copy8(dst, src);
    }

    IL2CPP_FORCE_INLINE static void Copy12(void* dst, void* src)
    {
        utils::MemoryUtil::Copy12(dst, src);
    }

    IL2CPP_FORCE_INLINE static void Copy16(void* dst, void* src)
    {
        utils::MemoryUtil::Copy16(dst, src);
    }

    IL2CPP_FORCE_INLINE static void Copy20(void* dst, void* src)
    {
        utils::MemoryUtil::Copy20(dst, src);
    }

    IL2CPP_FORCE_INLINE static void Copy24(void* dst, void* src)
    {
        utils::MemoryUtil::Copy24(dst, src);
    }

    IL2CPP_FORCE_INLINE static void Copy28(void* dst, void* src)
    {
        utils::MemoryUtil::Copy28(dst, src);
    }

    IL2CPP_FORCE_INLINE static void Copy32(void* dst, void* src)
    {
        utils::MemoryUtil::Copy32(dst, src);
    }

    IL2CPP_FORCE_INLINE static void CopyNoOverlap8(void* dst, void* src)
    {
        utils::MemoryUtil::CopyNoOverlap8(dst, src);
    }

    IL2CPP_FORCE_INLINE static void CopyNoOverlap12(void* dst, void* src)
    {
        utils::MemoryUtil::CopyNoOverlap12(dst, src);
    }

    IL2CPP_FORCE_INLINE static void CopyNoOverlap16(void* dst, void* src)
    {
        utils::MemoryUtil::CopyNoOverlap16(dst, src);
    }

    IL2CPP_FORCE_INLINE static void CopyNoOverlap20(void* dst, void* src)
    {
        utils::MemoryUtil::CopyNoOverlap20(dst, src);
    }

    IL2CPP_FORCE_INLINE static void CopyNoOverlap24(void* dst, void* src)
    {
        utils::MemoryUtil::CopyNoOverlap24(dst, src);
    }

    IL2CPP_FORCE_INLINE static void CopyNoOverlap28(void* dst, void* src)
    {
        utils::MemoryUtil::CopyNoOverlap28(dst, src);
    }

    IL2CPP_FORCE_INLINE static void CopyNoOverlap32(void* dst, void* src)
    {
        utils::MemoryUtil::CopyNoOverlap32(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopyNoOverlap8(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopyNoOverlap8(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopyNoOverlap12(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopyNoOverlap12(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopyNoOverlap16(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopyNoOverlap16(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopyNoOverlap20(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopyNoOverlap20(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopyNoOverlap24(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopyNoOverlap24(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopyNoOverlap28(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopyNoOverlap28(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopyNoOverlap32(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopyNoOverlap32(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopy8(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopy8(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopy12(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopy12(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopy16(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopy16(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopy20(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopy20(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopy24(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopy24(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopy28(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopy28(dst, src);
    }

    IL2CPP_FORCE_INLINE static void UnalignedCopy32(void* dst, void* src)
    {
        utils::MemoryUtil::UnalignedCopy32(dst, src);
    }

    IL2CPP_FORCE_INLINE static void CopyBySize(void* dst, void* src, uint32_t size)
    {
        utils::MemoryUtil::CopyBySize(dst, src, size);
    }

    IL2CPP_FORCE_INLINE static void InitStackObjectN(StackObject* dst, size_t size)
    {
        // Fixed-size opcodes pass a constant, which the compiler can lower to stores.
        std::memset(dst, 0, size * sizeof(StackObject));
    }

    IL2CPP_FORCE_INLINE static void InitDefaultN(void* dst, size_t size)
    {
        utils::MemoryUtil::InitDefaultN(dst, size);
    }

#pragma endregion

#pragma region string / reflection / thread

    // String, reflection objects, thread-static.

    IL2CPP_FORCE_INLINE static Il2CppString* StringNewUtf16(const Il2CppChar* text, int32_t len)
    {
        return il2cpp::vm::String::NewUtf16(text, len);
    }

    IL2CPP_FORCE_INLINE static Il2CppString* StringNewSize(int32_t len)
    {
        return il2cpp::vm::String::NewSize(len);
    }

    IL2CPP_FORCE_INLINE static Il2CppObject* GetAssemblyObject(const Il2CppAssembly* assembly)
    {
        return (Il2CppObject*)il2cpp::vm::Reflection::GetAssemblyObject(assembly);
    }

    IL2CPP_FORCE_INLINE static Il2CppObject* GetMethodObject(const MethodInfo* method, Il2CppClass* refclass)
    {
        return (Il2CppObject*)il2cpp::vm::Reflection::GetMethodObject(method, refclass);
    }

    IL2CPP_FORCE_INLINE static void* GetThreadStaticData(int32_t offset)
    {
        return il2cpp::vm::Thread::GetThreadStaticData(offset);
    }

#pragma endregion

#pragma region misc

    // Barriers, sign-extend, shared constants.

    static constexpr int32_t kMaxRetValueTypeStackObjectSize = 1024;

    IL2CPP_FORCE_INLINE static void FullMemoryBarrier()
    {
        il2cpp::os::Atomic::FullMemoryBarrier();
    }

    // Publish the cctor-completed opcode without modifying the operands.
    IL2CPP_FORCE_INLINE static void RewriteOpcode(InstructionWord* ip, uint16_t opcode)
    {
        utils::AtomicUtil::StoreRelaxed(reinterpret_cast<int16_t*>(ip), static_cast<int16_t>(opcode));
    }

    template<typename T>
    IL2CPP_FORCE_INLINE static T GetResolvedData(const InterpMethodInfo* methodInfo, uint16_t index)
    {
        return (T)methodInfo->GetResolvedDataAt(index);
    }

    IL2CPP_FORCE_INLINE static uint8_t* GetOwnedData(const InterpMethodInfo* methodInfo, uint32_t byteOffset)
    {
        IL2CPP_ASSERT(methodInfo && methodInfo->GetOwnedDatas());
        return methodInfo->GetOwnedDatas() + byteOffset;
    }

    template<typename T>
    IL2CPP_FORCE_INLINE static T* GetOwnedDataAs(const InterpMethodInfo* methodInfo, uint32_t byteOffset)
    {
        IL2CPP_ASSERT((byteOffset % alignof(T)) == 0);
        return (T*)GetOwnedData(methodInfo, byteOffset);
    }

#pragma endregion
};

} // namespace interp
} // namespace hybridclr
