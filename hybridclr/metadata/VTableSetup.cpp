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

#include "VTableSetup.h"

#include <algorithm>

#include "hybridclr/metadata/InterpreterImage.h"
#include "il2cpp-api-types.h"
#include "vm/GlobalMetadata.h"
#include "metadata/GenericMetadata.h"
#include "vm/GlobalMetadataFileInternals.h"

#include "../utils/ExceptionUtil.h"
#include "MetadataUtil.h"
#include "../interop/MetadataCompat.h"

namespace hybridclr
{
namespace metadata
{
const Il2CppType* TryInflateIfNeed(const Il2CppType* containerType, const Il2CppType* genericType, const Il2CppType* selfType)
{
    if (selfType->type == IL2CPP_TYPE_CLASS || selfType->type == IL2CPP_TYPE_VALUETYPE)
    {
        if (genericType->data.typeHandle == selfType->data.typeHandle)
        {
            return containerType;
        }
    }
    return MetadataUtil::TryInflateIfNeed(containerType, selfType);
}

VTableSetUp* VTableSetUp::InflateVts(Il2CppType2TypeDeclaringTreeMap& cache, VTableSetUp* genericType, const Il2CppType* type)
{
    IL2CPP_ASSERT(genericType->_type->data.typeHandle == type->data.generic_class->type->data.typeHandle);
    VTableSetUp* tdt = new (HYBRIDCLR_MALLOC_ZERO(sizeof(VTableSetUp))) VTableSetUp();
    tdt->_type = type;
    tdt->_typeDef = genericType->_typeDef;
    tdt->_parent = genericType->_parent ? BuildByType(cache, MetadataUtil::TryInflateIfNeed(type, genericType->_parent->_type)) : nullptr;
    tdt->_name = genericType->_name;

    for (VTableSetUp* gintf : genericType->_interfaces)
    {
        const Il2CppType* intType = MetadataUtil::TryInflateIfNeed(type, gintf->_type);
        VTableSetUp* intf = BuildByType(cache, intType);
        tdt->_interfaces.push_back(intf);
    }

    for (GenericClassMethod& gcm : genericType->_virtualMethods)
    {
        tdt->_virtualMethods.push_back({TryInflateIfNeed(type, genericType->_type, gcm.type), gcm.method, gcm.name});
    }

    for (RawInterfaceOffsetInfo& roi : genericType->_interfaceOffsetInfos)
    {
        const Il2CppType* intType = TryInflateIfNeed(type, genericType->_type, roi.type);
        VTableSetUp* intf = BuildByType(cache, intType);
        tdt->_interfaceOffsetInfos.push_back({intType, intf, roi.offset});
    }

    for (VirtualMethodImpl& vmi : genericType->_methodImpls)
    {
        const Il2CppType* declaringType = vmi.type ? TryInflateIfNeed(type, genericType->_type, vmi.type) : nullptr;
        tdt->_methodImpls.push_back({vmi.method, declaringType, vmi.slot /*, vmi.name*/});
    }

    return tdt;
}

VTableSetUp* VTableSetUp::BuildByType(Il2CppType2TypeDeclaringTreeMap& cache, const Il2CppType* type)
{
    auto it = cache.find(type);
    if (it != cache.end())
    {
        return it->second;
    }
    if (type->type == IL2CPP_TYPE_GENERICINST)
    {
        const Il2CppType* genericType = type->data.generic_class->type;
        IL2CPP_ASSERT(genericType);
        VTableSetUp* gdt = BuildByType(cache, genericType);
        VTableSetUp* gidt = InflateVts(cache, gdt, type);
        return cache[type] = gidt;
    }
    VTableSetUp* tdt = new (HYBRIDCLR_MALLOC_ZERO(sizeof(VTableSetUp))) VTableSetUp();
    Il2CppMetadataTypeHandle typeHandle = MetadataUtil::GetUnderlyingTypeHandle(type);
    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
    const char* ns = interop::Il2CppApi::GetCStringFromIndex(typeDef->namespaceIndex);
    const char* name = interop::Il2CppApi::GetCStringFromIndex(typeDef->nameIndex);
    const Il2CppType* parentType = nullptr;
    if (typeDef->parentIndex != kInvalidIndex)
    {
        parentType = MetadataUtil::GetParentIl2CppTypeFromTypeHandle(typeHandle);
    }
    tdt->_type = type;
    tdt->_typeHandle = typeHandle;
    tdt->_typeDef = *typeDef;
    tdt->_parent = parentType ? BuildByType(cache, parentType) : nullptr;
    tdt->_name = name;

    for (uint32_t i = 0; i < typeDef->interfaces_count; i++)
    {
        const Il2CppType* intType = interop::Il2CppApi::GetInterfaceFromOffset(typeHandle, i);
        VTableSetUp* intf = BuildByType(cache, intType);
        tdt->_interfaces.push_back(intf);
    }

    for (uint32_t i = 0; i < typeDef->method_count; i++)
    {
        Il2CppMetadataMethodDefinitionHandle methodHandle = interop::Il2CppApi::GetMethodHandleFromIndex(typeDef->methodStart + i);
        HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef, methodHandle);
        const char* methodName = interop::Il2CppApi::GetCStringFromIndex(methodDef->nameIndex);
        if (MetadataUtil::IsVirtualMethod(methodDef->flags))
        {
            tdt->_virtualMethods.push_back({type, methodHandle, methodName});
        }
    }
    if (MetadataUtil::IsInterface(typeDef->flags))
    {
        tdt->ComputeInterfaceVtables(cache);
    }
    else
    {
        tdt->ComputeVtables(cache);
    }
    cache[type] = tdt;
    return tdt;
}

inline bool IsOverrideMethod(const GenericClassMethod& m1, const GenericClassMethod& m2)
{
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef1, m1.method);
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef2, m2.method);
    return MemberResolve::IsOverrideMethod(m1.type, *methodDef1, m2.type, *methodDef2);
}

