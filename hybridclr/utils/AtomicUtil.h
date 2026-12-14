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

#include "Baselib.h"
#include "C/Baselib_Atomic_TypeSafe.h"

namespace hybridclr
{
namespace utils
{

class AtomicUtil
{
  public:
    static FORCE_INLINE bool CompareExchangeStrongRelaxed(int64_t* obj, int64_t* expected, int64_t value)
    {
        return Baselib_atomic_compare_exchange_strong_64_relaxed_relaxed(obj, expected, value);
    }

    static FORCE_INLINE int32_t FetchAddRelaxed(int32_t* obj, int32_t value)
    {
        return Baselib_atomic_fetch_add_32_relaxed(obj, value);
    }

    static FORCE_INLINE int64_t FetchAddRelaxed(int64_t* obj, int64_t value)
    {
        return Baselib_atomic_fetch_add_64_relaxed(obj, value);
    }

    static FORCE_INLINE int8_t LoadRelaxed(const int8_t* obj)
    {
        return Baselib_atomic_load_8_relaxed(obj);
    }

    static FORCE_INLINE int16_t LoadRelaxed(const int16_t* obj)
    {
        return Baselib_atomic_load_16_relaxed(obj);
    }

    static FORCE_INLINE int32_t LoadRelaxed(const int32_t* obj)
    {
        return Baselib_atomic_load_32_relaxed(obj);
    }

    static FORCE_INLINE int64_t LoadAcquire(const int64_t* obj)
    {
        return Baselib_atomic_load_64_acquire(obj);
    }

    static FORCE_INLINE uint32_t LoadAcquire(const uint32_t* obj)
    {
        return static_cast<uint32_t>(Baselib_atomic_load_32_acquire(reinterpret_cast<const int32_t*>(obj)));
    }

    static FORCE_INLINE int64_t LoadRelaxed(const int64_t* obj)
    {
        return Baselib_atomic_load_64_relaxed(obj);
    }

    template<typename T>
    static FORCE_INLINE T* LoadPointerAcquire(T* const* slot)
    {
        return reinterpret_cast<T*>(Baselib_atomic_load_ptr_acquire(reinterpret_cast<const intptr_t*>(slot)));
    }

    static FORCE_INLINE void StoreRelaxed(int16_t* obj, int16_t value)
    {
        Baselib_atomic_store_16_relaxed(obj, value);
    }

    static FORCE_INLINE void StoreRelaxed(int32_t* obj, int32_t value)
    {
        Baselib_atomic_store_32_relaxed(obj, value);
    }

    static FORCE_INLINE void StoreRelaxed(int64_t* obj, int64_t value)
    {
        Baselib_atomic_store_64_relaxed(obj, value);
    }

    static FORCE_INLINE void StoreRelease(int64_t* obj, int64_t value)
    {
        Baselib_atomic_store_64_release(obj, value);
    }
};

} // namespace utils
} // namespace hybridclr
