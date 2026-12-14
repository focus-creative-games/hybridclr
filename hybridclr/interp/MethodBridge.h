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
#include "../CommonDef.h"
#include "InterpreterDefs.h"
#include "il2cpp-tabledefs.h"
#include "../interop/Il2CppApi.h"

namespace hybridclr
{
namespace interp
{
union StackObject;

typedef void (*Managed2NativeCallMethod)(const MethodInfo* method, uint16_t* argVarIndexs, StackObject* localVarBase, void* ret);
typedef void (*NativeClassCtor0)(Il2CppObject* obj, const MethodInfo* method);

struct Managed2NativeMethodInfo
{
    const char* signature;
    Managed2NativeCallMethod method;
};

struct Native2ManagedMethodInfo
{
    const char* signature;
    Il2CppMethodPointer method;
};

struct NativeAdjustThunkMethodInfo
{
    const char* signature;
    Il2CppMethodPointer method;
};

struct FullName2Signature
{
    const char* fullName;
    const char* signature;
};

extern const Managed2NativeMethodInfo g_managed2nativeStub[];
extern const Native2ManagedMethodInfo g_native2managedStub[];
extern const NativeAdjustThunkMethodInfo g_adjustThunkStub[];
extern const FullName2Signature g_fullName2SignatureStub[];

struct ReversePInvokeInfo
{
    int32_t index;
    Il2CppMethodPointer methodPointer;
    const MethodInfo* methodInfo;
};

struct ReversePInvokeMethodData
{
    const char* methodSig;
    Il2CppMethodPointer methodPointer;
};

extern const ReversePInvokeMethodData g_reversePInvokeMethodStub[];

typedef void (*PInvokeMethodPointer)(intptr_t method, uint16_t* argVarIndexs, StackObject* localVarBase, void* ret);

struct PInvokeMethodData
{
    const char* methodSig;
    PInvokeMethodPointer methodPointer;
};

extern const PInvokeMethodData g_PInvokeMethodStub[];

typedef void (*Managed2NativeFunctionPointerCallMethod)(Il2CppMethodPointer methodPointer, uint16_t* argVarIndexs, StackObject* localVarBase, void* ret);

struct Managed2NativeFunctionPointerCallData
{
    const char* methodSig;
    Managed2NativeFunctionPointerCallMethod methodPointer;
};

extern const Managed2NativeFunctionPointerCallData g_managed2NativeFunctionPointerCallStub[];

template <typename T>
uint64_t N2MAsUint64ValueOrAddress(T& value)
{
    return sizeof(T) <= 8 ? *(uint64_t*)&value : (uint64_t)&value;
}

template <typename T>
T& M2NFromValueOrAddress(void* value)
{
    // return sizeof(T) <= 8 ? *(T*)value : **(T**)value;
    return *(T*)value;
}

class MethodBridge
{
  public:
    static void Initialize();
    static Il2CppMethodPointer GetMethodPointer(Il2CppMetadataMethodDefinitionHandle methodHandle);
    static Il2CppMethodPointer GetMethodPointer(const MethodInfo* method);
    static Il2CppMethodPointer GetAdjustThunkMethodPointer(Il2CppMetadataMethodDefinitionHandle method);
    static Il2CppMethodPointer GetAdjustThunkMethodPointer(const MethodInfo* method);
    static Managed2NativeCallMethod GetManaged2NativeMethodPointer(const MethodInfo* method, bool forceStatic, bool isVirtual);
    static Managed2NativeCallMethod GetManaged2NativeMethodPointer(const metadata::ResolveStandAloneMethodSig& methodSig);
    static uint16_t GetManaged2NativeMethodBridgeId(const MethodInfo* method, bool forceStatic, bool isVirtual);
    static uint16_t GetManaged2NativeMethodBridgeId(const metadata::ResolveStandAloneMethodSig& methodSig);
    IL2CPP_FORCE_INLINE static Managed2NativeCallMethod GetManaged2NativeMethodByBridgeId(uint16_t methodBridgeId)
    {
        return s_managed2NativeBridgeTable[methodBridgeId];
    }
    static Managed2NativeFunctionPointerCallMethod GetManaged2NativeFunctionPointerMethodPointer(const MethodInfo* method, Il2CppCallConvention callConvention);
    static Managed2NativeFunctionPointerCallMethod GetManaged2NativeFunctionPointerMethodPointer(const metadata::ResolveStandAloneMethodSig& methodSig);

