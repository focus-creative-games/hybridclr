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

#include "InterpreterModule.h"

#include "Interpreter.h"

#include <unordered_map>
#include <unordered_set>

#include "Baselib.h"
#include "vm/GlobalMetadata.h"
#include "vm/MetadataCache.h"
#include "vm/MetadataLock.h"
#include "vm/Class.h"
#include "vm/Object.h"
#include "vm/Method.h"

#include "../metadata/MetadataModule.h"
#include "../metadata/MetadataUtil.h"
#include "../metadata/InterpreterImage.h"
#include "../transform/Transform.h"

#include "MethodBridge.h"
#include "InterpreterUtil.h"

namespace hybridclr
{
namespace interpreter
{
il2cpp::os::ThreadLocalValue InterpreterModule::s_machineState;

static Il2CppHashMap<const char*, Managed2NativeCallMethod, CStringHash, CStringEqualTo> s_managed2natives;
static Il2CppHashMap<const char*, Il2CppMethodPointer, CStringHash, CStringEqualTo> s_native2manageds;
static Il2CppHashMap<const char*, Il2CppMethodPointer, CStringHash, CStringEqualTo> s_adjustThunks;
static Il2CppHashMap<const char*, const char*, CStringHash, CStringEqualTo> s_fullName2signature;

static Il2CppHashMap<const MethodInfo*, const ReversePInvokeInfo*, il2cpp::utils::PointerHash<MethodInfo>> s_methodInfo2ReverseInfos;
static Il2CppHashMap<Il2CppMethodPointer, const ReversePInvokeInfo*, il2cpp::utils::PassThroughHash<Il2CppMethodPointer>> s_methodPointer2ReverseInfos;
static Il2CppHashMap<const char*, int32_t, CStringHash, CStringEqualTo> s_methodSig2Indexs;
static std::vector<ReversePInvokeInfo> s_reverseInfos;

static Il2CppHashMap<const char*, Managed2NativeFunctionPointerCallMethod, CStringHash, CStringEqualTo> s_managed2nativeFunctionPointers;

static std::unordered_map<void*, bool> s_functionPointerMap;

static baselib::ReentrantLock s_reversePInvokeMethodLock;

const MethodInfo* InterpreterModule::GetMethodInfoByReversePInvokeWrapperIndex(int32_t index)
{
    return s_reverseInfos[index].methodInfo;
}

const MethodInfo* InterpreterModule::GetMethodInfoByReversePInvokeWrapperMethodPointer(Il2CppMethodPointer methodPointer)
{
    auto it = s_methodPointer2ReverseInfos.find(methodPointer);
    return it != s_methodPointer2ReverseInfos.end() ? it->second->methodInfo : nullptr;
}

int32_t InterpreterModule::GetWrapperIndexByReversePInvokeWrapperMethodPointer(Il2CppMethodPointer methodPointer)
{
    auto it = s_methodPointer2ReverseInfos.find(methodPointer);
    return it != s_methodPointer2ReverseInfos.end() ? it->second->index : -1;
}

static void InitReversePInvokeInfo()
{
    for (int32_t i = 0;; i++)
    {
        const ReversePInvokeMethodData& data = g_reversePInvokeMethodStub[i];
        if (data.methodPointer == nullptr)
        {
            break;
        }
        s_reverseInfos.push_back({i, data.methodPointer, nullptr});
        auto it = s_methodSig2Indexs.find(data.methodSig);
        if (it == s_methodSig2Indexs.end())
        {
            s_methodSig2Indexs.insert({data.methodSig, i});
        }
    }
    s_methodInfo2ReverseInfos.resize(s_reverseInfos.size() * 2);
    s_methodPointer2ReverseInfos.resize(s_reverseInfos.size() * 2);
    for (ReversePInvokeInfo& rpi : s_reverseInfos)
    {
        s_methodPointer2ReverseInfos.insert({rpi.methodPointer, &rpi});
    }
}

constexpr int32_t kMaxSignatureNameLength = 1024 * 4;

Il2CppMethodPointer InterpreterModule::GetReversePInvokeWrapper(const Il2CppImage* image, const MethodInfo* method, Il2CppCallConvention callConvention)
{
    if (!hybridclr::metadata::IsStaticMethod(method))
    {
        return nullptr;
    }

    {
        il2cpp::os::FastAutoLock lock(&s_reversePInvokeMethodLock);
        auto it = s_methodInfo2ReverseInfos.find(method);
        if (it != s_methodInfo2ReverseInfos.end())
        {
            return it->second->methodPointer;
        }
    }

    char sigName[kMaxSignatureNameLength];
    sigName[0] = 'A' + callConvention;
    ComputeSignature(method, false, sigName + 1, sizeof(sigName) - 2);

    il2cpp::os::FastAutoLock lock(&s_reversePInvokeMethodLock);

    auto it = s_methodInfo2ReverseInfos.find(method);
    if (it != s_methodInfo2ReverseInfos.end())
    {
        return it->second->methodPointer;
    }

    auto it2 = s_methodSig2Indexs.find(sigName);
    if (it2 == s_methodSig2Indexs.end())
    {
        TEMP_FORMAT(methodSigBuf, "GetReversePInvokeWrapper fail. not find wrapper of method:%s", GetMethodNameWithSignature(method).c_str());
        RaiseExecutionEngineException(methodSigBuf);
    }
    int32_t wrapperIndex = it2->second;
    const ReversePInvokeMethodData& data = g_reversePInvokeMethodStub[wrapperIndex];
    if (data.methodPointer == nullptr || std::strcmp(data.methodSig, sigName))
    {
        TEMP_FORMAT(methodSigBuf, "GetReversePInvokeWrapper fail. exceed max wrapper num of method:%s", GetMethodNameWithSignature(method).c_str());
        RaiseExecutionEngineException(methodSigBuf);
    }

    s_methodSig2Indexs[sigName] = wrapperIndex + 1;

    ReversePInvokeInfo& rpi = s_reverseInfos[wrapperIndex];
    rpi.methodInfo = method;
    s_methodInfo2ReverseInfos.insert({method, &rpi});
    return rpi.methodPointer;
}

static void InitMethodBridge()
{
    for (size_t i = 0;; i++)
    {
        const Managed2NativeMethodInfo& method = g_managed2nativeStub[i];
        if (!method.signature)
        {
            break;
        }
        s_managed2natives.insert({method.signature, method.method});
    }
    for (size_t i = 0;; i++)
    {
        const Native2ManagedMethodInfo& method = g_native2managedStub[i];
        if (!method.signature)
        {
            break;
        }
        s_native2manageds.insert({method.signature, method.method});
    }

    for (size_t i = 0;; i++)
    {
        const NativeAdjustThunkMethodInfo& method = g_adjustThunkStub[i];
        if (!method.signature)
        {
            break;
        }
        s_adjustThunks.insert({method.signature, method.method});
    }
    for (size_t i = 0;; i++)
    {
        const FullName2Signature& nameSig = g_fullName2SignatureStub[i];
        if (!nameSig.fullName)
        {
            break;
        }
        s_fullName2signature.insert({nameSig.fullName, nameSig.signature});
    }
    for (size_t i = 0;; i++)
    {
        const Managed2NativeFunctionPointerCallData& method = g_managed2NativeFunctionPointerCallStub[i];
        if (!method.methodSig)
        {
            break;
        }
        s_managed2nativeFunctionPointers.insert({method.methodSig, method.methodPointer});
    }
}

void InterpreterModule::Initialize()
{
    InitMethodBridge();
    InitReversePInvokeInfo();
}

void InterpreterModule::NotSupportNative2Managed()
{
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException("NotSupportNative2Managed"));
}

void InterpreterModule::NotSupportAdjustorThunk()
{
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException("NotSupportAdjustorThunk"));
}

