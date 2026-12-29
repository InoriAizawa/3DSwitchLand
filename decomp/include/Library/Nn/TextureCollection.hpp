#pragma once

#include "Types.hpp"

namespace nngx { class TextureCollection; }

// The textures and lookup tables that are bound together with it.
// 0x9c bytes, as far as is known
class nngx::TextureCollection
{
public:
    s32 mId; // 0
    s32 mTextures2D[3]; // 4
    s32 mTexturesCube[3]; // 10
    s32 mLuts[32]; // 1C
};
