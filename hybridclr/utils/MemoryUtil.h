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
#include <cstring>

#include "../CommonDef.h"

namespace hybridclr
{
namespace utils
{

class MemoryUtil
{
  public:
    // Round `value` up to a multiple of `alignment`. `alignment` must be a power of two.
    static inline size_t AlignUp(size_t value, size_t alignment)
    {
        IL2CPP_ASSERT(alignment != 0 && (alignment & (alignment - 1)) == 0);
        return (value + alignment - 1) & ~(alignment - 1);
    }

    template <typename T>
    static T UnalignedRead(const void* src)
    {
        T value;
        std::memcpy(&value, src, sizeof(T));
        return value;
    }

    template <typename T>
    static void UnalignedWrite(void* dst, T value)
    {
        std::memcpy(dst, &value, sizeof(T));
    }

    static inline void Copy1(void* dst, void* src)
    {
        *(uint8_t*)dst = *(uint8_t*)src;
    }

    static inline void Copy2(void* dst, void* src)
    {
        *(uint16_t*)dst = *(uint16_t*)src;
    }

    static inline void Copy4(void* dst, void* src)
    {
        *(uint32_t*)dst = *(uint32_t*)src;
    }

    // Non-overlapping fast path (Ldfld/Stfld/Ldsfld/Stsfld, LdLoc/StLoc, ...).
    // dst/src must not overlap — no direction branch.
    static inline void CopyNoOverlap8(void* dst, void* src)
    {
        *(uint64_t*)dst = *(uint64_t*)src;
    }

    static inline void CopyNoOverlap12(void* dst, void* src)
    {
        *(uint64_t*)dst = *(uint64_t*)src;
        *(uint32_t*)((byte*)dst + 8) = *(uint32_t*)((byte*)src + 8);
    }

    static inline void CopyNoOverlap16(void* dst, void* src)
    {
        *(uint64_t*)dst = *(uint64_t*)src;
        *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
    }

    static inline void CopyNoOverlap20(void* dst, void* src)
    {
        *(uint64_t*)dst = *(uint64_t*)src;
        *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
        *(uint32_t*)((byte*)dst + 16) = *(uint32_t*)((byte*)src + 16);
    }

    static inline void CopyNoOverlap24(void* dst, void* src)
    {
        *(uint64_t*)dst = *(uint64_t*)src;
        *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
        *(uint64_t*)((byte*)dst + 16) = *(uint64_t*)((byte*)src + 16);
    }

    static inline void CopyNoOverlap28(void* dst, void* src)
    {
        *(uint64_t*)dst = *(uint64_t*)src;
        *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
        *(uint64_t*)((byte*)dst + 16) = *(uint64_t*)((byte*)src + 16);
        *(uint32_t*)((byte*)dst + 24) = *(uint32_t*)((byte*)src + 24);
    }

    static inline void CopyNoOverlap32(void* dst, void* src)
    {
        *(uint64_t*)dst = *(uint64_t*)src;
        *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
        *(uint64_t*)((byte*)dst + 16) = *(uint64_t*)((byte*)src + 16);
        *(uint64_t*)((byte*)dst + 24) = *(uint64_t*)((byte*)src + 24);
    }

    // May-overlap path (Ldvfld / future Stvfld): direction-aware chunk copies.
    // Prefer std::memmove when unaligned+overlap both matter on strict-align targets.
    static inline void Copy8(void* dst, void* src)
    {
        CopyNoOverlap8(dst, src);
    }

    static inline void Copy12(void* dst, void* src)
    {
        if (dst <= src)
        {
            *(uint64_t*)dst = *(uint64_t*)src;
            *(uint32_t*)((byte*)dst + 8) = *(uint32_t*)((byte*)src + 8);
        }
        else
        {
            *(uint32_t*)((byte*)dst + 8) = *(uint32_t*)((byte*)src + 8);
            *(uint64_t*)dst = *(uint64_t*)src;
        }
    }

    static inline void Copy16(void* dst, void* src)
    {
        if (dst <= src)
        {
            *(uint64_t*)dst = *(uint64_t*)src;
            *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
        }
        else
        {
            *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
            *(uint64_t*)dst = *(uint64_t*)src;
        }
    }

