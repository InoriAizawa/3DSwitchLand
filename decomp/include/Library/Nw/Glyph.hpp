#pragma once

#include "Types.hpp"

namespace nw { namespace font { class Glyph; } }
namespace nw { namespace font { class TextureObject; } }

// Where a letter lies on its sheet of letters, and how wide it is.
// 0x18 bytes, as far as is known
class nw::font::Glyph
{
public:
    Glyph(); // 002CC094

    void* mSheet; // 0
    s8 mLeft; // 4
    u8 mGlyphWidth; // 5
    s8 mCharWidth; // 6
    u8 mHeight; // 7
    u16 mSheetWidth; // 8
    u16 mSheetHeight; // A
    u16 mCellX; // C
    u16 mCellY; // E
    u16 mSheetFormat; // 10
    bool mIsSheetUpdated; // 12
    u8 unk13[0x1];
    nw::font::TextureObject* mTextureObject; // 14
};
