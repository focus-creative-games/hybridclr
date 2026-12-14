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

#include "Profiler.h"

#include "../utils/AtomicUtil.h"
#include "os/Time.h"

#include <cstdarg>

#include "../interp/InterpreterDefs.h"
#include "../interp/InterpMethodInfoPublish.h"
#include "../interop/Il2CppApi.h"
#include "../metadata/InterpreterImage.h"
#include "../metadata/MetadataUtil.h"

#include "vm/Assembly.h"
#include "il2cpp-class-internals.h"

#include <cstdio>
#include <cstring>
#include <vector>

namespace hybridclr
{
namespace profiler
{

namespace
{

inline void AtomicAdd64(int64_t* p, int64_t delta)
{
    utils::AtomicUtil::FetchAddRelaxed(p, delta);
}

inline int64_t AtomicLoad64(const int64_t* p)
{
    return utils::AtomicUtil::LoadRelaxed(p);
}

inline void AtomicStore64(int64_t* p, int64_t v)
{
    utils::AtomicUtil::StoreRelaxed(p, v);
}

inline void AtomicUpdatePeak(int64_t* peak, int64_t cur)
{
    int64_t old = AtomicLoad64(peak);
    while (cur > old)
    {
        if (utils::AtomicUtil::CompareExchangeStrongRelaxed(peak, &old, cur))
            break;
    }
}

#if HYBRIDCLR_INTERNAL_PROFILER

// Single memory counters + atomics (game workloads are mostly main-thread; sharding not worth it).
static MemoryCounter s_memory[(int)MemoryTag::Count];

static int64_t s_gauge[(int)CounterId::Count];
static int64_t s_monotonic[(int)CounterId::Count];
static TimingState s_timing[(int)CounterId::Count];

// TLS TimingScope nest
struct TimingNestFrame
{
    TimingScope* scope;
};
static constexpr int kTimingNestMax = 16;
static thread_local TimingNestFrame s_timingNest[kTimingNestMax];
static thread_local int s_timingNestDepth = 0;

static CounterId TimingParentOfCount(CounterId countId)
{
    switch (countId)
    {
    case CounterId::LoadImageCount:
        return CounterId::LoadImageTimeNs;
    case CounterId::TransformCount:
        return CounterId::TransformTimeNs;
    default:
        return countId;
    }
}

static int64_t ReadMemoryBackedGauge(CounterId id, int64_t* outAux)
{
    if (outAux)
        *outAux = 0;
    MemoryTag tag;
    switch (id)
    {
    case CounterId::PeImageBytes:
        tag = MemoryTag::PeImage;
        break;
    case CounterId::ImiLiveSlabBytes:
        tag = MemoryTag::ImiSlab;
        break;
    case CounterId::ArenaAllocBytes:
        tag = MemoryTag::TransformArena;
        break;
    case CounterId::MachineStateBytes:
        tag = MemoryTag::MachineState;
        break;
    case CounterId::LocallocBytes:
        tag = MemoryTag::Localloc;
        break;
    case CounterId::OtherBytes:
        tag = MemoryTag::Other;
        break;
    case CounterId::ArgIdxsPoolBytes:
        tag = MemoryTag::ArgIdxs;
        break;
    case CounterId::MetadataMallocBytes:
        tag = MemoryTag::MetadataType;
        break;
    default:
        return INT64_MIN;
    }
    MemoryCounter mc = ProfilerMemory::Get(tag);
    if (outAux)
        *outAux = mc.allocCount - mc.freeCount;
    return mc.curBytes;
}

static void ResolveCounter(const CounterDef& def, int64_t* outValue, int64_t* outAux)
{
    *outValue = 0;
    *outAux = 0;

    switch (def.kind)
    {
    case CounterKind::TimingNs:
    {
        TimingState t = ProfilerTiming::Get(def.id);
        *outValue = t.totalNs;
        *outAux = t.maxNs;
        return;
    }
    case CounterKind::TimingCount:
    {
        TimingState t = ProfilerTiming::Get(TimingParentOfCount(def.id));
        *outValue = t.count;
        *outAux = 0;
        return;
    }
    case CounterKind::MonotonicBytes:
    case CounterKind::MonotonicCount:
    {
        int64_t mem = ReadMemoryBackedGauge(def.id, outAux);
        if (mem != INT64_MIN)
        {
            MemoryTag tag = MemoryTag::Other;
            if (def.id == CounterId::MetadataMallocBytes)
                tag = MemoryTag::MetadataType;
            else if (def.id == CounterId::ArenaAllocBytes)
                tag = MemoryTag::TransformArena;
            MemoryCounter mc = ProfilerMemory::Get(tag);
            *outValue = mc.totalAllocBytes;
            *outAux = mc.allocCount;
            return;
        }
        *outValue = AtomicLoad64(&s_monotonic[(int)def.id]);
        return;
    }
    case CounterKind::Gauge:
    default:
    {
        int64_t mem = ReadMemoryBackedGauge(def.id, outAux);
        if (mem != INT64_MIN)
        {
            *outValue = mem;
            return;
        }
        *outValue = AtomicLoad64(&s_gauge[(int)def.id]);
        return;
    }
    }
}

#endif // HYBRIDCLR_INTERNAL_PROFILER

} // namespace

#if HYBRIDCLR_INTERNAL_PROFILER

void ProfilerMemory::RecordAlloc(MemoryTag tag, int64_t bytes)
{
    if (bytes <= 0 || tag >= MemoryTag::Count)
        return;
    MemoryCounter& c = s_memory[(int)tag];
    AtomicAdd64(&c.totalAllocBytes, bytes);
    AtomicAdd64(&c.allocCount, 1);
    int64_t cur = AtomicLoad64(&c.curBytes) + bytes;
    AtomicAdd64(&c.curBytes, bytes);
    AtomicUpdatePeak(&c.peakBytes, cur);
}

void ProfilerMemory::RecordFree(MemoryTag tag, int64_t bytes)
{
    if (bytes <= 0 || tag >= MemoryTag::Count)
        return;
    MemoryCounter& c = s_memory[(int)tag];
    AtomicAdd64(&c.totalFreeBytes, bytes);
    AtomicAdd64(&c.freeCount, 1);
    AtomicAdd64(&c.curBytes, -bytes);
}

MemoryCounter ProfilerMemory::Get(MemoryTag tag)
{
    MemoryCounter out = {};
    if (tag >= MemoryTag::Count)
        return out;
    const MemoryCounter& c = s_memory[(int)tag];
    out.curBytes = AtomicLoad64(&c.curBytes);
    out.totalAllocBytes = AtomicLoad64(&c.totalAllocBytes);
    out.totalFreeBytes = AtomicLoad64(&c.totalFreeBytes);
    out.allocCount = AtomicLoad64(&c.allocCount);
    out.freeCount = AtomicLoad64(&c.freeCount);
    out.peakBytes = AtomicLoad64(&c.peakBytes);
    return out;
}

void ProfilerMemory::ResetAll()
{
    std::memset(s_memory, 0, sizeof(s_memory));
}

void ProfilerTiming::AddSample(CounterId timingNsId, int64_t inclusiveNs, int64_t exclusiveNs)
{
    if (inclusiveNs < 0)
        inclusiveNs = 0;
    if (exclusiveNs < 0)
        exclusiveNs = 0;
    const int idx = (int)timingNsId;
    if (idx < 0 || idx >= (int)CounterId::Count)
        return;
    TimingState& t = s_timing[idx];
    AtomicAdd64(&t.totalNs, inclusiveNs);
    AtomicAdd64(&t.exclusiveNs, exclusiveNs);
    AtomicAdd64(&t.count, 1);
    AtomicUpdatePeak(&t.maxNs, inclusiveNs);
}

TimingState ProfilerTiming::Get(CounterId timingNsId)
{
    TimingState out = {};
    const int idx = (int)timingNsId;
    if (idx < 0 || idx >= (int)CounterId::Count)
        return out;
    const TimingState& t = s_timing[idx];
    out.totalNs = AtomicLoad64(&t.totalNs);
    out.exclusiveNs = AtomicLoad64(&t.exclusiveNs);
    out.count = AtomicLoad64(&t.count);
    out.maxNs = AtomicLoad64(&t.maxNs);
    return out;
}

void ProfilerTiming::ResetAll()
{
    std::memset(s_timing, 0, sizeof(s_timing));
}

TimingScope::TimingScope(CounterId timingNsId)
    : _id(timingNsId)
    , _startTicks100ns(il2cpp::os::Time::GetTicks100NanosecondsMonotonic())
    , _childNs(0)
    , _nestIndex(-1)
{
    if (s_timingNestDepth < kTimingNestMax)
    {
        _nestIndex = s_timingNestDepth;
        s_timingNest[s_timingNestDepth++].scope = this;
    }
}

TimingScope::~TimingScope()
{
    const int64_t end = il2cpp::os::Time::GetTicks100NanosecondsMonotonic();
    const int64_t inclusiveNs = (end - _startTicks100ns) * 100;
    int64_t exclusiveNs = inclusiveNs - _childNs;
    if (exclusiveNs < 0)
        exclusiveNs = 0;

    ProfilerTiming::AddSample(_id, inclusiveNs, exclusiveNs);

    if (_nestIndex >= 0 && s_timingNestDepth == _nestIndex + 1)
    {
        --s_timingNestDepth;
        if (s_timingNestDepth > 0 && s_timingNest[s_timingNestDepth - 1].scope)
            s_timingNest[s_timingNestDepth - 1].scope->_childNs += inclusiveNs;
    }
}

void Profiler::AddMonotonic(CounterId id, int64_t delta)
{
    const int idx = (int)id;
    if (idx < 0 || idx >= (int)CounterId::Count)
        return;
    AtomicAdd64(&s_monotonic[idx], delta);
}

void Profiler::AddGauge(CounterId id, int64_t delta)
{
    const int idx = (int)id;
    if (idx < 0 || idx >= (int)CounterId::Count)
        return;
    AtomicAdd64(&s_gauge[idx], delta);
}

void Profiler::NoteImiCreated(const interp::InterpMethodInfo* imi)
{
    if (!imi)
        return;
    AddGauge(CounterId::ImiLiveCount, 1);
    AddGauge(CounterId::ImiLiveCodeBytes, (int64_t)imi->GetCodeLength());
    AddGauge(CounterId::ImiLiveHeaderBytes, (int64_t)imi->GetHeaderBytes());
    AddGauge(CounterId::ImiLiveArgsBytes, (int64_t)imi->GetArgsBytes());
    AddGauge(CounterId::ImiLiveResolveBytes, (int64_t)imi->GetResolveBytes());
    AddGauge(CounterId::ImiLiveOwnedBytes, (int64_t)imi->GetOwnedBytes());
    AddGauge(CounterId::ImiLiveExClauseBytes, (int64_t)imi->GetExBytes());
}

void Profiler::NoteImiPublished()
{
    AddMonotonic(CounterId::ImiPublishCount, 1);
}

static void ScanLiveImiMetrics(int64_t* outCount, int64_t* outCode, int64_t* outSlab,
                               int64_t* outHeader, int64_t* outArgs, int64_t* outResolve, int64_t* outOwned, int64_t* outEx)
{
    *outCount = *outCode = *outSlab = 0;
    *outHeader = *outArgs = *outResolve = *outOwned = *outEx = 0;

    auto consider = [&](const MethodInfo* method) {
        if (!method)
            return;
        interp::InterpMethodInfo* imi = interp::InterpMethodInfoPublish::Load(method);
        if (!imi)
            return;
        ++(*outCount);
        *outCode += (int64_t)imi->GetCodeLength();
        *outSlab += (int64_t)imi->GetSlabBytes();
        *outHeader += (int64_t)imi->GetHeaderBytes();
        *outArgs += (int64_t)imi->GetArgsBytes();
        *outResolve += (int64_t)imi->GetResolveBytes();
        *outOwned += (int64_t)imi->GetOwnedBytes();
        *outEx += (int64_t)imi->GetExBytes();
    };

    il2cpp::vm::AssemblyVector* assemblies = il2cpp::vm::Assembly::GetAllAssemblies();
    if (assemblies)
    {
        for (const Il2CppAssembly* ass : *assemblies)
        {
            if (!ass || !ass->image || !metadata::MetadataUtil::IsInterpreterImage(ass->image))
                continue;
            metadata::InterpreterImage* image = metadata::InterpreterImage::GetImage(ass->image);
            if (!image || !image->IsInitialized())
                continue;
            uint32_t typeCount = image->GetTypeDefinitionCount();
            for (uint32_t ti = 0; ti < typeCount; ++ti)
            {
                Il2CppClass* klass = image->GetTypeInfoFromTypeDefinitionRawIndex(ti, /*cacheOnly*/ true);
                if (!klass || !klass->methods)
                    continue;
                for (uint16_t mi = 0; mi < klass->method_count; ++mi)
                    consider(klass->methods[mi]);
            }
        }
    }

    std::vector<const MethodInfo*> generics;
    for (const MethodInfo* method : generics)
        consider(method);
}

#endif // HYBRIDCLR_INTERNAL_PROFILER

bool Profiler::IsSupported()
{
#if HYBRIDCLR_INTERNAL_PROFILER
    return true;
#else
    return false;
#endif
}

void Profiler::ResetAll()
{
#if HYBRIDCLR_INTERNAL_PROFILER
    ProfilerMemory::ResetAll();
    ProfilerTiming::ResetAll();
    std::memset(s_gauge, 0, sizeof(s_gauge));
    std::memset(s_monotonic, 0, sizeof(s_monotonic));
#endif
}

void Profiler::CaptureSnapshot(ProfilerCounterValue* out, int32_t* inoutCount, bool scanLive)
{
    const int32_t n = GetCounterDefCount();
    if (!inoutCount)
        return;
    if (!out)
    {
        *inoutCount = n;
        return;
    }

#if HYBRIDCLR_INTERNAL_PROFILER
    int64_t scanCount = 0, scanCode = 0, scanSlab = 0;
    int64_t scanHeader = 0, scanArgs = 0, scanResolve = 0, scanOwned = 0, scanEx = 0;
    const bool doScan = scanLive;
    if (doScan)
        ScanLiveImiMetrics(&scanCount, &scanCode, &scanSlab, &scanHeader, &scanArgs, &scanResolve,
                           &scanOwned, &scanEx);
#else
    (void)scanLive;
#endif

    const int32_t cap = *inoutCount;
    int32_t written = 0;
    for (int32_t i = 0; i < n && written < cap; i++)
    {
        const CounterDef* def = GetCounterDefAt(i);
        ProfilerCounterValue& slot = out[written];
        slot.id = (uint16_t)def->id;
        slot.domain = (uint8_t)def->domain;
        slot.kind = (uint8_t)def->kind;
#if HYBRIDCLR_INTERNAL_PROFILER
        {
            ResolveCounter(*def, &slot.value, &slot.aux);
            if (doScan)
            {
                switch (def->id)
                {
                case CounterId::ImiLiveCount:
                    slot.value = scanCount;
                    break;
                case CounterId::ImiLiveCodeBytes:
                    slot.value = scanCode;
                    break;
                case CounterId::ImiLiveSlabBytes:
                    slot.value = scanSlab;
                    break;
                case CounterId::ImiLiveHeaderBytes:
                    slot.value = scanHeader;
                    break;
                case CounterId::ImiLiveArgsBytes:
                    slot.value = scanArgs;
                    break;
                case CounterId::ImiLiveResolveBytes:
                    slot.value = scanResolve;
                    break;
                case CounterId::ImiLiveOwnedBytes:
                    slot.value = scanOwned;
                    break;
                case CounterId::ImiLiveExClauseBytes:
                    slot.value = scanEx;
                    break;
                default:
                    break;
                }
            }
        }
#else
        {
            slot.value = 0;
            slot.aux = 0;
        }
#endif
        written++;
    }
    *inoutCount = written;
}

int32_t Profiler::CaptureSnapshotJson(char* buf, int32_t bufChars, bool scanLive)
{
    const int32_t n = GetCounterDefCount();
    // Allow for long counter names and the inclusive, exclusive and peak timings.
    const int32_t needed = 64 + n * 256;
    if (!buf || bufChars < 2)
        return needed;

    int32_t count = n;
    ProfilerCounterValue* tmp = (ProfilerCounterValue*)HYBRIDCLR_MALLOC((size_t)n * sizeof(ProfilerCounterValue));
    if (!tmp)
        return -1;
    CaptureSnapshot(tmp, &count, scanLive);

    int pos = 0;
    auto append = [&](const char* fmt, ...) {
        if (pos >= bufChars - 1)
            return;
        va_list ap;
        va_start(ap, fmt);
        int w = vsnprintf(buf + pos, (size_t)(bufChars - pos), fmt, ap);
        va_end(ap);
        if (w > 0)
            pos += (w < bufChars - pos) ? w : (bufChars - pos - 1);
    };

    append("{\"counters\":[");
    for (int32_t i = 0; i < count; ++i)
    {
        const CounterDef* def = FindCounterDef((CounterId)tmp[i].id);
        const char* name = def ? def->name : "?";
        if (i)
            append(",");
        append("{\"id\":%u,\"name\":\"%s\",\"domain\":%u,\"kind\":%u,\"value\":%lld,\"aux\":%lld",
               (unsigned)tmp[i].id, name, (unsigned)tmp[i].domain, (unsigned)tmp[i].kind,
               (long long)tmp[i].value, (long long)tmp[i].aux);
#if HYBRIDCLR_INTERNAL_PROFILER
        if (def && def->kind == CounterKind::TimingNs)
        {
            TimingState t = ProfilerTiming::Get(def->id);
            append(",\"exclusiveNs\":%lld", (long long)t.exclusiveNs);
        }
#endif
        append("}");
    }
    append("]}");
    HYBRIDCLR_FREE(tmp);
    return pos;
}

int64_t Profiler::GetCounter(CounterId id)
{
#if HYBRIDCLR_INTERNAL_PROFILER
    const CounterDef* def = FindCounterDef(id);
    if (!def)
        return 0;
    int64_t value = 0;
    int64_t aux = 0;
    ResolveCounter(*def, &value, &aux);
    return value;
#else
    (void)id;
    return 0;
#endif
}

int64_t Profiler::GetCounterAux(CounterId id)
{
#if HYBRIDCLR_INTERNAL_PROFILER
    const CounterDef* def = FindCounterDef(id);
    if (!def)
        return 0;
    int64_t value = 0;
    int64_t aux = 0;
    ResolveCounter(*def, &value, &aux);
    return aux;
#else
    (void)id;
    return 0;
#endif
}

int64_t Profiler::GetTimingExclusive(CounterId id)
{
#if HYBRIDCLR_INTERNAL_PROFILER
    return ProfilerTiming::Get(id).exclusiveNs;
#else
    (void)id;
    return 0;
#endif
}

} // namespace profiler
} // namespace hybridclr
