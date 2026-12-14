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
#include "ProfilerCounters.h"
#include "ProfilerMemory.h"
#include "ProfilerTiming.h"

namespace hybridclr
{
namespace interp
{
struct InterpMethodInfo;
}

namespace profiler
{

class Profiler
{
public:
    static bool IsSupported();
    static void ResetAll();
    // Writes up to *inoutCount entries; on return *inoutCount = written (or required when out==null).
    static void CaptureSnapshot(ProfilerCounterValue* out, int32_t* inoutCount, bool scanLive);
    // Caller provides buffer; returns bytes written excluding NUL (or needed size if buf==null / too small).
    static int32_t CaptureSnapshotJson(char* buf, int32_t bufChars, bool scanLive);
    static int64_t GetCounter(CounterId id);
    static int64_t GetCounterAux(CounterId id);
    static int64_t GetTimingExclusive(CounterId id);

#if HYBRIDCLR_INTERNAL_PROFILER
    static void AddMonotonic(CounterId id, int64_t delta);
    static void AddGauge(CounterId id, int64_t delta);
    static void NoteImiCreated(const interp::InterpMethodInfo* imi);
    static void NoteImiPublished();
#else
    static inline void AddMonotonic(CounterId, int64_t) {}
    static inline void AddGauge(CounterId, int64_t) {}
    static inline void NoteImiCreated(const interp::InterpMethodInfo*) {}
    static inline void NoteImiPublished() {}
#endif
};

#if HYBRIDCLR_INTERNAL_PROFILER
#define HYBRIDCLR_INTERNAL_PROFILER_RECORD_ALLOC(tag, n) ::hybridclr::profiler::ProfilerMemory::RecordAlloc((tag), (n))
#define HYBRIDCLR_INTERNAL_PROFILER_RECORD_FREE(tag, n) ::hybridclr::profiler::ProfilerMemory::RecordFree((tag), (n))
#define HYBRIDCLR_INTERNAL_PROFILER_TIMING_SCOPE(counterId) \
    ::hybridclr::profiler::TimingScope _hybridclr_profiler_timing_scope((counterId))
#define HYBRIDCLR_INTERNAL_PROFILER_ADD_MONOTONIC(id, d) ::hybridclr::profiler::Profiler::AddMonotonic((id), (d))
#define HYBRIDCLR_INTERNAL_PROFILER_ADD_GAUGE(id, d) ::hybridclr::profiler::Profiler::AddGauge((id), (d))
#else
#define HYBRIDCLR_INTERNAL_PROFILER_RECORD_ALLOC(tag, n) ((void)0)
#define HYBRIDCLR_INTERNAL_PROFILER_RECORD_FREE(tag, n) ((void)0)
#define HYBRIDCLR_INTERNAL_PROFILER_TIMING_SCOPE(counterId) ((void)0)
#define HYBRIDCLR_INTERNAL_PROFILER_ADD_MONOTONIC(id, d) ((void)0)
#define HYBRIDCLR_INTERNAL_PROFILER_ADD_GAUGE(id, d) ((void)0)
#endif

} // namespace profiler
} // namespace hybridclr
