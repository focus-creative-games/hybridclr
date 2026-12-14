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

struct MemoryCounter
{
    int64_t curBytes;
    int64_t peakBytes;
    int64_t totalAllocBytes;
    int64_t totalFreeBytes;
    int64_t allocCount;
    int64_t freeCount;
};

class ProfilerMemory
{
public:
#if HYBRIDCLR_INTERNAL_PROFILER
    static void RecordAlloc(MemoryTag tag, int64_t bytes);
    static void RecordFree(MemoryTag tag, int64_t bytes);
    static MemoryCounter Get(MemoryTag tag);
    static void ResetAll();
#else
    static inline void RecordAlloc(MemoryTag, int64_t) {}
    static inline void RecordFree(MemoryTag, int64_t) {}
    static inline MemoryCounter Get(MemoryTag)
    {
        MemoryCounter z = {};
        return z;
    }
    static inline void ResetAll() {}
#endif
};

} // namespace profiler
} // namespace hybridclr
