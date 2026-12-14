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

#include "MethodBridge.h"

#include "hybridclr/interp/InterpreterDefs.h"
#include "hybridclr/metadata/InterpreterImage.h"
#include "vm/Object.h"
#include "vm/Class.h"
#include "vm/Method.h"
#include "vm/ThreadPoolMs.h"
#include "il2cpp-tabledefs.h"
#include "metadata/GenericMetadata.h"

#include "../metadata/TokenUtil.h"
#include "../metadata/MetadataIndex.h"
#include "../metadata/MetadataUtil.h"
#include "../metadata/MemberResolve.h"

#include "Engine.h"
#include "Interpreter.h"
#include "InterpreterUtil.h"
#include "InterpMethodInfoPublish.h"
#include "../utils/MemoryUtil.h"
#include "../utils/ExceptionUtil.h"
#include "../utils/CStringHash.h"
#include "../interop/MetadataCompat.h"
#include "../interop/Il2CppApi.h"
#include "../interop/HybridClrApi.h"

namespace hybridclr
{
namespace interp
{

void MethodBridge::ConvertInvokeArgs(StackObject* resultArgs, const MethodInfo* method, MethodArgDesc* argDescs, void** args)
{
    int32_t dstIdx = 0;
    for (uint8_t i = 0; i < method->parameters_count; i++)
    {
        StackObject* dst = resultArgs + dstIdx;
        MethodArgDesc& argDesc = argDescs[i];
        if (argDesc.passbyValWhenInvoke)
        {
            dst->ptr = args[i];
            ++dstIdx;
        }
        else
        {
#if SUPPORT_MEMORY_NOT_ALIGMENT_ACCESS
            InterpreterUtil::CopyStackObject(dst, (StackObject*)args[i], argDesc.stackObjectSize);
#else
            std::memcpy(dst, args[i], argDesc.stackObjectSize * sizeof(StackObject));
#endif
            dstIdx += argDesc.stackObjectSize;
        }
    }
}

static void AppendString(char* sigBuf, size_t bufSize, size_t& pos, const char* str)
{
    size_t len = std::strlen(str);
    if (pos + len < bufSize)
    {
        std::strcpy(sigBuf + pos, str);
        pos += len;
    }
    else
    {
        utils::ExceptionUtil::RaiseExecutionEngineException("");
    }
}

inline void AppendSignatureObjOrRefOrPointer(char* sigBuf, size_t bufSize, size_t& pos)
{
    AppendString(sigBuf, bufSize, pos, "u");
}

inline void AppendSignatureInterpreterValueType(char* sigBuf, size_t bufSize, size_t& pos)
{
    AppendString(sigBuf, bufSize, pos, "$");
}

static void AppendSignature(const Il2CppType* type, char* sigBuf, size_t bufferSize, size_t& pos, bool convertTypeName2SigName = true);

static bool IsSystemOrUnityAssembly(const Il2CppImage* image)
{
    const char* assName = image->nameNoExt;
    if (std::strcmp(assName, "mscorlib") == 0)
    {
        return true;
    }
    if (std::strncmp(assName, "System.", 7) == 0)
    {
        return true;
    }
    if (std::strncmp(assName, "UnityEngine.", 12) == 0)
    {
        return true;
    }
    return false;
}

static void BuildValueTypeFullName(const Il2CppClass* klass, char* sigBuf, size_t bufferSize, size_t& pos)
{
    if (klass->declaringType)
    {
        BuildValueTypeFullName(klass->declaringType, sigBuf, bufferSize, pos);
        AppendString(sigBuf, bufferSize, pos, "/");
        AppendString(sigBuf, bufferSize, pos, klass->name);
        return;
    }
    if (!IsSystemOrUnityAssembly(klass->image))
    {
        AppendString(sigBuf, bufferSize, pos, klass->image->nameNoExt);
        AppendString(sigBuf, bufferSize, pos, ":");
    }
    if (klass->namespaze[0])
    {
        AppendString(sigBuf, bufferSize, pos, klass->namespaze);
        AppendString(sigBuf, bufferSize, pos, ".");
    }
    AppendString(sigBuf, bufferSize, pos, klass->name);
}

static void BuildGenericValueTypeFullName(const Il2CppType* type, char* sigBuf, size_t bufferSize, size_t& pos)
{
    const Il2CppType* underlyingGenericType = type->data.generic_class->type;
    const Il2CppClass* underlyingGenericClass = il2cpp::vm::Class::FromIl2CppType(underlyingGenericType);
    BuildValueTypeFullName(underlyingGenericClass, sigBuf, bufferSize, pos);
    AppendString(sigBuf, bufferSize, pos, "<");
    const Il2CppGenericInst* classInst = metadata::MetadataUtil::GetGenericClassInst(type->data.generic_class);
    for (uint32_t i = 0; i < classInst->type_argc; ++i)
    {
        if (i != 0)
        {
            AppendString(sigBuf, bufferSize, pos, ",");
        }
        AppendSignature(classInst->type_argv[i], sigBuf, bufferSize, pos, false);
    }
    AppendString(sigBuf, bufferSize, pos, ">");
}

static void AppendSignature(const Il2CppType* type, char* sigBuf, size_t bufferSize, size_t& pos, bool convertTypeName2SigName)
{
    if (type->byref)
    {
        AppendSignatureObjOrRefOrPointer(sigBuf, bufferSize, pos);
        return;
    }
    switch (type->type)
    {
    case IL2CPP_TYPE_VOID:
        AppendString(sigBuf, bufferSize, pos, "v");
        break;
    case IL2CPP_TYPE_BOOLEAN:
        AppendString(sigBuf, bufferSize, pos, "u1");
        break;
    case IL2CPP_TYPE_I1:
        AppendString(sigBuf, bufferSize, pos, "i1");
        break;
    case IL2CPP_TYPE_U1:
        AppendString(sigBuf, bufferSize, pos, "u1");
        break;
    case IL2CPP_TYPE_I2:
        AppendString(sigBuf, bufferSize, pos, "i2");
        break;
    case IL2CPP_TYPE_U2:
    case IL2CPP_TYPE_CHAR:
        AppendString(sigBuf, bufferSize, pos, "u2");
        break;
    case IL2CPP_TYPE_I4:
        AppendString(sigBuf, bufferSize, pos, "i4");
        break;
    case IL2CPP_TYPE_U4:
        AppendString(sigBuf, bufferSize, pos, "u4");
        break;
    case IL2CPP_TYPE_R4:
        AppendString(sigBuf, bufferSize, pos, "r4");
        break;
    case IL2CPP_TYPE_R8:
        AppendString(sigBuf, bufferSize, pos, "r8");
        break;
    case IL2CPP_TYPE_I8:
        AppendString(sigBuf, bufferSize, pos, "i8");
        break;
    case IL2CPP_TYPE_U8:
        AppendString(sigBuf, bufferSize, pos, "u8");
        break;
    case IL2CPP_TYPE_I:
        AppendString(sigBuf, bufferSize, pos, "i");
        break;
    case IL2CPP_TYPE_U:
        AppendString(sigBuf, bufferSize, pos, "u");
        break;
    case IL2CPP_TYPE_TYPEDBYREF:
    {
        IL2CPP_ASSERT(sizeof(Il2CppTypedRef) == sizeof(void*) * 3);
        AppendString(sigBuf, bufferSize, pos, "typedbyref");
        break;
    }
    case IL2CPP_TYPE_VALUETYPE:
    {
        HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, type->data.typeHandle);
        if (metadata::MetadataUtil::IsEnumType(typeDef))
        {
            AppendSignature(metadata::MetadataUtil::GetEnumElementIl2CppTypeFromTypeHandle(type->data.typeHandle), sigBuf, bufferSize, pos);
            break;
        }
        if (metadata::MetadataUtil::IsInterpreterType(typeDef))
        {
            AppendSignatureInterpreterValueType(sigBuf, bufferSize, pos);
            break;
        }
        char tempFullName[1024];
        size_t fullNamePos = 0;
        Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type);
        BuildValueTypeFullName(klass, tempFullName, sizeof(tempFullName) - 1, fullNamePos);
        tempFullName[fullNamePos] = 0;
        AppendString(sigBuf, bufferSize, pos, convertTypeName2SigName ? MethodBridge::GetValueTypeSignature(tempFullName) : tempFullName);
        break;
    }
    case IL2CPP_TYPE_GENERICINST:
    {
        const Il2CppType* underlyingGenericType = type->data.generic_class->type;
        if (underlyingGenericType->type == IL2CPP_TYPE_CLASS)
        {
            AppendSignatureObjOrRefOrPointer(sigBuf, bufferSize, pos);
            break;
        }
        HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(underlyingTypeDef, underlyingGenericType->data.typeHandle);
        if (metadata::MetadataUtil::IsEnumType(underlyingTypeDef))
        {
            AppendSignature(metadata::MetadataUtil::GetEnumElementIl2CppTypeFromTypeHandle(underlyingGenericType->data.typeHandle), sigBuf, bufferSize, pos);
            break;
        }
        IL2CPP_ASSERT(underlyingGenericType->type == IL2CPP_TYPE_VALUETYPE);
        if (metadata::MetadataUtil::IsInterpreterType(underlyingTypeDef))
        {
            AppendSignatureInterpreterValueType(sigBuf, bufferSize, pos);
            break;
        }

        char tempFullName[1024];
        size_t fullNamePos = 0;
        BuildGenericValueTypeFullName(type, tempFullName, sizeof(tempFullName) - 1, fullNamePos);
        tempFullName[fullNamePos] = 0;
        AppendString(sigBuf, bufferSize, pos, convertTypeName2SigName ? MethodBridge::GetValueTypeSignature(tempFullName) : tempFullName);
        break;
    }
    case IL2CPP_TYPE_VAR:
    case IL2CPP_TYPE_MVAR:
    {
        AppendString(sigBuf, bufferSize, pos, "!");
        break;
    }
    default:
        AppendSignatureObjOrRefOrPointer(sigBuf, bufferSize, pos);
        break;
    }
}