uint16_t FindLastSameMethod(std::vector<GenericClassMethod>& methods, uint32_t maxIdx, const GenericClassMethod& find, bool notSealed)
{
    for (uint32_t i = std::min(maxIdx, (uint32_t)methods.size()); i > 0; i--)
    {
        uint32_t idx = i - 1;
        if (methods[idx].method == nullptr)
        {
            continue;
        }
        if (IsOverrideMethod(methods[idx], find))
        {
            return idx;
        }
    }
    return kInvalidIl2CppMethodSlot;
}

bool containeTdt(const std::vector<VTableSetUp*>& trees, VTableSetUp* findTree)
{
    for (VTableSetUp* add : trees)
    {
        if (il2cpp::metadata::Il2CppTypeEqualityComparer::AreEqual(add->GetType(), findTree->GetType()))
        {
            return true;
        }
    }
    return false;
}

bool FindType(const std::vector<RawInterfaceOffsetInfo>& interfaceOffsetInfos, const Il2CppType* type, uint16_t& resultIdx)
{
    uint16_t idx = 0;
    for (auto& ioi : interfaceOffsetInfos)
    {
        if (il2cpp::metadata::Il2CppTypeEqualityComparer::AreEqual(type, ioi.type))
        {
            resultIdx = idx;
            return true;
        }
        ++idx;
    }
    resultIdx = (uint16_t)-1;
    return false;
}

void VTableSetUp::ComputeInterfaceVtables(Il2CppType2TypeDeclaringTreeMap& cache)
{
    IL2CPP_ASSERT(MetadataUtil::IsInterface(_typeDef.flags));

    if (IsInterType())
    {
        uint16_t slotIdx = 0;
        for (auto& vm : _virtualMethods)
        {
#if IL2CPP_DEBUG
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef, vm.method);
            IL2CPP_ASSERT(methodDef->slot == slotIdx);
#endif
            slotIdx++;
        }
    }
}

void VTableSetUp::ComputeVtables(Il2CppType2TypeDeclaringTreeMap& cache)
{
    if (IsInterType())
    {
        ComputeInterpTypeVtables(cache);
    }
    else
    {
        ComputAotTypeVtables(cache);
    }

    uint16_t idx = 0;
    for (auto& vmi : _methodImpls)
    {
        IL2CPP_ASSERT(vmi.slot == idx);
        ++idx;
    }
}

// FIXME: This function is not correct.
const Il2CppType* VTableSetUp::FindImplType(const MethodInfo* methodInfo)
{
    const Il2CppType* declaringType = &methodInfo->klass->byval_arg;
    for (VTableSetUp* cur = this; cur; cur = cur->_parent)
    {
        if (il2cpp::metadata::Il2CppTypeEqualityComparer::AreEqual(declaringType, cur->_type))
        {
            return cur->_type;
        }
        for (VTableSetUp* itf : cur->_interfaces)
        {
            if (il2cpp::metadata::Il2CppTypeEqualityComparer::AreEqual(declaringType, itf->_type))
            {
                return itf->_type;
            }
        }
    }

    Il2CppClass* declaringClass = methodInfo->klass;
    TEMP_FORMAT(errMsg, "VTableSetUp::FindImplType can't find impl type for method:%s.%s::%s",
                declaringClass->name, declaringClass->namespaze, methodInfo->name);
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetMissingMethodException(errMsg));
    return nullptr;
}