    static inline void Copy20(void* dst, void* src)
    {
        if (dst <= src)
        {
            *(uint64_t*)dst = *(uint64_t*)src;
            *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
            *(uint32_t*)((byte*)dst + 16) = *(uint32_t*)((byte*)src + 16);
        }
        else
        {
            *(uint32_t*)((byte*)dst + 16) = *(uint32_t*)((byte*)src + 16);
            *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
            *(uint64_t*)dst = *(uint64_t*)src;
        }
    }

    static inline void Copy24(void* dst, void* src)
    {
        if (dst <= src)
        {
            *(uint64_t*)dst = *(uint64_t*)src;
            *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
            *(uint64_t*)((byte*)dst + 16) = *(uint64_t*)((byte*)src + 16);
        }
        else
        {
            *(uint64_t*)((byte*)dst + 16) = *(uint64_t*)((byte*)src + 16);
            *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
            *(uint64_t*)dst = *(uint64_t*)src;
        }
    }

    static inline void Copy28(void* dst, void* src)
    {
        if (dst <= src)
        {
            *(uint64_t*)dst = *(uint64_t*)src;
            *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
            *(uint64_t*)((byte*)dst + 16) = *(uint64_t*)((byte*)src + 16);
            *(uint32_t*)((byte*)dst + 24) = *(uint32_t*)((byte*)src + 24);
        }
        else
        {
            *(uint32_t*)((byte*)dst + 24) = *(uint32_t*)((byte*)src + 24);
            *(uint64_t*)((byte*)dst + 16) = *(uint64_t*)((byte*)src + 16);
            *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
            *(uint64_t*)dst = *(uint64_t*)src;
        }
    }

    static inline void Copy32(void* dst, void* src)
    {
        if (dst <= src)
        {
            *(uint64_t*)dst = *(uint64_t*)src;
            *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
            *(uint64_t*)((byte*)dst + 16) = *(uint64_t*)((byte*)src + 16);
            *(uint64_t*)((byte*)dst + 24) = *(uint64_t*)((byte*)src + 24);
        }
        else
        {
            *(uint64_t*)((byte*)dst + 24) = *(uint64_t*)((byte*)src + 24);
            *(uint64_t*)((byte*)dst + 16) = *(uint64_t*)((byte*)src + 16);
            *(uint64_t*)((byte*)dst + 8) = *(uint64_t*)((byte*)src + 8);
            *(uint64_t*)dst = *(uint64_t*)src;
        }
    }

    // Non-overlapping + maybe unaligned (Ldfld8 / Stfld12 / Ldsfld*, not *Aligned).
#if SUPPORT_MEMORY_NOT_ALIGMENT_ACCESS
    static inline void UnalignedCopyNoOverlap8(void* dst, void* src)
    {
        CopyNoOverlap8(dst, src);
    }

    static inline void UnalignedCopyNoOverlap12(void* dst, void* src)
    {
        CopyNoOverlap12(dst, src);
    }

    static inline void UnalignedCopyNoOverlap16(void* dst, void* src)
    {
        CopyNoOverlap16(dst, src);
    }

    static inline void UnalignedCopyNoOverlap20(void* dst, void* src)
    {
        CopyNoOverlap20(dst, src);
    }

    static inline void UnalignedCopyNoOverlap24(void* dst, void* src)
    {
        CopyNoOverlap24(dst, src);
    }

    static inline void UnalignedCopyNoOverlap28(void* dst, void* src)
    {
        CopyNoOverlap28(dst, src);
    }

    static inline void UnalignedCopyNoOverlap32(void* dst, void* src)
    {
        CopyNoOverlap32(dst, src);
    }
#else
    static inline void UnalignedCopyNoOverlap8(void* dst, void* src)
    {
        std::memcpy(dst, src, 8);
    }

    static inline void UnalignedCopyNoOverlap12(void* dst, void* src)
    {
        std::memcpy(dst, src, 12);
    }

    static inline void UnalignedCopyNoOverlap16(void* dst, void* src)
    {
        std::memcpy(dst, src, 16);
    }