bool MethodBridge::ComputeSignature(const Il2CppType* ret, const il2cpp::utils::dynamic_array<const Il2CppType*>& params, bool instanceCall, char* sigBuf,
                                    size_t bufferSize)
{
    size_t pos = 0;
    AppendSignature(ret, sigBuf, bufferSize, pos);

    if (instanceCall)
    {
        AppendSignatureObjOrRefOrPointer(sigBuf, bufferSize, pos);
    }

    for (uint32_t i = 0, paramCount = (uint32_t)params.size(); i < paramCount; i++)
    {
        AppendSignature(params[i], sigBuf, bufferSize, pos);
    }
    sigBuf[pos] = 0;
    return true;
}

bool MethodBridge::ComputeSignature(Il2CppMetadataMethodDefinitionHandle methodHandle, bool call, char* sigBuf, size_t bufferSize)
{
    size_t pos = 0;
    if (!methodHandle)
    {
        AppendString(sigBuf, bufferSize, pos, "!");
        return true;
    }
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(method, methodHandle);

    const Il2CppImage* image = metadata::InterpreterImage::GetImage(methodHandle)->GetIl2CppImage();

    AppendSignature(interop::Il2CppApi::GetIl2CppTypeFromIndex(method->returnType), sigBuf, bufferSize, pos);

    if (call && metadata::MetadataUtil::IsInstanceMethod(method))
    {
        AppendSignatureObjOrRefOrPointer(sigBuf, bufferSize, pos);
    }

    for (uint16_t i = 0; i < method->parameterCount; i++)
    {
        HYBRIDCLR_DECODE_PARAM_DEFINITION_FROM_METHOD_AND_INDEX(paramDef, methodHandle, i);
        TypeIndex paramTypeIndex = paramDef.typeIndex;
        AppendSignature(interop::Il2CppApi::GetIl2CppTypeFromIndex(paramTypeIndex), sigBuf, bufferSize, pos);
    }
    sigBuf[pos] = 0;
    return true;
}