const VTableSetUp* VTableSetUp::FindAncestorTypeTree(const Il2CppType* implType)
{
    for (VTableSetUp* cur = this; cur; cur = cur->_parent)
    {
        if (il2cpp::metadata::Il2CppTypeEqualityComparer::AreEqual(cur->_type, implType))
        {
            return cur;
        }
    }
    return nullptr;
}

static void RaiseParentOverridedMethodNotFindException(const Il2CppType* type, const char* methodName)
{
    if (!type)
    {
        il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetTypeLoadException("type not exists"));
    }

    Il2CppMetadataTypeHandle typeHandle = MetadataUtil::GetUnderlyingTypeHandle(type);
    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);

    TEMP_FORMAT(errMsg, "VTableSetUp fail. virtual method: %s::%s::%s can't be find in declaring type or parent. It may be stripped by il2cpp",
                interop::Il2CppApi::GetCStringFromIndex(typeDef->namespaceIndex), interop::Il2CppApi::GetCStringFromIndex(typeDef->nameIndex), methodName);
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetMissingMethodException(errMsg));
}

const GenericClassMethod* VTableSetUp::FindImplMethod(const Il2CppType* containerType, Il2CppMetadataMethodDefinitionHandle methodHandle)
{
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef, methodHandle);
    for (VTableSetUp* curTdt = this; curTdt; curTdt = curTdt->_parent)
    {
        for (int idx = (int)curTdt->_virtualMethods.size() - 1; idx >= 0; idx--)
        {
            GenericClassMethod& pvm = curTdt->_virtualMethods[idx];
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(pvmMethodDef, pvm.method);
            if (MemberResolve::IsOverrideMethod(containerType, *methodDef, pvm.type, *pvmMethodDef))
            {
                return &pvm;
            }
        }
    }
    return nullptr;
}

const GenericClassMethod* VTableSetUp::FindPublicImplMethodForInterface(const Il2CppType* containerType, Il2CppMetadataMethodDefinitionHandle methodHandle,
                                                                        bool searchHierarchy)
{
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(methodDef, methodHandle);
    for (VTableSetUp* curTdt = this; curTdt; curTdt = searchHierarchy ? curTdt->_parent : nullptr)
    {
        for (int idx = (int)curTdt->_virtualMethods.size() - 1; idx >= 0; idx--)
        {
            GenericClassMethod& pvm = curTdt->_virtualMethods[idx];
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(pvmMethodDef, pvm.method);
            if (!MetadataUtil::IsPublicMethod(pvmMethodDef->flags))
            {
                continue;
            }
            if (MemberResolve::IsOverrideMethod(containerType, *methodDef, pvm.type, *pvmMethodDef))
            {
                return &pvm;
            }
        }
    }
    return nullptr;
}

