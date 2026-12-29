#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class TextureFlipInfo; } }

// The texture coordinates of the corners for one way of flipping a window frame's texture, and which of the two (u, v) runs along the piece's width and which along its height.
// 0xa bytes, as far as is known
class nw::lyt::TextureFlipInfo
{
public:
    u8 mLeftTop[2]; // 0
    u8 mRightTop[2]; // 2
    u8 mLeftBottom[2]; // 4
    u8 mRightBottom[2]; // 6
    u8 mXIndex; // 8
    u8 mYIndex; // 9
};
