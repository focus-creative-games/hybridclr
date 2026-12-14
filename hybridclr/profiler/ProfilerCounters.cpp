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

#include "ProfilerCounters.h"

namespace hybridclr
{
namespace profiler
{

static const CounterDef s_defs[] = {
    {CounterId::PeImageBytes, Domain::MetadataLoad, CounterKind::Gauge, "PeImageBytes"},
    {CounterId::ImageCount, Domain::MetadataLoad, CounterKind::Gauge, "ImageCount"},
    {CounterId::DecodeTableApproxBytes, Domain::MetadataLoad, CounterKind::Gauge, "DecodeTableApproxBytes"},
    {CounterId::LoadImageTimeNs, Domain::MetadataLoad, CounterKind::TimingNs, "LoadImageTimeNs"},
    {CounterId::LoadImageCount, Domain::MetadataLoad, CounterKind::TimingCount, "LoadImageCount"},
    {CounterId::PdbBytes, Domain::MetadataLoad, CounterKind::Gauge, "PdbBytes"},

    {CounterId::MetadataMallocBytes, Domain::MetadataRuntime, CounterKind::MonotonicBytes, "MetadataMallocBytes"},
    {CounterId::Il2CppTypePoolCount, Domain::MetadataRuntime, CounterKind::Gauge, "Il2CppTypePoolCount"},
    {CounterId::Il2CppArrayTypePoolCount, Domain::MetadataRuntime, CounterKind::Gauge, "Il2CppArrayTypePoolCount"},
    {CounterId::ArgIdxsPoolEntries, Domain::MetadataRuntime, CounterKind::Gauge, "ArgIdxsPoolEntries"},
    {CounterId::ArgIdxsPoolBytes, Domain::MetadataRuntime, CounterKind::Gauge, "ArgIdxsPoolBytes"},
    {CounterId::GetPooledIl2CppTypeCount, Domain::MetadataRuntime, CounterKind::MonotonicCount, "GetPooledIl2CppTypeCount"},
    {CounterId::Il2CppTypePrimitiveHit, Domain::MetadataRuntime, CounterKind::MonotonicCount, "Il2CppTypePrimitiveHit"},
    {CounterId::Il2CppTypePoolCacheHit, Domain::MetadataRuntime, CounterKind::MonotonicCount, "Il2CppTypePoolCacheHit"},
    {CounterId::Il2CppTypeUncachedAlloc, Domain::MetadataRuntime, CounterKind::MonotonicCount, "Il2CppTypeUncachedAlloc"},

    {CounterId::TransformTimeNs, Domain::InterpTransform, CounterKind::TimingNs, "TransformTimeNs"},
    {CounterId::TransformCount, Domain::InterpTransform, CounterKind::TimingCount, "TransformCount"},
    {CounterId::ArenaAllocBytes, Domain::InterpTransform, CounterKind::MonotonicBytes, "ArenaAllocBytes"},
    {CounterId::ArenaAllocCount, Domain::InterpTransform, CounterKind::MonotonicCount, "ArenaAllocCount"},

    {CounterId::ImiLiveCount, Domain::InterpMethodInfo, CounterKind::Gauge, "ImiLiveCount"},
    {CounterId::ImiLiveCodeBytes, Domain::InterpMethodInfo, CounterKind::Gauge, "ImiLiveCodeBytes"},
    {CounterId::ImiLiveSlabBytes, Domain::InterpMethodInfo, CounterKind::Gauge, "ImiLiveSlabBytes"},
    {CounterId::ImiPublishCount, Domain::InterpMethodInfo, CounterKind::MonotonicCount, "ImiPublishCount"},
    {CounterId::ImiLiveHeaderBytes, Domain::InterpMethodInfo, CounterKind::Gauge, "ImiLiveHeaderBytes"},
    {CounterId::ImiLiveArgsBytes, Domain::InterpMethodInfo, CounterKind::Gauge, "ImiLiveArgsBytes"},
    {CounterId::ImiLiveResolveBytes, Domain::InterpMethodInfo, CounterKind::Gauge, "ImiLiveResolveBytes"},
    {CounterId::ImiLiveOwnedBytes, Domain::InterpMethodInfo, CounterKind::Gauge, "ImiLiveOwnedBytes"},

    {CounterId::ImiLiveExClauseBytes, Domain::InterpMethodInfo, CounterKind::Gauge, "ImiLiveExClauseBytes"},


    {CounterId::MachineStateCount, Domain::MachineState, CounterKind::Gauge, "MachineStateCount"},
    {CounterId::MachineStateBytes, Domain::MachineState, CounterKind::Gauge, "MachineStateBytes"},
    {CounterId::LocallocBytes, Domain::MachineState, CounterKind::Gauge, "LocallocBytes"},


    {CounterId::OtherBytes, Domain::Misc, CounterKind::Gauge, "OtherBytes"},

};

int32_t GetCounterDefCount()
{
    return (int32_t)(sizeof(s_defs) / sizeof(s_defs[0]));
}

const CounterDef* GetCounterDefAt(int32_t index)
{
    if (index < 0 || index >= GetCounterDefCount())
        return nullptr;
    return &s_defs[index];
}

const CounterDef* FindCounterDef(CounterId id)
{
    const int32_t n = GetCounterDefCount();
    for (int32_t i = 0; i < n; i++)
    {
        if (s_defs[i].id == id)
            return &s_defs[i];
    }
    return nullptr;
}

} // namespace profiler
} // namespace hybridclr
