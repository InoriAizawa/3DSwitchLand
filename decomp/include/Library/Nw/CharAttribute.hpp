#pragma once

#include "Library/Nw/Color8.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace font { class CharAttribute; } }
namespace nw { namespace font { class TextureObject; } }

// One letter of a string that is drawn from prepared commands.
// 0x2c bytes, as far as is known
class nw::font::CharAttribute
{
public:
    sead::Vector2f mSize; // 0
    sead::Vector2f mPosition; // 8
    nw::ut::Color8 mColors[2]; // 10
    f32 mTexCoordLeft; // 18
    f32 mTexCoordTop; // 1C
    f32 mTexCoordRight; // 20
    f32 mTexCoordBottom; // 24
    nw::font::TextureObject* mTextureObject; // 28
};