const char* InterpreterModule::GetValueTypeSignature(const char* fullName)
{
    auto it = s_fullName2signature.find(fullName);
    return it != s_fullName2signature.end() ? it->second : "$";
}

bool InterpreterModule::IsMethodInfoPointer(void* pointer)
{
    il2cpp::os::FastAutoLock lock(&il2cpp::vm::g_MetadataLock);
    return il2cpp::vm::MetadataContains(pointer);
}

static void* NotSupportInvoke(Il2CppMethodPointer, const MethodInfo* method, void*, void**)
{
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(method, true, sigName, sizeof(sigName) - 1);
    TEMP_FORMAT(errMsg, "Invoke method missing. sinature:%s %s.%s::%s", sigName, method->klass->namespaze, method->klass->name, method->name);
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException(errMsg));
    return nullptr;
}

static void NotSupportManaged2NativeFunctionMethod(Il2CppMethodPointer methodPointer, uint16_t* argVarIndexs, StackObject* localVarBase, void* ret)
{
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException("NotSupportManaged2NativeFunctionMethod"));
}

const Managed2NativeCallMethod GetManaged2NativeMethod(const Il2CppMetadataMethodDefinitionHandle method, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_managed2natives.find(sigName);
    return it != s_managed2natives.end() ? it->second : nullptr;
}

