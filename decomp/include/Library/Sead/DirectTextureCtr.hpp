#pragma once

#include "Library/Sead/TextureCtr.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class DirectTextureCtr; }

// 0x14 bytes
class sead::DirectTextureCtr : public sead::TextureCtr
{
public:
    SEAD_RTTI_OVERRIDE(sead::DirectTextureCtr, sead::TextureCtr);
    DirectTextureCtr(); // 00249910
    virtual s32 getWidth(); // 0036E024 v0C
    virtual s32 getHeight(); // 0036E02C v10
    virtual u32 getAddress(); // 0036DFD0 v14
    virtual s32 getFormat(); // 0036DFC0 v18
    virtual s32 getMaxLevel(); // 0036DFC8 v1C

    s32 mWidth; // 4
    s32 mHeight; // 8
    u32 mAddress; // C
    u8 mFormat; // 10
    u8 mMaxLevel; // 11
    u8 unk12[0x2];
};