void VTableSetUp::ComputAotTypeVtables(Il2CppType2TypeDeclaringTreeMap& cache)
{
    for (uint16_t i = 0; i < _typeDef.interface_offsets_count; i++)
    {
        Il2CppInterfaceOffsetInfo ioi = interop::Il2CppApi::GetInterfaceOffsetInfo(_typeHandle, i);
        _interfaceOffsetInfos.push_back({ioi.interfaceType, BuildByType(cache, ioi.interfaceType), (uint16_t)ioi.offset});
    }

    int nullVtableSlotCount = 0;
    for (uint16_t i = 0; i < _typeDef.vtable_count; i++)
    {
        const MethodInfo* methodInfo = interop::Il2CppApi::GetMethodInfoFromVTableSlot(_typeHandle, i);
        // Il2CppMetadataMethodDefinitionHandle overideMethodHandle = interop::Il2CppApi::GetMethodHandleFromVTableSlot(_typeHandle, i);
        if (methodInfo == nullptr)
        {
            if (_parent && i < _parent->_typeDef.vtable_count)
            {
                IL2CPP_ASSERT(_parent->_methodImpls[i].method);
                _methodImpls.push_back(_parent->_methodImpls[i]);
            }
            else
            {
                _methodImpls.push_back({nullptr, nullptr, i /*, nullptr*/});
                ++nullVtableSlotCount;
            }
            continue;
        }
        const Il2CppType* implType = FindImplType(methodInfo);
        Il2CppMetadataMethodDefinitionHandle overideMethodHandle = MetadataUtil::GetMethodDefinitionHandle(methodInfo);

        // HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(overideMethodDef, overideMethodHandle);
        // const char* methodName = interop::Il2CppApi::GetCStringFromIndex(overideMethodDef.nameIndex);
        uint16_t slot = i;
        _methodImpls.push_back({overideMethodHandle, implType, slot /*, methodName*/});
    }

    // il2cpp set vtable slot to nullptr if method is abstract, so we fill correct type and method
    if (nullVtableSlotCount > 0)
    {
        for (GenericClassMethod& gcm : _virtualMethods)
        {
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(gcmMethodDef, gcm.method);
            IL2CPP_ASSERT(gcmMethodDef->slot != kInvalidIl2CppMethodSlot);
            VirtualMethodImpl& vmi = _methodImpls[gcmMethodDef->slot];
            if (vmi.method == nullptr)
            {
                vmi.type = _type;
                vmi.method = gcm.method;
                // vmi.name = gcm.name;
                --nullVtableSlotCount;
            }
        }
        for (VTableSetUp* interf : _interfaces)
        {
            bool findInterf = false;
            for (RawInterfaceOffsetInfo& rioi : _interfaceOffsetInfos)
            {
                if (MetadataUtil::IsTypeEqual(interf->_type, rioi.type))
                {
                    for (size_t i = 0; i < interf->_virtualMethods.size(); i++)
                    {
                        VirtualMethodImpl& vmi = _methodImpls[rioi.offset + i];
                        if (vmi.method == nullptr)
                        {
                            GenericClassMethod& igcm = interf->_virtualMethods[i];
                            const GenericClassMethod* implVirtualMethod = FindImplMethod(interf->_type, igcm.method);
                            IL2CPP_ASSERT(implVirtualMethod);
                            // vmi.name = igcm.name;
                            vmi.type = implVirtualMethod->type;
                            vmi.method = implVirtualMethod->method;
                            --nullVtableSlotCount;
                        }
                    }
                    findInterf = true;
                    break;
                }
            }
            IL2CPP_ASSERT(findInterf);
        }
        IL2CPP_ASSERT(nullVtableSlotCount == 0);
    }

    IL2CPP_ASSERT(_typeDef.vtable_count == (uint16_t)_methodImpls.size());
}

void VTableSetUp::ApplyOverrideMethod(const GenericClassMethod* overrideParentMethod, Il2CppMetadataMethodDefinitionHandle overrideMethodHandle,
                                      uint16_t checkOverrideMaxIdx)
{
    IL2CPP_ASSERT(overrideParentMethod);
    if (overrideParentMethod)
    {
        HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(overrideParentMethodDef, overrideParentMethod->method);
        IL2CPP_ASSERT(overrideParentMethodDef->slot != kInvalidIl2CppMethodSlot);
        // const_cast<Il2CppMethodDefinition*>(vm.method)->slot = overrideParentMethod->method->slot;
        uint16_t slotIdx = overrideParentMethodDef->slot;
        Il2CppMetadataMethodDefinitionHandle overrideAncestorMethodHandle = _parent->_methodImpls[slotIdx].method;
        IL2CPP_ASSERT(overrideAncestorMethodHandle);

        VirtualMethodImpl& curImpl = _methodImpls[slotIdx];
        curImpl.type = _type;
        curImpl.method = overrideMethodHandle;
        // search hierarchy methods, find match method.

        // check override parent virtual methods and
        for (uint16_t idx = 0; idx < checkOverrideMaxIdx; idx++)
        {
            VirtualMethodImpl& vmi = _methodImpls[idx];
            if (vmi.method == overrideAncestorMethodHandle)
            {
                vmi.type = _type;
                vmi.method = overrideMethodHandle;
            }
        }
    }
}

uint16_t VTableSetUp::FindDefaultOverrideExplicitInterfaceSlot(GenericClassMethod& gcm, const Uin16Set& explicitImplSlots,
                                                               const std::vector<uint16_t>& implInterfaceOffsetIdxs)
{
    uint16_t slot = kInvalidIl2CppMethodSlot;
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(gcmMethodDef, gcm.method);
    for (uint16_t interfaceIdx : implInterfaceOffsetIdxs)
    {
        RawInterfaceOffsetInfo& rioi = _interfaceOffsetInfos[interfaceIdx];
        for (uint16_t idx = rioi.offset, end = rioi.offset + (uint16_t)rioi.tree->_virtualMethods.size(); idx < end; idx++)
        {
            if (explicitImplSlots.find(idx) != explicitImplSlots.end())
            {
                continue;
            }
            VirtualMethodImpl& vmi = _methodImpls[idx];
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(vmiMethodDef, vmi.method);
            if (MemberResolve::IsOverrideMethod(_type, *gcmMethodDef, vmi.type, *vmiMethodDef))
            {
                // IL2CPP_ASSERT(impl.body.methodDef->slot == kInvalidIl2CppMethodSlot);
                vmi.type = _type;
                vmi.method = gcm.method;
                slot = idx;
            }
        }
    }
    return slot;
}