const Managed2NativeCallMethod GetManaged2NativeMethod(const MethodInfo* method, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_managed2natives.find(sigName);
    return it != s_managed2natives.end() ? it->second : nullptr;
}

const Il2CppMethodPointer GetNative2ManagedMethod(const Il2CppMetadataMethodDefinitionHandle method, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_native2manageds.find(sigName);
    return it != s_native2manageds.end() ? it->second : InterpreterModule::NotSupportNative2Managed;
}

const Il2CppMethodPointer GetNative2ManagedMethod(const MethodInfo* method, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_native2manageds.find(sigName);
    return it != s_native2manageds.end() ? it->second : InterpreterModule::NotSupportNative2Managed;
}

const Il2CppMethodPointer GetNativeAdjustMethodMethod(const Il2CppMetadataMethodDefinitionHandle methodHandle, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(methodHandle, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_adjustThunks.find(sigName);
    return it != s_adjustThunks.end() ? it->second : InterpreterModule::NotSupportAdjustorThunk;
}

const Il2CppMethodPointer GetNativeAdjustMethodMethod(const MethodInfo* method, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_adjustThunks.find(sigName);
    return it != s_adjustThunks.end() ? it->second : InterpreterModule::NotSupportAdjustorThunk;
}

static void RaiseMethodNotSupportException(const MethodInfo* method, const char* desc)
{
    TEMP_FORMAT(errMsg, "%s. %s.%s::%s", desc, method->klass->namespaze, method->klass->name, method->name);
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException(errMsg));
}

static void RaiseMethodNotSupportException(const Il2CppMethodDefinition* method, const char* desc)
{
    Il2CppClass* klass = il2cpp::vm::GlobalMetadata::GetTypeInfoFromTypeDefinitionIndex(method->declaringType);
    TEMP_FORMAT(errMsg, "%s. %s.%s::%s", desc, klass->namespaze, klass->name, il2cpp::vm::GlobalMetadata::GetStringFromIndex(method->nameIndex));
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException(errMsg));
}

Il2CppMethodPointer InterpreterModule::GetMethodPointer(const Il2CppMetadataMethodDefinitionHandle method)
{
    Il2CppMethodPointer ncm = GetNative2ManagedMethod(method, false);
    return ncm ? ncm : (Il2CppMethodPointer)NotSupportNative2Managed;
}

Il2CppMethodPointer InterpreterModule::GetMethodPointer(const MethodInfo* method)
{
    Il2CppMethodPointer ncm = GetNative2ManagedMethod(method, false);
    return ncm ? ncm : (Il2CppMethodPointer)NotSupportNative2Managed;
}

Il2CppMethodPointer InterpreterModule::GetAdjustThunkMethodPointer(const Il2CppMetadataMethodDefinitionHandle method)
{
    return GetNativeAdjustMethodMethod(method, false);
}

