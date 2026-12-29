#pragma once

#include "Types.hpp"

// A picture in memory that a Mii is drawn into.
// 0x14 bytes, as far as is known
class MiiTexture
{
public:
    MiiTexture(s32 width, s32 height, s32 format, u32 backgroundColor); // 001C73CC

    void* mBuffer; // 0
    u8 mFormat; // 4
    u8 unk5[0x3];
    s32 mWidth; // 8
    s32 mHeight; // C
    u32 mBackgroundColor; // 10
};