uint16_t VTableSetUp::FindExplicitOverrideInterfaceSlot(GenericClassMethod& gcm, const Int32ToUin16Map& explicitImplSlots)
{
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(gcmMethodDef, gcm.method);
    auto it = explicitImplSlots.find(gcmMethodDef->token);
    return it != explicitImplSlots.end() ? it->second : kInvalidIl2CppMethodSlot;
}

void VTableSetUp::InitInterfaceVTable(uint16_t& curOffset, std::vector<uint16_t>& implInterfaceOffsetIdxs)
{
    for (VTableSetUp* intTree : _interfaces)
    {
        const Il2CppType* intType = intTree->_type;
        uint16_t overrideIntIdx;
        if (!FindType(_parent->_interfaceOffsetInfos, intType, overrideIntIdx))
        {
            implInterfaceOffsetIdxs.push_back((uint16_t)_interfaceOffsetInfos.size());
            _interfaceOffsetInfos.push_back({intType, intTree, curOffset});
            // curOffset += (uint32_t)intTree->_virtualMethods.size();
            for (auto& vm : intTree->_virtualMethods)
            {
                _methodImpls.push_back({vm.method, intType, curOffset++ /*, vm.name*/});
            }
        }
        else
        {
            implInterfaceOffsetIdxs.push_back(overrideIntIdx);
        }
    }
}

static bool IsExpliciteMethodNameMatch(const char* implMethodName, const Il2CppType* targetDeclaringType, const char* targetMethodName)
{
    // end with .<methodName>
    std::string fullName;
    Il2CppMetadataTypeHandle typeHandle = MetadataUtil::GetUnderlyingTypeHandle(targetDeclaringType);
    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
    if (typeDef->namespaceIndex != kStringLiteralIndexInvalid)
    {
        fullName = interop::Il2CppApi::GetCStringFromIndex(typeDef->namespaceIndex);
        fullName += ".";
    }
    const char* typeName = interop::Il2CppApi::GetCStringFromIndex(typeDef->nameIndex);
    const char* genericQualifier = strchr(typeName, '`');
    if (genericQualifier)
    {
        fullName.append(typeName, genericQualifier);
    }
    else
    {
        fullName += typeName;
    }

    if (!std::strstr(implMethodName, fullName.c_str()))
    {
        return false;
    }

    size_t len1 = std::strlen(implMethodName);
    size_t len2 = std::strlen(targetMethodName);
    if (len1 < len2 + 1)
    {
        return false;
    }
    if (implMethodName[len1 - len2 - 1] != '.')
    {
        return false;
    }
    return strcmp(implMethodName + len1 - len2, targetMethodName) == 0;
}

void VTableSetUp::ApplyAOTInterfaceExplicitOverride(const std::vector<uint16_t>& implInterfaceOffsetIdxs, Int32ToUin16Map& explicitImplToken2Slots,
                                                    const Il2CppType* intfType, const Il2CppType* implType,
                                                    Il2CppMetadataMethodDefinitionHandle implMethodHandle)
{
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(implMethodDef, implMethodHandle);
    const char* name1 = interop::Il2CppApi::GetCStringFromIndex(implMethodDef->nameIndex);
    for (uint16_t interfaceIdx : implInterfaceOffsetIdxs)
    {
        RawInterfaceOffsetInfo& rioi = _interfaceOffsetInfos[interfaceIdx];
        if (!il2cpp::metadata::Il2CppTypeEqualityComparer::AreEqual(rioi.type, intfType))
        {
            continue;
        }

        for (uint16_t idx = 0, end = (uint16_t)rioi.tree->_virtualMethods.size(); idx < end; idx++)
        {
            GenericClassMethod& rvm = rioi.tree->_virtualMethods[idx];
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(rvmMethodDef, rvm.method);
            const char* name2 = interop::Il2CppApi::GetCStringFromIndex(rvmMethodDef->nameIndex);
            if (!IsExpliciteMethodNameMatch(name1, intfType, name2))
            {
                continue;
            }
            if (MemberResolve::IsOverrideMethodIgnoreName(implType, *implMethodDef, rvm.type, *rvmMethodDef))
            {
                uint16_t slot = (uint16_t)(idx + rioi.offset);
                VirtualMethodImpl& ivmi = _methodImpls[slot];
                _explicitImplSlots.insert(slot);
                explicitImplToken2Slots.insert({implMethodDef->token, slot});
                ivmi.type = implType;
                ivmi.method = implMethodHandle;
                // ivmi.name = name1;
                return;
            }
        }
    }
}

