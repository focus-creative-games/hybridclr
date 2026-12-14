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

#include "MetadataPool.h"

#include "il2cpp-api-types.h"
#include "il2cpp-blob.h"
#include "il2cpp-config.h"
#include "utils/MemoryPool.h"
#include "utils/Il2CppHashSet.h"
#include "vm/MetadataAlloc.h"
#include "vm/MetadataLock.h"

#include "../interop/Il2CppApi.h"
#include "../interop/MetadataCompat.h"
#include "../profiler/Profiler.h"

namespace hybridclr
{
namespace metadata
{

using il2cpp::utils::HashUtils;

constexpr int kMaxPrimitiveType = (int)IL2CPP_TYPE_OBJECT;

static bool s_initializedMetadataPool = false;

static Il2CppType s_primitiveTypes[(int)kMaxPrimitiveType + 1];
static Il2CppType s_byRefPrimitiveTypes[(int)kMaxPrimitiveType + 1];

class Il2CppArrayTypeHash
{
  public:
    size_t operator()(const Il2CppArrayType* t1) const
    {
        return Hash(t1);
    }

    static size_t Hash(const Il2CppArrayType* t1);
};

class Il2CppTypeFullHash
{
  public:
    size_t operator()(const Il2CppType* t1) const
    {
        return Hash(t1);
    }

    static size_t Hash(const Il2CppType* t1)
    {
        size_t hash = t1->type;

        hash = HashUtils::Combine(hash, t1->byref);

        hash = il2cpp::utils::HashUtils::Combine(hash, t1->attrs);
        // hash = il2cpp::utils::HashUtils::Combine(hash, t1->num_mods);
        hash = il2cpp::utils::HashUtils::Combine(hash, t1->pinned);
        // hash = il2cpp::utils::HashUtils::Combine(hash, t1->valuetype);

        switch (t1->type)
        {
        case IL2CPP_TYPE_VALUETYPE:
        case IL2CPP_TYPE_CLASS:
        {
            return HashUtils::Combine(hash, reinterpret_cast<size_t>(t1->data.typeHandle));
        }
        case IL2CPP_TYPE_SZARRAY:
        case IL2CPP_TYPE_PTR:
        {
            return HashUtils::Combine(hash, Hash(t1->data.type));
        }
        case IL2CPP_TYPE_ARRAY:
        {
            const Il2CppArrayType* a = t1->data.array;
            // dont' compute sizes and lobounds
            hash = HashUtils::Combine(hash, Il2CppArrayTypeHash::Hash(a));
            return hash;
        }
        case IL2CPP_TYPE_GENERICINST:
        {
            return HashUtils::Combine(hash, (size_t)t1->data.generic_class);
        }
        case IL2CPP_TYPE_VAR:
        case IL2CPP_TYPE_MVAR:
            return HashUtils::Combine(hash, reinterpret_cast<size_t>(t1->data.genericParameterHandle));
        default:
            return hash;
        }
        return hash;
    }
};

size_t Il2CppArrayTypeHash::Hash(const Il2CppArrayType* t1)
{
    size_t hash = t1->rank;
    hash = HashUtils::Combine(hash, t1->numsizes);
    hash = HashUtils::Combine(hash, t1->numlobounds);
    hash = HashUtils::Combine(hash, Il2CppTypeFullHash::Hash(t1->etype));

    for (uint8_t i = 0; i < t1->numsizes; ++i)
    {
        hash = HashUtils::Combine(hash, t1->sizes[i]);
    }
    for (uint8_t i = 0; i < t1->numlobounds; ++i)
    {
        hash = HashUtils::Combine(hash, t1->lobounds[i]);
    }
    return hash;
}

class Il2CppArrayTypeEqualityComparer
{
  public:
    bool operator()(const Il2CppArrayType* t1, const Il2CppArrayType* t2) const
    {
        return AreEqual(t1, t2);
    }

    static bool AreEqual(const Il2CppArrayType* t1, const Il2CppArrayType* t2);
};

class Il2CppTypeFullEqualityComparer
{
  public:
    bool operator()(const Il2CppType* t1, const Il2CppType* t2) const
    {
        return AreEqual(t1, t2);
    }

