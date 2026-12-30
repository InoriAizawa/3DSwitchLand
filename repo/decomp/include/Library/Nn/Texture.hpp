#pragma once

#include "Types.hpp"

namespace nngx { class Texture; }

// What textures of all kinds have in common; mMemoryFlags holds the memory area and whether the data is copied (the upper half of the target that glTexImage2D gets).
// 0x34 bytes, as far as is known
class nngx::Texture
{
public:
    s32 mMagFilter; // 0
    s32 mMinFilter; // 4
    s32 mWrapS; // 8
    s32 mWrapT; // C
    u8 unk10[0x4];
    s32 mMinLod; // 14
    f32 mBorderColor[4]; // 18
    f32 mLodBias; // 28
    s32 mMemoryFlags; // 2C
    bool mIsMipmapGenerated; // 30
    u8 unk31[0x3];
};
