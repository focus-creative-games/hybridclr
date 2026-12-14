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

namespace hybridclr
{
namespace profiler
{

struct TimingState
{
    int64_t totalNs;       // inclusive (wall clock, contains nested scopes)
    int64_t exclusiveNs;   // exclusive (subtract nested TimingScope wall time)
    int64_t count;
    int64_t maxNs;         // max inclusive sample
};

class ProfilerTiming
{
public:
#if HYBRIDCLR_INTERNAL_PROFILER
    static void AddSample(CounterId timingNsId, int64_t inclusiveNs, int64_t exclusiveNs);
    static TimingState Get(CounterId timingNsId);
    static void ResetAll();
#else
    static inline void AddSample(CounterId, int64_t, int64_t) {}
    static inline TimingState Get(CounterId)
    {
        TimingState z = {};
        return z;
    }
    static inline void ResetAll() {}
#endif
};

// Inclusive + exclusive timing. Nested scopes attribute wall time to the parent as childNs.
// Do not use on per-instruction interp hot paths.
class TimingScope
{
public:
#if HYBRIDCLR_INTERNAL_PROFILER
    explicit TimingScope(CounterId timingNsId);
    ~TimingScope();
#else
    explicit TimingScope(CounterId) {}
    ~TimingScope() {}
#endif

    TimingScope(const TimingScope&) = delete;
    TimingScope& operator=(const TimingScope&) = delete;

#if HYBRIDCLR_INTERNAL_PROFILER
private:
    CounterId _id;
    int64_t _startTicks100ns;
    int64_t _childNs; // sum of nested scopes' inclusive wall time
    int _nestIndex;
#endif
};

} // namespace profiler
} // namespace hybridclr