Il2CppMethodPointer InterpreterModule::GetAdjustThunkMethodPointer(const MethodInfo* method)
{
    return GetNativeAdjustMethodMethod(method, false);
}

void InterpreterModule::Managed2NativeCallByReflectionInvoke(const MethodInfo* method, uint16_t* argVarIndexs, StackObject* localVarBase, void* ret)
{
    if (hybridclr::metadata::IsInterpreterImplement(method))
    {
        Interpreter::Execute(method, localVarBase + argVarIndexs[0], ret);
        return;
    }
    if (method->invoker_method == nullptr)
    {
        char sigName[kMaxSignatureNameLength];
        ComputeSignature(method, true, sigName, sizeof(sigName) - 1);

        TEMP_FORMAT(errMsg, "GetManaged2NativeMethodPointer. sinature:%s not support.", sigName);
        RaiseMethodNotSupportException(method, errMsg);
    }
    if (!InitAndGetInterpreterDirectlyCallMethodPointer(method))
    {
        RaiseAOTGenericMethodNotInstantiatedException(method);
    }
    void* thisPtr;
    uint16_t* argVarIndexBase;
    if (hybridclr::metadata::IsInstanceMethod(method))
    {
        thisPtr = localVarBase[argVarIndexs[0]].obj;
        argVarIndexBase = argVarIndexs + 1;
    }
    else
    {
        thisPtr = nullptr;
        argVarIndexBase = argVarIndexs;
    }
    void* invokeParams[256];
    for (uint8_t i = 0; i < method->parameters_count; i++)
    {
        const Il2CppType* argType = GET_METHOD_PARAMETER_TYPE(method->parameters[i]);
        StackObject* argValue = localVarBase + argVarIndexBase[i];
        if (!argType->byref && hybridclr::metadata::IsValueType(argType))
        {
            invokeParams[i] = argValue;
        }
        else
        {
            invokeParams[i] = argValue->ptr;
        }
    }
    method->invoker_method(method->methodPointerCallByInterp, method, thisPtr, invokeParams, ret);
}

Managed2NativeCallMethod InterpreterModule::GetManaged2NativeMethodPointer(const MethodInfo* method, bool forceStatic)
{
    if (method->methodPointerCallByInterp == NotSupportNative2Managed || method->has_full_generic_sharing_signature)
    {
        return Managed2NativeCallByReflectionInvoke;
    }
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_managed2natives.find(sigName);
    return it != s_managed2natives.end() ? it->second : Managed2NativeCallByReflectionInvoke;
}

Managed2NativeCallMethod InterpreterModule::GetManaged2NativeMethodPointer(const metadata::ResolveStandAloneMethodSig& method)
{
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(method.returnType, method.params, metadata::IsPrologHasThis(method.flags), sigName, sizeof(sigName) - 1);
    auto it = s_managed2natives.find(sigName);
    return it != s_managed2natives.end() ? it->second : Managed2NativeCallByReflectionInvoke;
}

Managed2NativeFunctionPointerCallMethod InterpreterModule::GetManaged2NativeFunctionPointerMethodPointer(const MethodInfo* method,
                                                                                                         Il2CppCallConvention callConvention)
{
    char sigName[kMaxSignatureNameLength];
    sigName[0] = 'A' + callConvention;
    ComputeSignature(method, false, sigName + 1, sizeof(sigName) - 1);
    auto it = s_managed2nativeFunctionPointers.find(sigName);
    return it != s_managed2nativeFunctionPointers.end() ? it->second : NotSupportManaged2NativeFunctionMethod;
}

Managed2NativeFunctionPointerCallMethod InterpreterModule::GetManaged2NativeFunctionPointerMethodPointer(const metadata::ResolveStandAloneMethodSig& method)
{
    int32_t callConvention = method.flags & 0x7;
    char sigName[kMaxSignatureNameLength];
    sigName[0] = 'A' + callConvention;
    ComputeSignature(method.returnType, method.params, metadata::IsPrologHasThis(method.flags), sigName + 1, sizeof(sigName) - 1);
    auto it = s_managed2nativeFunctionPointers.find(sigName);
    return it != s_managed2nativeFunctionPointers.end() ? it->second : NotSupportManaged2NativeFunctionMethod;
}

