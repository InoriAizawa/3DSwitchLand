#pragma once

#include "Types.hpp"

namespace nw { namespace font { class Font; } }
namespace nw { namespace font { class TextureObject; } }

// 0x14 bytes, as far as is known
class nw::font::TextureObject
{
public:
    void set(u32 texture, nw::font::Font* font, void* image, s32 format, u16 width, u16 height); // 002CC534

    u32 mTexture; // 0
    nw::font::Font* mFont; // 4
    u32 mPhysicalAddress; // 8
    u16 mHeight; // C
    u16 mWidth; // E
    u8 mFormat; // 10
    u8 unk11[0x3];
};

namespace nw { namespace font { void loadTexture(u16 width, u16 height, s32 format, void* image, bool isLinearSmall, bool isLinearLarge); } } // 002CC398