void VTableSetUp::ApplyExplicitOverride(const std::vector<uint16_t>& implInterfaceOffsetIdxs, Int32ToUin16Map& explicitImplToken2Slots,
                                        const Il2CppType* declaringType, Il2CppMetadataMethodDefinitionHandle decalringMethodHandle, const Il2CppType* implType,
                                        Il2CppMetadataMethodDefinitionHandle implMethodHandle)
{
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(decalringMethodDef, decalringMethodHandle);
    const char* name1 = interop::Il2CppApi::GetCStringFromIndex(decalringMethodDef->nameIndex);
    HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(implMethodDef, implMethodHandle);
    for (uint16_t interfaceIdx : implInterfaceOffsetIdxs)
    {
        RawInterfaceOffsetInfo& rioi = _interfaceOffsetInfos[interfaceIdx];
        if (!il2cpp::metadata::Il2CppTypeEqualityComparer::AreEqual(rioi.type, declaringType))
        {
            continue;
        }

        for (uint16_t idx = 0, end = (uint16_t)rioi.tree->_virtualMethods.size(); idx < end; idx++)
        {
            GenericClassMethod& rvm = rioi.tree->_virtualMethods[idx];
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(rvmMethodDef, rvm.method);
            const char* name2 = interop::Il2CppApi::GetCStringFromIndex(rvmMethodDef->nameIndex);
            if (std::strcmp(name1, name2))
            {
                continue;
            }
            if (MemberResolve::IsOverrideMethodIgnoreName(declaringType, *decalringMethodDef, rvm.type, *rvmMethodDef))
            {
                uint16_t slot = (uint16_t)(idx + rioi.offset);
                VirtualMethodImpl& ivmi = _methodImpls[slot];
                _explicitImplSlots.insert(slot);
                explicitImplToken2Slots.insert({implMethodDef->token, slot});
                ivmi.type = implType;
                ivmi.method = implMethodHandle;
                // ivmi.name = interop::Il2CppApi::GetCStringFromIndex(implMethod->nameIndex);
                return;
            }
        }
    }
    const VTableSetUp* containerTs = FindAncestorTypeTree(declaringType);
    if (containerTs)
    {
        for (int idx = (int)containerTs->_virtualMethods.size() - 1; idx >= 0; idx--)
        {
            const GenericClassMethod& rvm = containerTs->_virtualMethods[idx];
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(rvmMethodDef, rvm.method);
            const char* name2 = interop::Il2CppApi::GetCStringFromIndex(rvmMethodDef->nameIndex);
            if (std::strcmp(name1, name2) != 0)
            {
                continue;
            }
            if (MemberResolve::IsOverrideMethodIgnoreName(declaringType, *decalringMethodDef, rvm.type, *rvmMethodDef))
            {
                VirtualMethodImpl& ivmi = _methodImpls[rvmMethodDef->slot];
                _explicitImplSlots.insert(rvmMethodDef->slot);
                explicitImplToken2Slots.insert({implMethodDef->token, rvmMethodDef->slot});
                ivmi.type = implType;
                ivmi.method = implMethodHandle;
                // ivmi.name = interop::Il2CppApi::GetCStringFromIndex(implMethod->nameIndex);
                return;
            }
        }
    }
    Il2CppMetadataTypeHandle typeHandle = MetadataUtil::GetUnderlyingTypeHandle(declaringType);
    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);

    TEMP_FORMAT(errMsg, "VTableSetUp fail. explicit implemented method: %s::%s::%s can't be find in parent or any interface.",
                interop::Il2CppApi::GetCStringFromIndex(typeDef->namespaceIndex), interop::Il2CppApi::GetCStringFromIndex(typeDef->nameIndex), name1);
    il2cpp::vm::Exception::Raise(il2cpp::vm::Exception::GetExecutionEngineException(errMsg));
}

