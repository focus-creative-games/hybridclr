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

#include "TemporaryMemoryArena.h"
#include "../profiler/Profiler.h"

namespace hybridclr
{
namespace interp
{

TemporaryMemoryArena::Block TemporaryMemoryArena::AllocBlock(size_t size)
{
    void* data = HYBRIDCLR_MALLOC(size);
    HYBRIDCLR_INTERNAL_PROFILER_RECORD_ALLOC(profiler::MemoryTag::TransformArena, (int64_t)size);
    HYBRIDCLR_INTERNAL_PROFILER_ADD_MONOTONIC(profiler::CounterId::ArenaAllocCount, 1);
    return {data, size};
}

void TemporaryMemoryArena::Begin()
{
    IL2CPP_ASSERT(_buf == nullptr);
    IL2CPP_ASSERT(_size == 0);
    IL2CPP_ASSERT(_pos == 0);
    RequireSize(kMinBlockSize);
}

void TemporaryMemoryArena::End()
{
    while (_destructors)
    {
        Destructor* entry = _destructors;
        _destructors = entry->next;
        entry->destroy(entry->object);
    }
    if (_buf)
    {
        HYBRIDCLR_INTERNAL_PROFILER_RECORD_FREE(profiler::MemoryTag::TransformArena, (int64_t)_size);
        HYBRIDCLR_FREE(_buf);
        //_buf = nullptr;
        //_size = _pos = 0;
    }
    for (auto& block : _useOuts)
    {
        HYBRIDCLR_INTERNAL_PROFILER_RECORD_FREE(profiler::MemoryTag::TransformArena, (int64_t)block.size);
        HYBRIDCLR_FREE(block.data);
    }
}
} // namespace interp
} // namespace hybridclr