static void RaiseExecutionEngineExceptionMethodIsNotFound(const MethodInfo* method)
{
    if (il2cpp::vm::Method::GetClass(method))
        RaiseExecutionEngineException(il2cpp::vm::Method::GetFullName(method).c_str());
    else
        RaiseExecutionEngineException(il2cpp::vm::Method::GetNameWithGenericTypes(method).c_str());
}

static void InterpreterInvoke(Il2CppMethodPointer methodPointer, const MethodInfo* method, void* __this, void** __args, void* __ret)
{
    InterpMethodInfo* imi = method->interpData ? (InterpMethodInfo*)method->interpData : InterpreterModule::GetInterpMethodInfo(method);
    bool isInstanceMethod = metadata::IsInstanceMethod(method);
    StackObject* args = (StackObject*)alloca(sizeof(StackObject) * imi->argStackObjectSize);
    if (isInstanceMethod)
    {
        if (IS_CLASS_VALUE_TYPE(method->klass))
        {
            __this = (Il2CppObject*)__this + (methodPointer != method->methodPointerCallByInterp);
        }
        args[0].ptr = __this;
    }

    MethodArgDesc* argDescs = imi->args + isInstanceMethod;
    ConvertInvokeArgs(args + isInstanceMethod, method, argDescs, __args);
    Interpreter::Execute(method, args, __ret);
}

static void InterpreterDelegateInvoke(Il2CppMethodPointer, const MethodInfo* method, void* __this, void** __args, void* __ret)
{
    Il2CppMulticastDelegate* del = (Il2CppMulticastDelegate*)__this;
    Il2CppDelegate** firstSubDel;
    int32_t subDelCount;
    if (del->delegates)
    {
        firstSubDel = (Il2CppDelegate**)il2cpp::vm::Array::GetFirstElementAddress(del->delegates);
        subDelCount = il2cpp::vm::Array::GetLength(del->delegates);
    }
    else
    {
        firstSubDel = (Il2CppDelegate**)&del;
        firstSubDel[0] = &del->delegate;
        subDelCount = 1;
    }

    void** newArgs = nullptr;
    for (int32_t i = 0; i < subDelCount; i++)
    {
        Il2CppDelegate* cur = firstSubDel[i];
        const MethodInfo* curMethod = cur->method;
        Il2CppObject* curTarget = cur->target;
        if (curMethod->invoker_method == nullptr)
        {
            RaiseExecutionEngineExceptionMethodIsNotFound(curMethod);
        }
        if (!InitAndGetInterpreterDirectlyCallMethodPointer(curMethod))
        {
            RaiseAOTGenericMethodNotInstantiatedException(curMethod);
        }
        switch ((int)(method->parameters_count - curMethod->parameters_count))
        {
        case 0:
        {
            if (metadata::IsInstanceMethod(curMethod) && !curTarget)
            {
                il2cpp::vm::Exception::RaiseNullReferenceException();
            }
            curTarget += (IS_CLASS_VALUE_TYPE(curMethod->klass));
            curMethod->invoker_method(curMethod->methodPointerCallByInterp, curMethod, curTarget, __args, __ret);
            break;
        }
        case -1:
        {
            IL2CPP_ASSERT(!hybridclr::metadata::IsInstanceMethod(curMethod));
            // Allocate on first use, then reuse the buffer for subsequent listeners.
            if (!newArgs)
            {
                newArgs = (void**)alloca(sizeof(void*) * (size_t)curMethod->parameters_count);
            }
            newArgs[0] = curTarget;
            // The bound target supplies the first parameter of the static method.
            for (int k = 0, endK = method->parameters_count; k < endK; k++)
            {
                newArgs[k + 1] = __args[k];
            }
            curMethod->invoker_method(curMethod->methodPointerCallByInterp, curMethod, nullptr, newArgs, __ret);
            break;
        }
        case 1:
        {
            IL2CPP_ASSERT(hybridclr::metadata::IsInstanceMethod(curMethod));
            curTarget = (Il2CppObject*)__args[0];
            if (!curTarget)
            {
                il2cpp::vm::Exception::RaiseNullReferenceException();
            }
            curMethod->invoker_method(curMethod->methodPointerCallByInterp, curMethod, curTarget, __args + 1, __ret);
            break;
        }
        default:
        {
            RaiseExecutionEngineException("bad delegate method");
            break;
        }
        }
    }
}