void VTableSetUp::ApplyTypeExplicitImpls(const Il2CppType* type, const VTableSetUp* tree, const std::vector<uint16_t>& implInterfaceOffsetIdxs,
                                         Int32ToUin16Map& explicitImplToken2Slots)
{
    Il2CppMetadataTypeHandle typeHandle = MetadataUtil::GetUnderlyingTypeHandle(type);
    HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, typeHandle);
    if (MetadataUtil::IsInterpreterType(typeDef))
    {
        const il2cpp::utils::dynamic_array<MethodImpl> explicitImpls = InterpreterImage::GetImage(typeHandle)->GetTypeMethodImplByTypeDefinition(typeHandle);
        if (type->type != IL2CPP_TYPE_GENERICINST)
        {
            for (const MethodImpl& mi : explicitImpls)
            {
                ApplyExplicitOverride(implInterfaceOffsetIdxs, explicitImplToken2Slots, mi.declaration.containerType, mi.declaration.methodHandle,
                                      mi.body.containerType, mi.body.methodHandle);
            }
        }
        else
        {
            const Il2CppGenericClass* genericClass = type->data.generic_class;
            Il2CppGenericContext gc = { MetadataUtil::GetGenericClassInst(genericClass), nullptr };
            for (const MethodImpl& mi : explicitImpls)
            {
                const Il2CppType* containerType =
                    il2cpp::metadata::GenericMetadata::InflateIfNeeded(mi.declaration.containerType, &gc, true);
                const Il2CppType* implType = TryInflateIfNeed(type, type->data.generic_class->type, mi.body.containerType);
                ApplyExplicitOverride(implInterfaceOffsetIdxs, explicitImplToken2Slots, containerType, mi.declaration.methodHandle, implType,
                                      mi.body.methodHandle);
            }
        }
    }
    else if (MetadataUtil::IsInterface(typeDef->flags))
    {
        // we only need process explicit impls in interface.
        // il2cpp doesn't provider any ways to get explicit impls in class.
        // so we can only try to find explicit impls by name matching.
        for (const GenericClassMethod& gcm : tree->_virtualMethods)
        {
            // only try to find explicit impls in private methods
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(gcmMethodDef, gcm.method);
            uint32_t flags = gcmMethodDef->flags;
            if (!MetadataUtil::IsPrivateMethod(flags) || MetadataUtil::IsAbstractMethod(flags))
            {
                continue;
            }
            for (VTableSetUp* subIntf : tree->_interfaces)
            {
                ApplyAOTInterfaceExplicitOverride(implInterfaceOffsetIdxs, explicitImplToken2Slots, subIntf->_type, tree->_type, gcm.method);
            }
        }
    }
}

void VTableSetUp::ComputeExplicitImpls(const std::vector<uint16_t>& implInterfaceOffsetIdxs, Int32ToUin16Map& explicitImplToken2Slots)
{
    ApplyTypeExplicitImpls(_type, this, implInterfaceOffsetIdxs, explicitImplToken2Slots);

    for (uint16_t interfaceIdx : implInterfaceOffsetIdxs)
    {
        RawInterfaceOffsetInfo& rioi = _interfaceOffsetInfos[interfaceIdx];
        ApplyTypeExplicitImpls(rioi.type, rioi.tree, implInterfaceOffsetIdxs, explicitImplToken2Slots);
    }
}

void VTableSetUp::ComputeOverrideParentVirtualMethod(uint16_t& curOffset, const std::vector<uint16_t>& implInterfaceOffsetIdxs,
                                                     Int32ToUin16Map& explicitImplToken2Slots)
{
    const uint16_t startOffset = curOffset;
    // override parent virtual methods and interfaces
    for (auto& vm : _virtualMethods)
    {
        IL2CPP_ASSERT(vm.type == _type);
        Il2CppMethodDefinition& vmMethodDef = *const_cast<Il2CppMethodDefinition*>(interop::MetadataCompat::GetInterpreterMethodDefinitionFromMethodHandle(vm.method));
        uint16_t mflags = vmMethodDef.flags;
        if (MetadataUtil::IsNewSlot(mflags))
        {
            uint16_t overrideSlotIdx = kInvalidIl2CppMethodSlot;
            if (MetadataUtil::IsSealed(mflags))
            {
                overrideSlotIdx = FindExplicitOverrideInterfaceSlot(vm, explicitImplToken2Slots);
                if (overrideSlotIdx == kInvalidIl2CppMethodSlot && MetadataUtil::IsPublicMethod(mflags))
                {
                    overrideSlotIdx = FindDefaultOverrideExplicitInterfaceSlot(vm, _explicitImplSlots, implInterfaceOffsetIdxs);
                }
            }
            if (overrideSlotIdx != kInvalidIl2CppMethodSlot)
            {
                vmMethodDef.slot = overrideSlotIdx;
            }
            else
            {
                _methodImpls.push_back({vm.method, _type, curOffset /*, vm.name*/});
                IL2CPP_ASSERT(vmMethodDef.slot == kInvalidIl2CppMethodSlot || vmMethodDef.slot == curOffset);
                vmMethodDef.slot = curOffset;
                ++curOffset;
            }
        }
        else
        {
            // It's impossible to define private virtual method in c#，but it's possible in cli.
            // so sometime can't find override in parent
            const GenericClassMethod* overrideParentMethod = _parent->FindImplMethod(_type, vm.method);
            if (overrideParentMethod)
            {
                HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(overrideParentMethodDef, overrideParentMethod->method);
                IL2CPP_ASSERT(overrideParentMethodDef->slot != kInvalidIl2CppMethodSlot);
                vmMethodDef.slot = overrideParentMethodDef->slot;
                ApplyOverrideMethod(overrideParentMethod, vm.method, startOffset);
            }
            else
            {
                IL2CPP_ASSERT(metadata::MetadataUtil::IsPrivateMethod(mflags));
                _methodImpls.push_back({vm.method, _type, curOffset /*, vm.name*/});
                IL2CPP_ASSERT(vmMethodDef.slot == kInvalidIl2CppMethodSlot || vmMethodDef.slot == curOffset);
                vmMethodDef.slot = curOffset;
                ++curOffset;
            }
        }
    }
}