    static bool AreEqual(const Il2CppType* t1, const Il2CppType* t2)
    {
        if (t1->type != t2->type)
        {
            return false;
        }

        if (t1->byref != t2->byref || t1->attrs != t2->attrs || t1->pinned != t2->pinned)
        {
            return false;
        }

        switch (t1->type)
        {
        case IL2CPP_TYPE_VALUETYPE:
        case IL2CPP_TYPE_CLASS:
            return t1->data.typeHandle == t2->data.typeHandle;
        case IL2CPP_TYPE_PTR:
        case IL2CPP_TYPE_SZARRAY:
            return AreEqual(t1->data.type, t2->data.type);

        case IL2CPP_TYPE_ARRAY:
        {
            const Il2CppArrayType* a1 = t1->data.array;
            const Il2CppArrayType* a2 = t2->data.array;
            return Il2CppArrayTypeEqualityComparer::AreEqual(a1, a2);
        }
        case IL2CPP_TYPE_GENERICINST:
        {
            return t1->data.generic_class == t2->data.generic_class;
        }
        case IL2CPP_TYPE_VAR:
        case IL2CPP_TYPE_MVAR:
            return t1->data.genericParameterHandle == t2->data.genericParameterHandle;
        default:
            return true;
        }
        return true;
    }
};

bool Il2CppArrayTypeEqualityComparer::AreEqual(const Il2CppArrayType* a1, const Il2CppArrayType* a2)
{
    if (a1->rank != a2->rank || a1->numsizes != a2->numsizes || a1->numlobounds != a2->numlobounds)
    {
        return false;
    }
    for (uint8_t i = 0; i < a1->numsizes; ++i)
    {
        if (a1->sizes[i] != a2->sizes[i])
            return false;
    }
    for (uint8_t i = 0; i < a1->numlobounds; ++i)
    {
        if (a1->lobounds[i] != a2->lobounds[i])
            return false;
    }
    return Il2CppTypeFullEqualityComparer::AreEqual(a1->etype, a2->etype);
}

class Il2CppArrayTypeHash2
{
  public:
    size_t operator()(const Il2CppArrayType* t1) const
    {
        return Hash(t1);
    }

    static size_t Hash(const Il2CppArrayType* t1)
    {
        size_t hash = t1->rank;
        hash = HashUtils::Combine(hash, Il2CppTypeFullHash::Hash(t1->etype));
        return hash;
    }
};

class Il2CppArrayTypeEqualityComparer2
{
  public:
    bool operator()(const Il2CppArrayType* t1, const Il2CppArrayType* t2) const
    {
        return AreEqual(t1, t2);
    }

