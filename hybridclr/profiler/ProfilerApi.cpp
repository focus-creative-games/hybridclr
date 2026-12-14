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

#include "ProfilerApi.h"

#include "Profiler.h"

#include "il2cpp-object-internals.h"
#include "vm/Array.h"
#include "vm/InternalCalls.h"
#include "vm/String.h"

#include <vector>

namespace hybridclr
{
namespace profiler
{

void ProfilerApi::RegisterInternalCalls()
{
    il2cpp::vm::InternalCalls::Add("HybridCLR.ProfilerApi::IsSupported()", (Il2CppMethodPointer)IsSupported);
    il2cpp::vm::InternalCalls::Add("HybridCLR.ProfilerApi::ResetAll()", (Il2CppMethodPointer)ResetAll);
    il2cpp::vm::InternalCalls::Add("HybridCLR.ProfilerApi::GetCounterCount()", (Il2CppMethodPointer)GetCounterCount);
    il2cpp::vm::InternalCalls::Add("HybridCLR.ProfilerApi::FillSnapshot(HybridCLR.ProfilerCounterValue[],System.Boolean)",
                                   (Il2CppMethodPointer)FillSnapshot);
    il2cpp::vm::InternalCalls::Add("HybridCLR.ProfilerApi::GetCounter(HybridCLR.ProfilerCounterId)", (Il2CppMethodPointer)GetCounter);
    il2cpp::vm::InternalCalls::Add("HybridCLR.ProfilerApi::GetCounterAux(HybridCLR.ProfilerCounterId)", (Il2CppMethodPointer)GetCounterAux);
    il2cpp::vm::InternalCalls::Add("HybridCLR.ProfilerApi::GetTimingExclusive(HybridCLR.ProfilerCounterId)",
                                   (Il2CppMethodPointer)GetTimingExclusive);
    il2cpp::vm::InternalCalls::Add("HybridCLR.ProfilerApi::CaptureSnapshotJson(System.Boolean)", (Il2CppMethodPointer)CaptureSnapshotJson);
}

bool ProfilerApi::IsSupported()
{
    return Profiler::IsSupported();
}

void ProfilerApi::ResetAll()
{
    Profiler::ResetAll();
}

int32_t ProfilerApi::GetCounterCount()
{
    return GetCounterDefCount();
}

void ProfilerApi::FillSnapshot(Il2CppArray* buffer, bool scanLive)
{
    if (!buffer)
        return;
    const int32_t len = (int32_t)il2cpp::vm::Array::GetLength(buffer);
    if (len <= 0)
        return;

    ProfilerCounterValue* dst = il2cpp_array_addr(buffer, ProfilerCounterValue, 0);
    int32_t count = len;
    Profiler::CaptureSnapshot(dst, &count, scanLive);
}

int64_t ProfilerApi::GetCounter(int32_t id)
{
    return Profiler::GetCounter((CounterId)id);
}

int64_t ProfilerApi::GetCounterAux(int32_t id)
{
    return Profiler::GetCounterAux((CounterId)id);
}

int64_t ProfilerApi::GetTimingExclusive(int32_t id)
{
    return Profiler::GetTimingExclusive((CounterId)id);
}

Il2CppString* ProfilerApi::CaptureSnapshotJson(bool scanLive)
{
    int32_t needed = Profiler::CaptureSnapshotJson(nullptr, 0, scanLive);
    if (needed <= 0)
        return il2cpp::vm::String::New("{}");
    std::vector<char> buf((size_t)needed + 16);
    int32_t written = Profiler::CaptureSnapshotJson(buf.data(), (int32_t)buf.size(), scanLive);
    if (written <= 0)
        return il2cpp::vm::String::New("{}");
    return il2cpp::vm::String::NewLen(buf.data(), (uint32_t)written);
}

} // namespace profiler
} // namespace hybridclr