static bool ContainsGenericParameters(const MethodInfo* method)
{
    IL2CPP_ASSERT(method->is_inflated);
    auto& ctx = method->genericMethod->context;
    if (ctx.class_inst && il2cpp::metadata::GenericMetadata::ContainsGenericParameters(ctx.class_inst))
    {
        return true;
    }
    if (ctx.method_inst && il2cpp::metadata::GenericMetadata::ContainsGenericParameters(ctx.method_inst))
    {
        return true;
    }
    return false;
}

bool MethodBridge::ComputeSignature(const MethodInfo* method, bool call, char* sigBuf, size_t bufferSize)
{
    size_t pos = 0;
    if (method->is_generic || (method->is_inflated && ContainsGenericParameters(method)))
    {
        AppendString(sigBuf, bufferSize, pos, "!");
        return true;
    }

    AppendSignature(method->return_type, sigBuf, bufferSize, pos);

    if (call && metadata::MetadataUtil::IsInstanceMethod(method))
    {
        AppendSignatureObjOrRefOrPointer(sigBuf, bufferSize, pos);
    }

    for (uint8_t i = 0; i < method->parameters_count; i++)
    {
        AppendSignature(method->parameters[i], sigBuf, bufferSize, pos);
    }
    sigBuf[pos] = 0;
    return true;
}

static Il2CppHashMap<const char*, Managed2NativeCallMethod, utils::CStringHash, utils::CStringEqualTo> s_managed2natives;
static Il2CppHashMap<Managed2NativeCallMethod, uint16_t, il2cpp::utils::PassThroughHash<Managed2NativeCallMethod>> s_managed2NativeMethodToBridgeId;
static Managed2NativeCallMethod* s_managed2NativeBridgeTableImpl = nullptr;
Managed2NativeCallMethod* MethodBridge::s_managed2NativeBridgeTable = nullptr;
static Il2CppHashMap<const char*, Il2CppMethodPointer, utils::CStringHash, utils::CStringEqualTo> s_native2manageds;
static Il2CppHashMap<const char*, Il2CppMethodPointer, utils::CStringHash, utils::CStringEqualTo> s_adjustThunks;
static Il2CppHashMap<const char*, const char*, utils::CStringHash, utils::CStringEqualTo> s_fullName2signature;

