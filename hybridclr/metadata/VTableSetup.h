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
#include <vector>

#include "metadata/Il2CppTypeHash.h"
#include "metadata/Il2CppTypeCompare.h"
#include "utils/Il2CppHashMap.h"
#include "utils/Il2CppHashSet.h"
#include "utils/HashUtils.h"

#include "../CommonDef.h"
#include "TokenUtil.h"
#include "MetadataIndex.h"
#include "MetadataUtil.h"
#include "MemberResolve.h"
#include "vm/GlobalMetadataFileInternals.h"

namespace hybridclr
{
namespace metadata
{
struct GenericClassMethod
{
    const Il2CppType* type;
    Il2CppMetadataMethodDefinitionHandle method;
    const char* name; // TODO remove
};

struct VirtualMethodImpl
{
    Il2CppMetadataMethodDefinitionHandle method;
    const Il2CppType* type;
    uint16_t slot;
    // const char* name; //  TODO for debug
};

class VTableSetUp;

struct RawInterfaceOffsetInfo
{
    const Il2CppType* type;
    VTableSetUp* tree;
    uint32_t offset;
};

typedef Il2CppHashMap<const Il2CppType*, VTableSetUp*, il2cpp::metadata::Il2CppTypeHash, il2cpp::metadata::Il2CppTypeEqualityComparer>
    Il2CppType2TypeDeclaringTreeMap;

class VTableSetUp
{
  public:
    typedef Il2CppHashMap<int32_t, uint16_t, il2cpp::utils::PassThroughHash<int32_t>> Int32ToUin16Map;
    typedef Il2CppHashSet<uint16_t, il2cpp::utils::PassThroughHash<uint16_t>> Uin16Set;

    static VTableSetUp* BuildByType(Il2CppType2TypeDeclaringTreeMap& cache, const Il2CppType* type);
    static VTableSetUp* InflateVts(Il2CppType2TypeDeclaringTreeMap& cache, VTableSetUp* genericType, const Il2CppType* type);

    VTableSetUp()
    {
    }

    const VTableSetUp* GetParent() const
    {
        return _parent;
    }

    const Il2CppType* FindImplType(const MethodInfo* methodInfo);
    const VTableSetUp* FindAncestorTypeTree(const Il2CppType* implType);
    const GenericClassMethod* FindImplMethod(const Il2CppType* containerType, Il2CppMetadataMethodDefinitionHandle methodHandle);
    const GenericClassMethod* FindPublicImplMethodForInterface(const Il2CppType* containerType, Il2CppMetadataMethodDefinitionHandle methodHandle, bool searchHierarchy);

    const std::vector<RawInterfaceOffsetInfo>& GetInterfaceOffsetInfos() const
    {
        return _interfaceOffsetInfos;
    }

    const std::vector<VirtualMethodImpl>& GetVirtualMethodImpls() const
    {
        return _methodImpls;
    }

    const Il2CppType* GetType() const
    {
        return _type;
    }

    uint32_t GetTypeIndex() const
    {
        return _typeDef.byvalTypeIndex;
    }

    bool IsInterType() const
    {
        return MetadataUtil::IsInterpreterType(_typeDef);
    }

  private:
    void ComputeVtables(Il2CppType2TypeDeclaringTreeMap& cache);
    void ComputAotTypeVtables(Il2CppType2TypeDeclaringTreeMap& cache);
    void InitInterfaceVTable(uint16_t& curOffset, std::vector<uint16_t>& implInterfaceOffsetIdxs);
    void ComputeExplicitImpls(const std::vector<uint16_t>& implInterfaceOffsetIdxs, Int32ToUin16Map& explicitImplToken2Slots);
    void ApplyTypeExplicitImpls(const Il2CppType* type, const VTableSetUp* tree, const std::vector<uint16_t>& implInterfaceOffsetIdxs,
                                Int32ToUin16Map& explicitImplToken2Slots);
    void ComputeOverrideParentVirtualMethod(uint16_t& curOffset, const std::vector<uint16_t>& implInterfaceOffsetIdxs,
                                            Int32ToUin16Map& explicitImplToken2Slots);
    void ComputeInterfaceOverrideByParentVirtualMethod(const std::vector<uint16_t>& implInterfaceOffsetIdxs);
    void ComputeInterpTypeVtables(Il2CppType2TypeDeclaringTreeMap& cache);
    void ComputeInterfaceVtables(Il2CppType2TypeDeclaringTreeMap& cache);

    bool isExplicitImplInterfaceSlot(uint16_t slot) const
    {
        return _explicitImplSlots.find(slot) != _explicitImplSlots.end();
    }

    bool isExplicitImplInterfaceSlotHierarchy(uint16_t slot) const
    {
        if (isExplicitImplInterfaceSlot(slot))
        {
            return true;
        }
        if (_parent)
        {
            return _parent->isExplicitImplInterfaceSlotHierarchy(slot);
        }
        return false;
    }

    uint16_t FindDefaultOverrideExplicitInterfaceSlot(GenericClassMethod& gcm, const Uin16Set& explicitImplSlots,
                                                      const std::vector<uint16_t>& implInterfaceOffsetIdxs);
    uint16_t FindExplicitOverrideInterfaceSlot(GenericClassMethod& gcm, const Int32ToUin16Map& explicitImplSlots);
    void ApplyOverrideMethod(const GenericClassMethod* beOverrideParentMethod, Il2CppMetadataMethodDefinitionHandle overrideMethodHandle, uint16_t checkOverrideMaxIdx);
    void ApplyExplicitOverride(const std::vector<uint16_t>& implInterfaceOffsetIdxs, Int32ToUin16Map& explicitImplToken2Slots, const Il2CppType* declaringType,
                               Il2CppMetadataMethodDefinitionHandle decalringMethodHandle, const Il2CppType* implType, Il2CppMetadataMethodDefinitionHandle implMethodHandle);
    void ApplyAOTInterfaceExplicitOverride(const std::vector<uint16_t>& implInterfaceOffsetIdxs, Int32ToUin16Map& explicitImplToken2Slots,
                                           const Il2CppType* intfType, const Il2CppType* implType, Il2CppMetadataMethodDefinitionHandle implMethodHandle);

    VTableSetUp* _parent;
    std::vector<VTableSetUp*> _interfaces;
    std::vector<RawInterfaceOffsetInfo> _interfaceOffsetInfos;

    const Il2CppType* _type;
    Il2CppMetadataTypeHandle _typeHandle;
    Il2CppTypeDefinition _typeDef;
    const char* _name; // TODO remove

    std::vector<GenericClassMethod> _virtualMethods;
    std::vector<VirtualMethodImpl> _methodImpls;

    Uin16Set _explicitImplSlots;
    ;
};
} // namespace metadata
} // namespace hybridclr
