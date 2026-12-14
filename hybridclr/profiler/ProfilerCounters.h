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

#include <stdint.h>

namespace hybridclr
{
namespace profiler
{

enum class Domain : uint8_t
{
    MetadataLoad = 0,
    MetadataRuntime = 1,
    InterpTransform = 2,
    InterpMethodInfo = 3,
    MachineState = 6,
    Misc = 8,
};

enum class CounterKind : uint8_t
{
    Gauge = 0,
    MonotonicBytes = 1,
    MonotonicCount = 2,
    TimingNs = 3,
    TimingCount = 4,
};

// Stable ids — append only (HYBRIDCLR-PROFILER-DESIGN.md appendix A).
enum class CounterId : uint16_t
{
    PeImageBytes = 10,
    ImageCount = 11,
    DecodeTableApproxBytes = 12,
    LoadImageTimeNs = 13,
    LoadImageCount = 14,
    PdbBytes = 15,

    MetadataMallocBytes = 20,
    Il2CppTypePoolCount = 21,
    Il2CppArrayTypePoolCount = 22,
    ArgIdxsPoolEntries = 23,
    ArgIdxsPoolBytes = 24,
    // GetPooledIl2CppType path stats (MonotonicCount).
    GetPooledIl2CppTypeCount = 25,       // total calls (= allocs if there were no pooling)
    Il2CppTypePrimitiveHit = 26,         // TryGetPrimitiveType hits
    Il2CppTypePoolCacheHit = 27,         // s_Il2CppTypePool hits
    Il2CppTypeUncachedAlloc = 28,        // DeepClone when NeedCache==false

    TransformTimeNs = 30,
    TransformCount = 31,
    ArenaAllocBytes = 37,
    ArenaAllocCount = 38,

    ImiLiveCount = 40,
    ImiLiveCodeBytes = 41,
    ImiLiveSlabBytes = 42,
    ImiPublishCount = 43,
    // IMI slab breakdown (live gauges; computed from layout, not stored on header).
    ImiLiveHeaderBytes = 46,
    ImiLiveArgsBytes = 47,
    ImiLiveResolveBytes = 48,
    ImiLiveOwnedBytes = 49,

    ImiLiveExClauseBytes = 55,


    MachineStateCount = 70,
    MachineStateBytes = 71,
    LocallocBytes = 72,


    OtherBytes = 90,

    Count,
};

enum class MemoryTag : uint8_t
{
    PeImage = 0,
    MetadataDecode = 1,
    MetadataType = 2,
    ArgIdxs = 3,
    ImiSlab = 4,
    TransformArena = 5,
    MachineState = 7,
    Localloc = 8,
    Other = 9,
    Count = 10,
};

// Blittable POD — must match HybridCLR.ProfilerCounterValue (Sequential).
struct ProfilerCounterValue
{
    int64_t value;
    int64_t aux;
    uint16_t id;
    uint8_t domain;
    uint8_t kind;
};

static_assert(sizeof(ProfilerCounterValue) == 24, "ProfilerCounterValue layout must match C#");

struct CounterDef
{
    CounterId id;
    Domain domain;
    CounterKind kind;
    const char* name;
};

int32_t GetCounterDefCount();
const CounterDef* GetCounterDefAt(int32_t index);
const CounterDef* FindCounterDef(CounterId id);

} // namespace profiler
} // namespace hybridclr
