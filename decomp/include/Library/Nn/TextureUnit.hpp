#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class TextureUnit; } }

// 0x1c bytes, as far as is known
class nn::gr::TextureUnit
{
public:
    void initialize(); // 0028DE44

    u32 mAddress; // 0
    u16 mWidth; // 4
    u16 mHeight; // 6
    u8 mFormat; // 8
    u8 mWrapT; // 9
    u8 mWrapS; // A
    u8 mMagFilter; // B
    u8 mMinFilter; // C
    u8 unkD[0x3];
    f32 mLodBias; // 10
    u8 mMinLevel; // 14
    u8 mMaxLevel; // 15
    u8 mBorderRed; // 16
    u8 mBorderGreen; // 17
    u8 mBorderBlue; // 18
    u8 mBorderAlpha; // 19
    u8 unk1A[0x2];
};
