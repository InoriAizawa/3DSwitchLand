#include "Library/Crt/MemoryClear.hpp"

#include "Raw.hpp"
#include "Types.hpp"

void func_0028D1E8(void* a0, s32 a1)
{
    _memset_w(a0, a1, 0);
}

void _memset_w(void* dst, u32 size, s32 value)
{
    s32 restSize = (s32)size - 32;
    while ((u32)(restSize + 32) >= 32) {
        field<s32>(dst, 0x0) = value;
        field<s32>(dst, 0x4) = value;
        field<s32>(dst, 0x8) = value;
        field<s32>(dst, 0xC) = value;
        field<s32>(dst, 0x10) = value;
        field<s32>(dst, 0x14) = value;
        field<s32>(dst, 0x18) = value;
        field<s32>(dst, 0x1C) = value;
        dst = (u8*)dst + 0x20;
        restSize -= 32;
    }
    s32 restBits = restSize << 0x1C;
    s32 hasFourWords = (u32)restSize >> 4 & 1;
    if (hasFourWords != 0) {
        field<s32>(dst, 0x0) = value;
        field<s32>(dst, 0x4) = value;
        field<s32>(dst, 0x8) = value;
        field<s32>(dst, 0xC) = value;
        dst = (u8*)dst + 0x10;
    }
    if (restBits < 0) {
        field<s32>(dst, 0x0) = value;
        field<s32>(dst, 0x4) = value;
        dst = (u8*)dst + 0x8;
    }
    s32 hasOneWord = (u32)restBits >> 0x1E & 1;
    if (hasOneWord != 0) {
        field<s32>(dst, 0x0) = value;
        dst = (u8*)dst + 0x4;
    }
    if (restBits << 2 == 0) return;
    if (restBits << 2 < 0) {
        field<u16>(dst, 0x0) = value;
        dst = (u8*)dst + 0x2;
    }
    if ((restBits << 2 & 0x40000000) != 0) field<u8>(dst, 0x0) = value;
}