static Il2CppHashMap<const MethodInfo*, const ReversePInvokeInfo*, il2cpp::utils::PointerHash<MethodInfo>> s_methodInfo2ReverseInfos;
static Il2CppHashMap<Il2CppMethodPointer, const ReversePInvokeInfo*, il2cpp::utils::PassThroughHash<Il2CppMethodPointer>> s_methodPointer2ReverseInfos;
static Il2CppHashMap<const char*, int32_t, utils::CStringHash, utils::CStringEqualTo> s_methodSig2Indexs;
static std::vector<ReversePInvokeInfo> s_reverseInfos;

static Il2CppHashMap<const char*, Managed2NativeFunctionPointerCallMethod, utils::CStringHash, utils::CStringEqualTo> s_managed2nativeFunctionPointers;

static baselib::ReentrantLock s_reversePInvokeMethodLock;

const MethodInfo* MethodBridge::GetMethodInfoByReversePInvokeWrapperIndex(int32_t index)
{
    return s_reverseInfos[index].methodInfo;
}

const MethodInfo* MethodBridge::GetMethodInfoByReversePInvokeWrapperMethodPointer(Il2CppMethodPointer methodPointer)
{
    auto it = s_methodPointer2ReverseInfos.find(methodPointer);
    return it != s_methodPointer2ReverseInfos.end() ? it->second->methodInfo : nullptr;
}

int32_t MethodBridge::GetWrapperIndexByReversePInvokeWrapperMethodPointer(Il2CppMethodPointer methodPointer)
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

Il2CppMethodPointer MethodBridge::GetReversePInvokeWrapper(const Il2CppImage* image, const MethodInfo* method, Il2CppCallConvention callConvention)
{
    if (!metadata::MetadataUtil::IsStaticMethod(method))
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
        TEMP_FORMAT(methodSigBuf, "GetReversePInvokeWrapper fail. not find wrapper of method:%s",
                    utils::StringUtil::GetMethodNameWithSignature(method).c_str());
        utils::ExceptionUtil::RaiseExecutionEngineException(methodSigBuf);
    }
    int32_t wrapperIndex = it2->second;
    const ReversePInvokeMethodData& data = g_reversePInvokeMethodStub[wrapperIndex];
    if (data.methodPointer == nullptr || std::strcmp(data.methodSig, sigName))
    {
        TEMP_FORMAT(methodSigBuf, "GetReversePInvokeWrapper fail. exceed max wrapper num of method:%s",
                    utils::StringUtil::GetMethodNameWithSignature(method).c_str());
        utils::ExceptionUtil::RaiseExecutionEngineException(methodSigBuf);
    }

    s_methodSig2Indexs[sigName] = wrapperIndex + 1;

    ReversePInvokeInfo& rpi = s_reverseInfos[wrapperIndex];
    rpi.methodInfo = method;
    s_methodInfo2ReverseInfos.insert({method, &rpi});
    return rpi.methodPointer;
}

static void InitMethodBridge()
{
    std::vector<Managed2NativeCallMethod> bridges;
    bridges.reserve(1024);

    // Fallback reflection invoke is always bridge id 0.
    bridges.push_back(MethodBridge::Managed2NativeCallByReflectionInvoke);
    s_managed2NativeMethodToBridgeId.insert({MethodBridge::Managed2NativeCallByReflectionInvoke, 0});

    for (size_t i = 0;; i++)
    {
        const Managed2NativeMethodInfo& method = g_managed2nativeStub[i];
        if (!method.signature)
        {
            break;
        }
        s_managed2natives.insert({method.signature, method.method});
        if (s_managed2NativeMethodToBridgeId.find(method.method) == s_managed2NativeMethodToBridgeId.end())
        {
            if (bridges.size() > UINT16_MAX)
            {
                utils::ExceptionUtil::RaiseExecutionEngineException("too many managed2native method bridges (exceed UINT16_MAX)");
            }
            uint16_t bridgeId = (uint16_t)bridges.size();
            bridges.push_back(method.method);
            s_managed2NativeMethodToBridgeId.insert({method.method, bridgeId});
        }
    }

    s_managed2NativeBridgeTableImpl = (Managed2NativeCallMethod*)HYBRIDCLR_MALLOC(sizeof(Managed2NativeCallMethod) * bridges.size());
    std::memcpy(s_managed2NativeBridgeTableImpl, bridges.data(), sizeof(Managed2NativeCallMethod) * bridges.size());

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

void MethodBridge::Initialize()
{
    InitMethodBridge();
    s_managed2NativeBridgeTable = s_managed2NativeBridgeTableImpl;
    InitReversePInvokeInfo();
}

void MethodBridge::NotSupportNative2Managed()
{
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException("NotSupportNative2Managed"));
}

