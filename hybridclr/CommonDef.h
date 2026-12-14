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
#include <cstdio>
#include "Il2CppCompatibleDef.h"

#if defined(__GNUC__) || defined(__clang__)
#define HYBRIDCLR_LIKELY(x) (__builtin_expect(!!(x), 1))
#define HYBRIDCLR_UNLIKELY(x) (__builtin_expect(!!(x), 0))
#else
#define HYBRIDCLR_LIKELY(x) (x)
#define HYBRIDCLR_UNLIKELY(x) (x)
#endif

// HybridCLR internal profiler (HYBRIDCLR-PROFILER-DESIGN.md).
// Distinct from HYBRIDCLR_ENABLE_PROFILER (Unity method enter/exit).
// 0 = strip all instrumentation; 1 = always-on counters/timing.
#ifndef HYBRIDCLR_INTERNAL_PROFILER
#define HYBRIDCLR_INTERNAL_PROFILER 1
#endif

namespace hybridclr
{
typedef uint8_t byte;

#define TEMP_FORMAT(var, fmt, ...) \
    char var[600];                 \
    snprintf(var, sizeof(var), fmt, __VA_ARGS__);
} // namespace hybridclr