    static bool AreEqual(const Il2CppArrayType* a1, const Il2CppArrayType* a2)
    {
        if (a1->rank != a2->rank)
        {
            return false;
        }
        return Il2CppTypeFullEqualityComparer::AreEqual(a1->etype, a2->etype);
    }
};

typedef Il2CppHashSet<const Il2CppType*, Il2CppTypeFullHash, Il2CppTypeFullEqualityComparer> Il2CppTypeHashSet;
static Il2CppTypeHashSet* s_Il2CppTypePool = nullptr;

typedef Il2CppHashSet<const Il2CppArrayType*, Il2CppArrayTypeHash2, Il2CppArrayTypeEqualityComparer2> Il2CppArrayTypeHashSet;
Il2CppArrayTypeHashSet* s_Il2CppArrayTypePool = nullptr;

static void InitMetadataPool()
{
    IL2CPP_ASSERT(!s_initializedMetadataPool);
    s_initializedMetadataPool = true;
    std::memset(s_primitiveTypes, 0, sizeof(s_primitiveTypes));
    std::memset(s_byRefPrimitiveTypes, 0, sizeof(s_byRefPrimitiveTypes));

    for (int i = 0; i <= kMaxPrimitiveType; i++)
    {
        Il2CppType& type = s_primitiveTypes[i];
        type.type = (Il2CppTypeEnum)i;
        bool isValueType = i != IL2CPP_TYPE_OBJECT && i != IL2CPP_TYPE_STRING && i != IL2CPP_TYPE_VOID && i != IL2CPP_TYPE_CLASS;
        type.valuetype = isValueType;

        Il2CppType& byRefType = s_byRefPrimitiveTypes[i];
        byRefType.type = (Il2CppTypeEnum)i;
        byRefType.byref = 1;
    }
    s_Il2CppTypePool = new Il2CppTypeHashSet();
    s_Il2CppArrayTypePool = new Il2CppArrayTypeHashSet();
}

static const Il2CppType* TryGetPrimitiveType(const Il2CppType& originalType)
{
    IL2CPP_ASSERT(s_initializedMetadataPool);
    if (originalType.attrs || originalType.num_mods || originalType.pinned)
    {
        return nullptr;
    }
    Il2CppTypeEnum type = originalType.type;
    switch (type)
    {
    case IL2CPP_TYPE_VOID:
    case IL2CPP_TYPE_BOOLEAN:
    case IL2CPP_TYPE_CHAR:
    case IL2CPP_TYPE_I1:
    case IL2CPP_TYPE_U1:
    case IL2CPP_TYPE_I2:
    case IL2CPP_TYPE_U2:
    case IL2CPP_TYPE_I4:
    case IL2CPP_TYPE_U4:
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
    case IL2CPP_TYPE_R4:
    case IL2CPP_TYPE_R8:
    case IL2CPP_TYPE_STRING:
    case IL2CPP_TYPE_I:
    case IL2CPP_TYPE_U:
    case IL2CPP_TYPE_OBJECT:
        return (originalType.byref ? s_byRefPrimitiveTypes : s_primitiveTypes) + (int)type;
    case IL2CPP_TYPE_VALUETYPE:
    case IL2CPP_TYPE_CLASS:
    {
        Il2CppMetadataTypeHandle typeHandle = originalType.data.typeHandle;
        if (typeHandle == nullptr)
        {
            return (originalType.byref ? s_byRefPrimitiveTypes : s_primitiveTypes) + (int)type;
        }
        if (!originalType.byref)
        {
            HYBRIDCLR_DECODE_TYPE_DEFINITION_FROM_HANDLE(typeDef, originalType.data.typeHandle);
            return interop::Il2CppApi::GetIl2CppTypeFromIndex(typeDef->byvalTypeIndex);
        }
        else
        {
#if HYBRIDCLR_UNITY_6000_3_X_OR_NEWER
            Il2CppClass* klass = interop::Il2CppApi::GetTypeInfoFromHandle_OnlyCached(originalType.data.typeHandle);
            if (klass)
            {
                return &klass->this_arg;
            }
#endif
            return nullptr;
        }
    }
    default:
        return nullptr;
    }
}

void MetadataPool::Initialize()
{
    //InitMetadataPool();
}

static bool NeedCache(const Il2CppType& originalType)
{
    Il2CppTypeEnum type = originalType.type;
    if (type == IL2CPP_TYPE_ARRAY)
    {
        return false;
    }
    return true;
/*
    switch (type)
    {
    case IL2CPP_TYPE_VOID:
    case IL2CPP_TYPE_BOOLEAN:
    case IL2CPP_TYPE_CHAR:
    case IL2CPP_TYPE_I1:
    case IL2CPP_TYPE_U1:
    case IL2CPP_TYPE_I2:
    case IL2CPP_TYPE_U2:
    case IL2CPP_TYPE_I4:
    case IL2CPP_TYPE_U4:
    case IL2CPP_TYPE_I8:
    case IL2CPP_TYPE_U8:
    case IL2CPP_TYPE_R4:
    case IL2CPP_TYPE_R8:
    case IL2CPP_TYPE_STRING:
    case IL2CPP_TYPE_I:
    case IL2CPP_TYPE_U:
    case IL2CPP_TYPE_OBJECT:
        return true;
    case IL2CPP_TYPE_PTR:
    case IL2CPP_TYPE_SZARRAY:
        return NeedCache(*originalType.data.type);
    case IL2CPP_TYPE_VALUETYPE:
    case IL2CPP_TYPE_CLASS:
    {
        return true;
        return originalType.data.typeHandle == nullptr;
    }
    case IL2CPP_TYPE_GENERICINST:
        return true;
    default:
        return false;
    }
*/
}

static Il2CppType* DeepCloneIl2CppType(const Il2CppType& type)
{
    Il2CppType* newType = MetadataMallocT<Il2CppType>();
    *newType = type;

    return newType;
}

const Il2CppType* MetadataPool::GetPooledIl2CppType(const Il2CppType& type)
{
    HYBRIDCLR_INTERNAL_PROFILER_ADD_MONOTONIC(profiler::CounterId::GetPooledIl2CppTypeCount, 1);

    if (!s_initializedMetadataPool)
    {
        InitMetadataPool();
    }
    const Il2CppType* pooledType = TryGetPrimitiveType(type);
    if (pooledType)
    {
        HYBRIDCLR_INTERNAL_PROFILER_ADD_MONOTONIC(profiler::CounterId::Il2CppTypePrimitiveHit, 1);
        return pooledType;
    }

    bool needCache = NeedCache(type);

    if (needCache)
    {
        auto it = s_Il2CppTypePool->find(&type);
        if (it != s_Il2CppTypePool->end())
        {
            HYBRIDCLR_INTERNAL_PROFILER_ADD_MONOTONIC(profiler::CounterId::Il2CppTypePoolCacheHit, 1);
            return *it;
        }
    }
    Il2CppType* newType = DeepCloneIl2CppType(type);
    if (needCache)
    {
        auto ret = s_Il2CppTypePool->insert(newType);
        IL2CPP_ASSERT(ret.second);
        HYBRIDCLR_INTERNAL_PROFILER_ADD_GAUGE(profiler::CounterId::Il2CppTypePoolCount, 1);
    }
    else
    {
        HYBRIDCLR_INTERNAL_PROFILER_ADD_MONOTONIC(profiler::CounterId::Il2CppTypeUncachedAlloc, 1);
    }
    return newType;
}

const Il2CppArrayType* MetadataPool::GetPooledIl2CppArrayType(const Il2CppType* elementType, uint32_t rank)
{
    if (!s_initializedMetadataPool)
    {
        InitMetadataPool();
    }
    Il2CppArrayType type = {};
    type.etype = elementType;
    type.rank = rank;

    bool needCache = NeedCache(*elementType);

    if (needCache)
    {
        auto it = s_Il2CppArrayTypePool->find(&type);
        if (it != s_Il2CppArrayTypePool->end())
            return *it;
    }

    Il2CppArrayType* newType = MetadataMallocT<Il2CppArrayType>();
    *newType = type;

    if (needCache)
    {
        auto ret = s_Il2CppArrayTypePool->insert(newType);
        IL2CPP_ASSERT(ret.second);
        HYBRIDCLR_INTERNAL_PROFILER_ADD_GAUGE(profiler::CounterId::Il2CppArrayTypePoolCount, 1);
    }
    return newType;
}
} // namespace metadata
} // namespace hybridclr