void MethodBridge::NotSupportAdjustorThunk()
{
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException("NotSupportAdjustorThunk"));
}

const char* MethodBridge::GetValueTypeSignature(const char* fullName)
{
    auto it = s_fullName2signature.find(fullName);
    return it != s_fullName2signature.end() ? it->second : "$";
}

bool MethodBridge::IsMethodInfoPointer(void* pointer)
{
    return interop::Il2CppApi::MetadataContains(pointer);
}

static void* NotSupportInvoke(Il2CppMethodPointer, const MethodInfo* method, void*, void**)
{
    char sigName[kMaxSignatureNameLength];
    MethodBridge::ComputeSignature(method, true, sigName, sizeof(sigName) - 1);
    TEMP_FORMAT(errMsg, "Invoke method missing. sinature:%s %s.%s::%s", sigName, method->klass->namespaze, method->klass->name, method->name);
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException(errMsg));
    return nullptr;
}

static void NotSupportManaged2NativeFunctionMethod(Il2CppMethodPointer methodPointer, uint16_t* argVarIndexs, StackObject* localVarBase, void* ret)
{
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException("NotSupportManaged2NativeFunctionMethod"));
}

const Managed2NativeCallMethod GetManaged2NativeMethod(Il2CppMetadataMethodDefinitionHandle method, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    MethodBridge::ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_managed2natives.find(sigName);
    return it != s_managed2natives.end() ? it->second : nullptr;
}

const Managed2NativeCallMethod GetManaged2NativeMethod(const MethodInfo* method, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    MethodBridge::ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_managed2natives.find(sigName);
    return it != s_managed2natives.end() ? it->second : nullptr;
}

const Il2CppMethodPointer GetNative2ManagedMethod(Il2CppMetadataMethodDefinitionHandle method, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    MethodBridge::ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_native2manageds.find(sigName);
    return it != s_native2manageds.end() ? it->second : MethodBridge::NotSupportNative2Managed;
}

const Il2CppMethodPointer GetNative2ManagedMethod(const MethodInfo* method, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    MethodBridge::ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_native2manageds.find(sigName);
    return it != s_native2manageds.end() ? it->second : MethodBridge::NotSupportNative2Managed;
}

const Il2CppMethodPointer GetNativeAdjustMethodMethod(Il2CppMetadataMethodDefinitionHandle methodHandle, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    MethodBridge::ComputeSignature(methodHandle, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_adjustThunks.find(sigName);
    return it != s_adjustThunks.end() ? it->second : MethodBridge::NotSupportAdjustorThunk;
}

const Il2CppMethodPointer GetNativeAdjustMethodMethod(const MethodInfo* method, bool forceStatic)
{
    char sigName[kMaxSignatureNameLength];
    MethodBridge::ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_adjustThunks.find(sigName);
    return it != s_adjustThunks.end() ? it->second : MethodBridge::NotSupportAdjustorThunk;
}

static void RaiseMethodNotSupportException(const MethodInfo* method, const char* desc)
{
    TEMP_FORMAT(errMsg, "%s. %s.%s::%s", desc, method->klass->namespaze, method->klass->name, method->name);
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException(errMsg));
}

Il2CppMethodPointer MethodBridge::GetMethodPointer(Il2CppMetadataMethodDefinitionHandle method)
{
    Il2CppMethodPointer ncm = GetNative2ManagedMethod(method, false);
    return ncm ? ncm : (Il2CppMethodPointer)NotSupportNative2Managed;
}

Il2CppMethodPointer MethodBridge::GetMethodPointer(const MethodInfo* method)
{
    Il2CppMethodPointer ncm = GetNative2ManagedMethod(method, false);
    return ncm ? ncm : (Il2CppMethodPointer)NotSupportNative2Managed;
}

Il2CppMethodPointer MethodBridge::GetAdjustThunkMethodPointer(Il2CppMetadataMethodDefinitionHandle method)
{
    return GetNativeAdjustMethodMethod(method, false);
}

Il2CppMethodPointer MethodBridge::GetAdjustThunkMethodPointer(const MethodInfo* method)
{
    return GetNativeAdjustMethodMethod(method, false);
}

