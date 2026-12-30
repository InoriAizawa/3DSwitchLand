#include "Library/Crt/Memory.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void _memset(void* dst, u32 size, s32 value)
{
    if (size < 4) {
        s32 hasTwoBytes = size >> 1 & 1;
        if (hasTwoBytes != 0) {
            field<u8>(dst, 0x0) = value;
            field<u8>(dst, 0x1) = value;
            dst = (u8*)dst + 0x2;
        }
        if ((s32)(size << 0x1F) < 0) field<u8>(dst, 0x0) = value;
        return;
    }
    s32 misalignment = (s32)dst & 3;
    if (misalignment == 0) {
        _memset_w(dst, size, value);
        return;
    }
    if (4 - misalignment != 2) {
        field<u8>(dst, 0x0) = value;
        dst = (u8*)dst + 0x1;
    }
    if (4 - misalignment >= 2) {
        field<u16>(dst, 0x0) = value;
        dst = (u8*)dst + 0x2;
    }
    _memset_w(dst, size - (4 - misalignment), value);
}

void memmove(void* dst, void* src, u32 size)
{
    if (dst < src || size <= (u32)dst - (u32)src) {
        __aeabi_memcpy(dst, src, size);
        return;
    }

    // The two overlap: from the end to the start.
    u8* to = (u8*)dst + size;
    const u8* from = (u8*)src + size;
    if (size > 3) {
        for (; ((u32)to & 3) != 0; --size) *--to = *--from;
        if (((u32)from & 3) == 0) {
            copyWordsBackward(to, (void*)from, size);
            return;
        }
        for (; size >= 4; size -= 4) {
            to -= 4;
            from -= 4;
            copy<1>(to, from);
        }
    }
    for (; size != 0; --size) *--to = *--from;
}
