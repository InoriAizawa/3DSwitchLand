#pragma once

#include "Library/Nw/Color8.hpp"
#include "Math/Vector.hpp"

namespace nw { namespace font { class TextWriterVertex; } }

// 0x14 bytes, as far as is known
class nw::font::TextWriterVertex
{
public:
    TextWriterVertex(); // 002CC570

    sead::Vector2f mPosition; // 0
    nw::ut::Color8 mColor; // 8
    sead::Vector2f mTexCoord; // C
};