bool MethodBridge::IsInterpreterDelegateRuntimeMethod(const MethodInfo* method)
{
    return IsMethodPointerImplementedByInterp(method) &&
        (method->iflags & METHOD_IMPL_ATTRIBUTE_CODE_TYPE_MASK) == METHOD_IMPL_ATTRIBUTE_RUNTIME &&
        metadata::MetadataUtil::IsChildTypeOfMulticastDelegate(method->klass);
}

void MethodBridge::Managed2NativeCallByReflectionInvoke(const MethodInfo* method, uint16_t* argVarIndexs, StackObject* localVarBase, void* ret)
{
    const bool isDelegateRuntimeMethod = IsInterpreterDelegateRuntimeMethod(method);
    if (HasInterpreterILBody(method))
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
    SetupInterpreterImplementationForAotGeneratedMethod(method);
    if (!isDelegateRuntimeMethod && !IsMethodPointerValid(method))
    {
        utils::ExceptionUtil::RaiseAOTGenericMethodNotInstantiatedException(method);
    }
    void* thisPtr;
    uint16_t* argVarIndexBase;
    if (metadata::MetadataUtil::IsInstanceMethod(method))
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
        const Il2CppType* argType = method->parameters[i];
        StackObject* argValue = localVarBase + argVarIndexBase[i];
        if (!argType->byref && metadata::MetadataUtil::IsValueTypeIgnoreByRef(argType))
        {
            invokeParams[i] = argValue;
        }
        else
        {
            invokeParams[i] = argValue->ptr;
        }
    }
    method->invoker_method(method->methodPointer, method, thisPtr, invokeParams, ret);
}

Managed2NativeCallMethod MethodBridge::GetManaged2NativeMethodPointer(const MethodInfo* method, bool forceStatic, bool isVirtual)
{
    // Non-virtual: invalid methodPointer → ReflectionInvoke (AOT generic not instantiated, etc.).
    // Virtual: CallVirt bakes m2n from the *declared* MethodInfo (often interface/abstract),
    // whose methodPointer is typically an unresolved stub — still look up by signature;
    // runtime CallVirt passes the resolved actualMethod.
    if (!isVirtual && !IsMethodPointerValid(method))
    {
        return Managed2NativeCallByReflectionInvoke;
    }
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(method, !forceStatic, sigName, sizeof(sigName) - 1);
    auto it = s_managed2natives.find(sigName);
    return it != s_managed2natives.end() ? it->second : Managed2NativeCallByReflectionInvoke;
}

Managed2NativeCallMethod MethodBridge::GetManaged2NativeMethodPointer(const metadata::ResolveStandAloneMethodSig& method)
{
    char sigName[kMaxSignatureNameLength];
    ComputeSignature(method.returnType, method.params, metadata::MetadataUtil::IsPrologHasThis(method.flags), sigName, sizeof(sigName) - 1);
    auto it = s_managed2natives.find(sigName);
    return it != s_managed2natives.end() ? it->second : Managed2NativeCallByReflectionInvoke;
}

uint16_t MethodBridge::GetManaged2NativeMethodBridgeId(const MethodInfo* method, bool forceStatic, bool isVirtual)
{
    Managed2NativeCallMethod m2n = GetManaged2NativeMethodPointer(method, forceStatic, isVirtual);
    auto it = s_managed2NativeMethodToBridgeId.find(m2n);
    IL2CPP_ASSERT(it != s_managed2NativeMethodToBridgeId.end());
    return it->second;
}

uint16_t MethodBridge::GetManaged2NativeMethodBridgeId(const metadata::ResolveStandAloneMethodSig& methodSig)
{
    Managed2NativeCallMethod m2n = GetManaged2NativeMethodPointer(methodSig);
    auto it = s_managed2NativeMethodToBridgeId.find(m2n);
    IL2CPP_ASSERT(it != s_managed2NativeMethodToBridgeId.end());
    return it->second;
}

Managed2NativeFunctionPointerCallMethod MethodBridge::GetManaged2NativeFunctionPointerMethodPointer(const MethodInfo* method,
                                                                                                    Il2CppCallConvention callConvention)
{
    char sigName[kMaxSignatureNameLength];
    sigName[0] = 'A' + callConvention;
    ComputeSignature(method, false, sigName + 1, sizeof(sigName) - 1);
    auto it = s_managed2nativeFunctionPointers.find(sigName);
    return it != s_managed2nativeFunctionPointers.end() ? it->second : NotSupportManaged2NativeFunctionMethod;
}