    static inline void UnalignedCopyNoOverlap20(void* dst, void* src)
    {
        std::memcpy(dst, src, 20);
    }

    static inline void UnalignedCopyNoOverlap24(void* dst, void* src)
    {
        std::memcpy(dst, src, 24);
    }

    static inline void UnalignedCopyNoOverlap28(void* dst, void* src)
    {
        std::memcpy(dst, src, 28);
    }

    static inline void UnalignedCopyNoOverlap32(void* dst, void* src)
    {
        std::memcpy(dst, src, 32);
    }
#endif

    // May be unaligned and/or overlapping. Never forward to *NoOverlap*.
#if SUPPORT_MEMORY_NOT_ALIGMENT_ACCESS
    static inline void UnalignedCopy8(void* dst, void* src)
    {
        Copy8(dst, src);
    }

    static inline void UnalignedCopy12(void* dst, void* src)
    {
        Copy12(dst, src);
    }

    static inline void UnalignedCopy16(void* dst, void* src)
    {
        Copy16(dst, src);
    }

    static inline void UnalignedCopy20(void* dst, void* src)
    {
        Copy20(dst, src);
    }

    static inline void UnalignedCopy24(void* dst, void* src)
    {
        Copy24(dst, src);
    }

    static inline void UnalignedCopy28(void* dst, void* src)
    {
        Copy28(dst, src);
    }

    static inline void UnalignedCopy32(void* dst, void* src)
    {
        Copy32(dst, src);
    }
#else
    static inline void UnalignedCopy8(void* dst, void* src)
    {
        std::memmove(dst, src, 8);
    }

    static inline void UnalignedCopy12(void* dst, void* src)
    {
        std::memmove(dst, src, 12);
    }

    static inline void UnalignedCopy16(void* dst, void* src)
    {
        std::memmove(dst, src, 16);
    }

    static inline void UnalignedCopy20(void* dst, void* src)
    {
        std::memmove(dst, src, 20);
    }

    static inline void UnalignedCopy24(void* dst, void* src)
    {
        std::memmove(dst, src, 24);
    }

    static inline void UnalignedCopy28(void* dst, void* src)
    {
        std::memmove(dst, src, 28);
    }

    static inline void UnalignedCopy32(void* dst, void* src)
    {
        std::memmove(dst, src, 32);
    }
#endif

    static inline void CopyBySize(void* dst, void* src, uint32_t size)
    {
        switch (size)
        {
        case 1:
            Copy1(dst, src);
            break;
        default:
            std::memmove(dst, src, size);
            break;
        }
    }

    static inline void InitDefault1(void* dst)
    {
        *(uint8_t*)dst = 0;
    }

    static inline void InitDefault2(void* dst)
    {
        *(uint16_t*)dst = 0;
    }

    static inline void InitDefault4(void* dst)
    {
        *(uint32_t*)dst = 0;
    }

    static inline void InitDefault8(void* dst)
    {
        *(uint64_t*)dst = 0;
    }

    static inline void InitDefault12(void* dst)
    {
        int32_t* p = (int32_t*)dst;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
    }

    static inline void InitDefault16(void* dst)
    {
        *(uint64_t*)dst = 0;
        *(uint64_t*)((byte*)dst + 8) = 0;
    }

    static inline void InitDefault20(void* dst)
    {
        int32_t* p = (int32_t*)dst;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
    }

    static inline void InitDefault24(void* dst)
    {
        *(uint64_t*)dst = 0;
        *(uint64_t*)((byte*)dst + 8) = 0;
        *(uint64_t*)((byte*)dst + 16) = 0;
    }

    static inline void InitDefault28(void* dst)
    {
        int32_t* p = (int32_t*)dst;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
    }

    static inline void InitDefault32(void* dst)
    {
        *(uint64_t*)dst = 0;
        *(uint64_t*)((byte*)dst + 8) = 0;
        *(uint64_t*)((byte*)dst + 16) = 0;
        *(uint64_t*)((byte*)dst + 24) = 0;
    }

    static inline void InitDefaultN(void* dst, size_t size)
    {
        std::memset(dst, 0, size);
    }

    static void* CopyBytes(const void* src, size_t length);
};

} // namespace utils
} // namespace hybridclr
