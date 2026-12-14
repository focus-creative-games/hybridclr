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

#include "InterpreterDefs.h"
#include "../utils/AtomicUtil.h"

#include "os/Atomic.h"

namespace hybridclr
{
namespace interp
{

class InterpMethodInfoPublish
{
  public:
    // Atomic load of MethodInfo::interpData as InterpMethodInfo*.
    IL2CPP_FORCE_INLINE static InterpMethodInfo* Load(const MethodInfo* method)
    {
        IL2CPP_ASSERT(method);
        return utils::AtomicUtil::LoadPointerAcquire(Slot(method));
    }

    IL2CPP_FORCE_INLINE static InterpMethodInfo* Acquire(const MethodInfo* method)
    {
        IL2CPP_ASSERT(method);
        InterpMethodInfo* imi = Load(method);
        return HYBRIDCLR_LIKELY(imi != nullptr) ? imi : AcquireSlow(method);
    }

    static InterpMethodInfo* AcquireSlow(const MethodInfo* method);

    // The metadata lock serializes construction. The slot is written once.
    static void Publish(const MethodInfo* method, InterpMethodInfo* imi)
    {
        IL2CPP_ASSERT(Load(method) == nullptr);
        il2cpp::os::Atomic::ExchangePointer(Slot(method), imi);
    }

  private:
    IL2CPP_FORCE_INLINE static InterpMethodInfo** Slot(const MethodInfo* method)
    {
        return reinterpret_cast<InterpMethodInfo**>(&const_cast<MethodInfo*>(method)->interpData);
    }
};

#define FAST_REQUIRE_INTERP_METHOD_INFO(method) ::hybridclr::interp::InterpMethodInfoPublish::Acquire(method)

} // namespace interp
} // namespace hybridclr