Managed2NativeFunctionPointerCallMethod MethodBridge::GetManaged2NativeFunctionPointerMethodPointer(const metadata::ResolveStandAloneMethodSig& method)
{
    int32_t callConvention = method.flags & 0x7;
    char sigName[kMaxSignatureNameLength];
    sigName[0] = 'A' + callConvention;
    ComputeSignature(method.returnType, method.params, metadata::MetadataUtil::IsPrologHasThis(method.flags), sigName + 1, sizeof(sigName) - 1);
    auto it = s_managed2nativeFunctionPointers.find(sigName);
    return it != s_managed2nativeFunctionPointers.end() ? it->second : NotSupportManaged2NativeFunctionMethod;
}

static void RaiseExecutionEngineExceptionMethodIsNotFound(const MethodInfo* method)
{
    if (method->klass)
        utils::ExceptionUtil::RaiseExecutionEngineException(il2cpp::vm::Method::GetFullName(method).c_str());
    else
        utils::ExceptionUtil::RaiseExecutionEngineException(il2cpp::vm::Method::GetNameWithGenericTypes(method).c_str());
}

static void InterpreterInvoke(Il2CppMethodPointer methodPointer, const MethodInfo* method, void* __this, void** __args, void* __ret)
{
    InterpMethodInfo* imi = FAST_REQUIRE_INTERP_METHOD_INFO(method);
    bool isInstanceMethod = metadata::MetadataUtil::IsInstanceMethod(method);
    StackObject* args = (StackObject*)alloca(sizeof(StackObject) * imi->GetArgStackObjectSize());
    if (isInstanceMethod)
    {
        if (metadata::MetadataUtil::IsClassValueType(method->klass))
        {
            __this = (Il2CppObject*)__this + (methodPointer != method->methodPointer);
        }
        args[0].ptr = __this;
    }

    MethodArgDesc* argDescs = imi->GetArgs() + isInstanceMethod;
    MethodBridge::ConvertInvokeArgs(args + isInstanceMethod, method, argDescs, __args);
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
        MethodBridge::SetupInterpreterImplementationForAotGeneratedMethod(curMethod);
        if (!MethodBridge::IsMethodPointerValid(curMethod))
        {
            utils::ExceptionUtil::RaiseAOTGenericMethodNotInstantiatedException(curMethod);
        }
        switch ((int)(method->parameters_count - curMethod->parameters_count))
        {
        case 0:
        {
            if (metadata::MetadataUtil::IsInstanceMethod(curMethod) && !curTarget)
            {
                il2cpp::vm::Exception::RaiseNullReferenceException();
            }
            curTarget += (metadata::MetadataUtil::IsClassValueType(curMethod->klass));
            curMethod->invoker_method(curMethod->methodPointer, curMethod, curTarget, __args, __ret);
            break;
        }
        case -1:
        {
            IL2CPP_ASSERT(!metadata::MetadataUtil::IsInstanceMethod(curMethod));
            // Allocate only for the first closed static target, then reuse for the invocation list.
            if (!newArgs)
                newArgs = (void**)alloca(sizeof(void*) * (size_t)curMethod->parameters_count);
            newArgs[0] = curTarget;
            for (int k = 0, endK = method->parameters_count; k < endK; k++)
            {
                newArgs[k + 1] = __args[k];
            }
            curMethod->invoker_method(curMethod->methodPointer, curMethod, nullptr, newArgs, __ret);
            break;
        }
        case 1:
        {
            IL2CPP_ASSERT(metadata::MetadataUtil::IsInstanceMethod(curMethod));
            curTarget = (Il2CppObject*)__args[0];
            if (!curTarget)
            {
                il2cpp::vm::Exception::RaiseNullReferenceException();
            }
            curMethod->invoker_method(curMethod->methodPointer, curMethod, curTarget, __args + 1, __ret);
            break;
        }
        default:
        {
            utils::ExceptionUtil::RaiseExecutionEngineException("bad delegate method");
            break;
        }
        }
    }
}

static void InterpreterDelegateBeginInvoke(Il2CppMethodPointer, const MethodInfo* method, void* instance, void** args, void* ret)
{
    if (!instance)
        il2cpp::vm::Exception::RaiseNullReferenceException();

    const int argCount = method->parameters_count - 2;
    IL2CPP_ASSERT(argCount >= 0);
    void** boxedArgs = static_cast<void**>(alloca(sizeof(void*) * argCount));
    for (int i = 0; i < argCount; ++i)
    {
        const Il2CppType* type = method->parameters[i];
        if (metadata::MetadataUtil::IsValueTypeIgnoreByRef(type))
            boxedArgs[i] = il2cpp::vm::Object::Box(il2cpp::vm::Class::FromIl2CppType(type), args[i]);
        else
            boxedArgs[i] = type->byref ? *static_cast<void**>(args[i]) : args[i];
    }
    auto* result = il2cpp::vm::ThreadPoolMs::DelegateBeginInvoke(static_cast<Il2CppDelegate*>(instance), boxedArgs,
        static_cast<Il2CppDelegate*>(args[argCount]), static_cast<Il2CppObject*>(args[argCount + 1]));
    if (ret)
        *static_cast<Il2CppAsyncResult**>(ret) = result;
}