static void InvokeDelegateEndInvokeWithArgs(const MethodInfo* method, void** args, void* ret);

static void InterpreterDelegateBeginInvoke(Il2CppMethodPointer, const MethodInfo* method, void* __this, void** __args, void* __ret)
{
    RuntimeDelegate* del = (RuntimeDelegate*)__this;
    if (!del)
    {
        il2cpp::vm::Exception::RaiseNullReferenceException();
    }
    int32_t realParamCount = (int32_t)method->parameters_count - 2;
    RuntimeDelegate* callBack = (RuntimeDelegate*)__args[realParamCount];
    RuntimeObject* ctx = (RuntimeObject*)__args[realParamCount + 1];
    void** newArgs = (void**)alloca(sizeof(void*) * realParamCount);
    for (int i = 0; i < realParamCount; i++)
    {
        const Il2CppType* argType = GET_METHOD_PARAMETER_TYPE(method->parameters[i]);
        void* argSrc = __args[i];
        void** argDst = newArgs + i;
        if (hybridclr::metadata::IsValueType(argType))
        {
            *argDst = il2cpp::vm::Object::Box(il2cpp::vm::Class::FromIl2CppType(argType), argSrc);
        }
        else
        {
            *argDst = argType->byref ? *static_cast<Il2CppObject**>(argSrc) : argSrc;
        }
    }
    Il2CppAsyncResult* retObj = il2cpp_codegen_delegate_begin_invoke((RuntimeDelegate*)del, newArgs, callBack, ctx);
    if (__ret)
    {
        *(Il2CppAsyncResult**)__ret = retObj;
    }
}

static void InterpreterDelegateEndInvoke(Il2CppMethodPointer, const MethodInfo* method, void* __this, void** __args, void* __ret)
{
    InvokeDelegateEndInvokeWithArgs(method, __args, __ret);
}

