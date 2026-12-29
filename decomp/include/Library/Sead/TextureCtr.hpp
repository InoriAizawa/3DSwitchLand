#pragma once

#include "Library/Sead/Texture.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class TextureCtr; }

// 0x4 bytes, as far as is known
class sead::TextureCtr : public sead::Texture
{
public:
    SEAD_RTTI_OVERRIDE(sead::TextureCtr, sead::Texture);
    TextureCtr(); // 002D9CC8
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 getWidth() = 0; // v0C
    virtual s32 getHeight() = 0; // v10
    virtual u32 getAddress() = 0; // v14
    virtual s32 getFormat() = 0; // v18
    virtual s32 getMaxLevel() = 0; // v1C

};