    static InvokerMethod GetMethodInvoker(Il2CppMetadataMethodDefinitionHandle methodHandle);
    static InvokerMethod GetMethodInvoker(const MethodInfo* method);

    static void NotSupportNative2Managed();
    static void NotSupportAdjustorThunk();
    static bool IsInterpreterDelegateRuntimeMethod(const MethodInfo* method);
    static Il2CppObject* FinishDelegateEndInvoke(const MethodInfo* method, void** args);

    static void Managed2NativeCallByReflectionInvoke(const MethodInfo* method, uint16_t* argVarIndexs, StackObject* localVarBase, void* ret);

    static Il2CppMethodPointer GetReversePInvokeWrapper(const Il2CppImage* image, const MethodInfo* method, Il2CppCallConvention callConvention);
    static const MethodInfo* GetMethodInfoByReversePInvokeWrapperIndex(int32_t index);
    static const MethodInfo* GetMethodInfoByReversePInvokeWrapperMethodPointer(Il2CppMethodPointer methodPointer);
    static int32_t GetWrapperIndexByReversePInvokeWrapperMethodPointer(Il2CppMethodPointer methodPointer);

    IL2CPP_FORCE_INLINE static bool IsValidNative2ManagedMethodPointer(Il2CppMethodPointer methodPointer)
    {
        return methodPointer != nullptr && methodPointer != (Il2CppMethodPointer)&NotSupportNative2Managed && methodPointer != interop::Il2CppApi::GetAnUnresolvedCallStubWasNotFound()
            && methodPointer != interop::Il2CppApi::GetAnUnresolvedCallStubWasNotFoundValueType();
    }

    IL2CPP_FORCE_INLINE static bool IsMethodPointerImplementedByInterp(const MethodInfo* method)
    {
        return method->isMethodPointerImplementedByInterp;
    }

    IL2CPP_FORCE_INLINE static bool HasInterpreterILBody(const MethodInfo* method)
    {
        return IsMethodPointerImplementedByInterp(method) &&
            (method->iflags & METHOD_IMPL_ATTRIBUTE_CODE_TYPE_MASK) == METHOD_IMPL_ATTRIBUTE_IL;
    }

    IL2CPP_FORCE_INLINE static bool IsMethodPointerValid(const MethodInfo* method)
    {
        return method->isMethodPointerValid;
    }

    IL2CPP_FORCE_INLINE static void SetupInterpreterImplementationForAotGeneratedMethod(const MethodInfo* method)
    {
        if (!method->hasTryImplementedByInterp)
        {
            SetupInterpreterImplementationForAotGeneratedMethodImpl(const_cast<MethodInfo*>(method));
        }
    }

    static void ConvertInvokeArgs(StackObject* resultArgs, const MethodInfo* method, MethodArgDesc* argDescs, void** args);

    static bool ComputeSignature(const MethodInfo* method, bool call, char* sigBuf, size_t bufferSize);
    static bool ComputeSignature(Il2CppMetadataMethodDefinitionHandle methodHandle, bool call, char* sigBuf, size_t bufferSize);
    static bool ComputeSignature(const Il2CppType* ret, const il2cpp::utils::dynamic_array<const Il2CppType*>& params, bool instanceCall, char* sigBuf,
                                 size_t bufferSize);

    static const char* GetValueTypeSignature(const char* fullName);

    static bool IsMethodInfoPointer(void* pointer);

  private:
    static Managed2NativeCallMethod* s_managed2NativeBridgeTable;
    static void SetupInterpreterImplementationForAotGeneratedMethodImpl(MethodInfo* method);
};

} // namespace interp
} // namespace hybridclr