Il2CppObject* InterpreterModule::InvokeDelegateBeginInvoke(const MethodInfo* method, uint16_t* argIdxs, StackObject* localVarBase)
{
    int32_t paramCount = method->parameters_count;
    RuntimeDelegate* del = (RuntimeDelegate*)localVarBase[argIdxs[0]].obj;
    if (!del)
    {
        il2cpp::vm::Exception::RaiseNullReferenceException();
    }
    RuntimeDelegate* callBack = (RuntimeDelegate*)localVarBase[argIdxs[paramCount - 1]].obj;
    RuntimeObject* ctx = (RuntimeObject*)localVarBase[argIdxs[paramCount]].obj;
    IL2CPP_ASSERT(paramCount > 0);
    void** newArgs = (void**)alloca(sizeof(void*) * (paramCount - 2));
    for (int i = 0; i < paramCount - 2; i++)
    {
        const Il2CppType* argType = GET_METHOD_PARAMETER_TYPE(method->parameters[i]);
        StackObject* argSrc = localVarBase + argIdxs[i + 1];
        void** argDst = newArgs + i;
        if (argType->byref)
        {
            argSrc = (StackObject*)argSrc->ptr;
        }
        if (hybridclr::metadata::IsValueType(argType))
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

void HiUnboxAny2StackObject(Il2CppObject* obj, Il2CppClass* klass, void* data);

void InterpreterModule::InvokeDelegateEndInvoke(const MethodInfo* method, const uint16_t* argIdxs, StackObject* localVarBase, void* ret)
{
    void** args = (void**)alloca(sizeof(void*) * method->parameters_count);
    for (int i = 0; i < method->parameters_count; ++i)
    {
        // all arguments in EndInvoke are passed by reference, so we need to dereference the pointer to get the actual value.
        args[i] = localVarBase[argIdxs[i + 1]].ptr;
    }
    InvokeDelegateEndInvokeWithArgs(method, args, ret);
}

static void InvokeDelegateEndInvokeWithArgs(const MethodInfo* method, void** args, void* ret)
{
    // EndInvoke has one address per ref/out parameter, followed by the AsyncResult.
    IL2CPP_ASSERT(method->parameters_count > 0);
    const int outArgCount = method->parameters_count - 1;
    Il2CppAsyncResult* asyncResult = (Il2CppAsyncResult*)args[outArgCount];
    Il2CppObject* result = il2cpp_codegen_delegate_end_invoke(asyncResult, outArgCount ? args : nullptr);
    if (ret != nullptr)
    {
        if (metadata::IsValueType(method->return_type))
        {
            Il2CppClass* retKlass = il2cpp::vm::Class::FromIl2CppType(method->return_type);
            HiUnboxAny2StackObject(result, retKlass, ret);
        }
        else
        {
            *(Il2CppObject**)ret = result;
        }
    }
}

static InvokerMethod GetInterpInvokerMethod(const Il2CppClass* klass, const char* methodName)
{
    if (!klass || !metadata::IsChildTypeOfMulticastDelegate(klass))
    {
        return InterpreterInvoke;
    }
    else
    {
        if (std::strcmp(methodName, "Invoke") == 0)
        {
            return InterpreterDelegateInvoke;
        }
        else if (std::strcmp(methodName, "BeginInvoke") == 0)
        {
            return InterpreterDelegateBeginInvoke;
        }
        else if (std::strcmp(methodName, "EndInvoke") == 0)
        {
            return InterpreterDelegateEndInvoke;
        }
        return InterpreterInvoke;
    }
}

InvokerMethod InterpreterModule::GetMethodInvoker(const Il2CppMetadataMethodDefinitionHandle methodHandle)
{
    const Il2CppMethodDefinition methodDef = il2cpp::vm::GlobalMetadata::GetMethodDefinitionFromHandle(methodHandle);
    Il2CppClass* klass = il2cpp::vm::GlobalMetadata::GetTypeInfoFromTypeDefinitionIndex(methodDef.declaringType);
    const char* methodName = il2cpp::vm::GlobalMetadata::GetStringFromIndex(methodDef.nameIndex);
    return GetInterpInvokerMethod(klass, methodName);
}

InvokerMethod InterpreterModule::GetMethodInvoker(const MethodInfo* method)
{
    Il2CppClass* klass = method->klass;
    return GetInterpInvokerMethod(klass, method->name);
}

bool InterpreterModule::IsImplementsByInterpreter(const MethodInfo* method)
{
    InvokerMethod invoker = method->invoker_method;
    return invoker == InterpreterInvoke || invoker == InterpreterDelegateInvoke || invoker == InterpreterDelegateBeginInvoke || invoker == InterpreterDelegateEndInvoke;
}

InterpMethodInfo* InterpreterModule::GetInterpMethodInfo(const MethodInfo* methodInfo)
{
    il2cpp::os::FastAutoLock lock(&il2cpp::vm::g_MetadataLock);

    if (methodInfo->interpData)
    {
        return (InterpMethodInfo*)methodInfo->interpData;
    }
    IL2CPP_ASSERT(methodInfo->isInterpterImpl);

    il2cpp::vm::Class::Init(methodInfo->klass);
    InterpMethodInfo* imi = transform::HiTransform::Transform(methodInfo);
    il2cpp::os::Atomic::FullMemoryBarrier();
    const_cast<MethodInfo*>(methodInfo)->interpData = imi;
    return imi;
}
} // namespace interpreter
} // namespace hybridclr
