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
#include <cstddef>
#include "il2cpp-config.h"

namespace hybridclr
{
namespace utils
{

template <typename T>
class Span
{
  private:
    T* ptr;
    size_t len;

  public:
    Span() : ptr(nullptr), len(0)
    {
    }

    Span(T* p, size_t n) : ptr(p), len(n)
    {
    }

    T* data() const noexcept
    {
        return ptr;
    }

    size_t size() const noexcept
    {
        return len;
    }

    bool empty() const noexcept
    {
        return len == 0;
    }

    T& operator[](size_t i) const
    {
        IL2CPP_ASSERT(i < len);
        return ptr[i];
    }

    T* begin() const noexcept
    {
        return ptr;
    }

    T* end() const noexcept
    {
        return ptr + len;
    }
};
} // namespace utils
} // namespace hybridclr
