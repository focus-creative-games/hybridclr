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
#include <cstring>
#include "../CommonDef.h"

#if HYBRIDCLR_UNITY_6000_OR_NEWER
#include "codegen/il2cpp-codegen.h"
#else
#include "codegen/il2cpp-codegen-il2cpp.h"
#endif

#include "vm/ClassInlines.h"

#include "InterpreterDefs.h"
#include "../interop/Il2CppApi.h"

namespace hybridclr
{
namespace interp
{

struct TypeDesc
{
    LocationDataType type;
    uint32_t stackObjectSize; //
};

class InterpreterUtil
{
  public:
    static IL2CPP_FORCE_INLINE void RuntimeInitClassCCtor(Il2CppClass* klass)
    {
        il2cpp::vm::ClassInlines::InitFromCodegen(klass);
        if (!interop::Il2CppApi::IsCctorFinishOrNoCctor(klass))
        {
            il2cpp_codegen_runtime_class_init(klass);
        }
    }

    static IL2CPP_FORCE_INLINE void RuntimeInitClassCCtor(const MethodInfo* method)
    {
        RuntimeInitClassCCtor(method->klass);
    }

    static IL2CPP_FORCE_INLINE void RuntimeInitClassCCtorWithoutInitClass(Il2CppClass* klass)
    {
        if (!interop::Il2CppApi::IsCctorFinishOrNoCctor(klass))
        {
            il2cpp_codegen_runtime_class_init(klass);
        }
    }

    static IL2CPP_FORCE_INLINE void RuntimeInitClassCCtorWithoutInitClass(const MethodInfo* method)
    {
        RuntimeInitClassCCtorWithoutInitClass(method->klass);
    }

    static bool IsNeedExpandLocationType(LocationDataType type)
    {
        return type < LocationDataType::U8;
    }

    static TypeDesc GetTypeArgDesc(const Il2CppType* type);

    static LocationDataType GetLocationDataTypeByType(const Il2CppType* type)
    {
        return GetTypeArgDesc(type).type;
    }

    static void ExpandLocationData2StackDataByType(void* retValue, LocationDataType type)
    {
        switch (type)
        {
        case LocationDataType::I1:
            *(int32_t*)retValue = *(int8_t*)retValue;
            break;
        case LocationDataType::U1:
            *(int32_t*)retValue = *(uint8_t*)retValue;
            break;
        case LocationDataType::I2:
            *(int32_t*)retValue = *(int16_t*)retValue;
            break;
        case LocationDataType::U2:
            *(int32_t*)retValue = *(uint16_t*)retValue;
            break;
        default:
            break;
        }
    }

    static void CopyLocationData2StackDataByType(StackObject* dst, StackObject* src, LocationDataType type)
    {
        switch (type)
        {
        case LocationDataType::I1:
            *(int32_t*)dst = *(int8_t*)src;
            break;
        case LocationDataType::U1:
            *(int32_t*)dst = *(uint8_t*)src;
            break;
        case LocationDataType::I2:
            *(int32_t*)dst = *(int16_t*)src;
            break;
        case LocationDataType::U2:
            *(int32_t*)dst = *(uint16_t*)src;
            break;
        default:
            *dst = *src;
            break;
        }
    }

    static uint32_t GetStackObjectSizeByByteSize(uint32_t size)
    {
        return (size + 7) / 8;
    }

    static uint32_t GetTypeValueStackObjectSize(const Il2CppType* type);

    static TypeDesc GetValueTypeArgDescBySize(uint32_t size);
    static ArgOrLocOrFieldDescInfo ComputeValueTypArgOrLocOrFieldDescInfo(int32_t size, bool hasReference);
    static ArgOrLocOrFieldDescInfo ComputeArgOrLocOrFieldDescInfo(const Il2CppType* type);

    static Il2CppObject* TranslateNativeValueToBoxValue(const Il2CppType* type, void* value);

    static void CopyStackObject(StackObject* dst, StackObject* src, uint32_t count)
    {
        IL2CPP_ASSERT(dst + count <= src || src + count <= dst);
        switch (count)
        {
        case 8:
            dst[7] = src[7];
        case 7:
            dst[6] = src[6];
        case 6:
            dst[5] = src[5];
        case 5:
            dst[4] = src[4];
        case 4:
            dst[3] = src[3];
        case 3:
            dst[2] = src[2];
        case 2:
            dst[1] = src[1];
        case 1:
            *dst = *src;
            break;
        case 0:
            break;
        default:
            std::memcpy(dst, src, count * sizeof(StackObject));
        }
    }
};

} // namespace interp
} // namespace hybridclr