void VTableSetUp::ComputeInterfaceOverrideByParentVirtualMethod(const std::vector<uint16_t>& implInterfaceOffsetIdxs)
{
    for (uint16_t interfaceIdx : implInterfaceOffsetIdxs)
    {
        RawInterfaceOffsetInfo& rioi = _interfaceOffsetInfos[interfaceIdx];
        const Il2CppType* declContainerType = rioi.type;
        auto& interfaceVirtualMethods = rioi.tree->_virtualMethods;
        for (uint16_t idx = 0, end = (uint16_t)interfaceVirtualMethods.size(); idx < end; idx++)
        {
            uint16_t slotIdx = (uint16_t)(rioi.offset + idx);
            if (isExplicitImplInterfaceSlot(slotIdx))
            {
                continue;
            }
            // check interface method is override by self virtual method
            VirtualMethodImpl& vmi = _methodImpls[slotIdx];
            Il2CppMetadataMethodDefinitionHandle declMethodHandle = interfaceVirtualMethods[idx].method;
            HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(declMethodDef, declMethodHandle);
            // find implement method in self virtual methods
            const GenericClassMethod* implMethod = FindPublicImplMethodForInterface(declContainerType, declMethodHandle, false);
            if (implMethod)
            {
                // the implementation of interface method override in mono and il2cpp is different with coreclr.
                // in coreclr, virtual methods override explicit interface method.
                // in mono and il2cpp, only new-slot virtual methods override explicit interface method
#if !HYBRIDCLR_USE_CORECLR_OVERRIDE_EXPLICIT_IMPL
                bool isExplicitImplInParent = _parent && _parent->isExplicitImplInterfaceSlotHierarchy(slotIdx);
                HYBRIDCLR_DECODE_METHOD_DEFINITION_FROM_HANDLE(implMethodDef, implMethod->method);
                if (!isExplicitImplInParent || MetadataUtil::IsNewSlot(implMethodDef->flags))
#endif
                {
                    vmi.type = implMethod->type;
                    vmi.method = implMethod->method;
                    continue;
                }
            }
            // if not found and has implement in parent, then use parent implement method
            if (vmi.method && vmi.type != declContainerType)
            {
                continue;
            }
            if (_parent)
            {
                implMethod = _parent->FindPublicImplMethodForInterface(declContainerType, declMethodHandle, true);
            }
            // try find implement method in parent virtual methods
            if (!implMethod)
            {
                if (!MetadataUtil::IsAbstractMethod(declMethodDef->flags))
                {
                    // if interface method is not abstract, then we can use default implement method in interface
                    vmi.type = declContainerType;
                    vmi.method = declMethodHandle;
                    continue;
                }
                RaiseParentOverridedMethodNotFindException(this->_type, interop::Il2CppApi::GetCStringFromIndex(declMethodDef->nameIndex));
            }
            vmi.type = implMethod->type;
            vmi.method = implMethod->method;
        }
    }
}

void VTableSetUp::ComputeInterpTypeVtables(Il2CppType2TypeDeclaringTreeMap& cache)
{
    uint16_t curOffset = 0;
    if (_parent)
    {
        curOffset = (uint16_t)_parent->_methodImpls.size();
        _methodImpls = _parent->_methodImpls;
        _interfaceOffsetInfos = _parent->_interfaceOffsetInfos;
    }

    std::vector<uint16_t> implInterfaceOffsetIdxs;
    InitInterfaceVTable(curOffset, implInterfaceOffsetIdxs);
    Int32ToUin16Map explicitImplToken2Slots;
    ComputeExplicitImpls(implInterfaceOffsetIdxs, explicitImplToken2Slots);
    ComputeOverrideParentVirtualMethod(curOffset, implInterfaceOffsetIdxs, explicitImplToken2Slots);
    ComputeInterfaceOverrideByParentVirtualMethod(implInterfaceOffsetIdxs);
}

} // namespace metadata
} // namespace hybridclr