Il2CppObject* MethodBridge::FinishDelegateEndInvoke(const MethodInfo* method, void** args)
{
    IL2CPP_ASSERT(method->parameters_count > 0);
    const int outArgCount = method->parameters_count - 1;
    auto* result = static_cast<Il2CppAsyncResult*>(args[outArgCount]);
    if (!result)
        il2cpp::vm::Exception::RaiseNullReferenceException();
    return il2cpp::vm::ThreadPoolMs::DelegateEndInvoke(result, outArgCount ? args : nullptr);
}

static void InterpreterDelegateEndInvoke(Il2CppMethodPointer, const MethodInfo* method, void*, void** args, void* ret)
{
    Il2CppObject* result = MethodBridge::FinishDelegateEndInvoke(method, args);
    if (!ret)
        return;
    if (!metadata::MetadataUtil::IsValueTypeIgnoreByRef(method->return_type))
    {
        *static_cast<Il2CppObject**>(ret) = result;
        return;
    }

    Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(method->return_type);
    if (il2cpp::vm::Class::IsNullable(klass))
        il2cpp::vm::Object::UnboxNullable(result, klass, ret);
    else
    {
#if HYBRIDCLR_UNITY_6000_7_X_OR_NEWER
        const void* value = il2cpp::vm::Object::GetRawData(result);
#else
        const void* value = il2cpp::vm::Object::Unbox(result);
#endif
        std::memcpy(ret, value, il2cpp::vm::Class::GetValueSize(klass, nullptr));
    }
}

static InvokerMethod GetInterpreterInvoker(const Il2CppClass* klass, const char* name)
{
    if (klass && metadata::MetadataUtil::IsChildTypeOfMulticastDelegate(klass))
    {
        if (std::strcmp(name, "Invoke") == 0)
            return InterpreterDelegateInvoke;
        if (std::strcmp(name, "BeginInvoke") == 0)
            return InterpreterDelegateBeginInvoke;
        if (std::strcmp(name, "EndInvoke") == 0)
            return InterpreterDelegateEndInvoke;
    }
    return InterpreterInvoke;
}

InvokerMethod MethodBridge::GetMethodInvoker(Il2CppMetadataMethodDefinitionHandle methodHandle)
{
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef, methodHandle);
    Il2CppClass* klass = interop::Il2CppApi::GetTypeInfoFromTypeDefinitionIndex(methodDef->declaringType);
    return GetInterpreterInvoker(klass, interop::Il2CppApi::GetCStringFromIndex(methodDef->nameIndex));
}

InvokerMethod MethodBridge::GetMethodInvoker(const MethodInfo* method)
{
    return GetInterpreterInvoker(method->klass, method->name);
}

void MethodBridge::SetupInterpreterImplementationForAotGeneratedMethodImpl(MethodInfo* method)
{
    //method->hasTryImplementedByInterp = 1;
    if (!method->is_inflated || !metadata::MetadataUtil::CanAotGenericImplementAsInterpreterMethod(method))
    {
        if (method->methodPointer == nullptr)
        {
            method->methodPointer = interop::Il2CppApi::GetAnUnresolvedCallStubWasNotFoundValueType();
        }
        if (method->virtualMethodPointer == nullptr)
        {
            method->virtualMethodPointer = interop::Il2CppApi::GetAnUnresolvedCallStubWasNotFound();
        }
        if (method->invoker_method == nullptr)
        {
            method->invoker_method = interop::Il2CppApi::GetMissingMethodInvoker();
        }
        return;
    }

    if (!interop::HybridClrApi::IsValidMethodPointer(method->methodPointer))
    {
        method->methodPointer = interop::HybridClrApi::GetAot2InterpreterMethodPointer(method, false);
        //method->isVirtualMethodPointerImplementedByInterp = 1;
    }
    if (!interop::HybridClrApi::IsValidVirtualMethodPointer(method->virtualMethodPointer))
    {
        method->virtualMethodPointer = interop::HybridClrApi::GetAot2InterpreterMethodPointer(method, interop::HybridClrApi::HasAdjustorThunk(method));
        //method->isVirtualMethodPointerImplementedByInterp = 1;
    }
    if (!interop::HybridClrApi::IsValidMethodInvoker(method->invoker_method))
    {
        method->invoker_method = GetMethodInvoker(method);
    }
}

} // namespace interp
} // namespace hybridclr
