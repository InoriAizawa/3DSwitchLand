#pragma once

#include "Types.hpp"

namespace nw { namespace font { class FontTextureGlyph; } }

// 0x18 bytes, as far as is known
class nw::font::FontTextureGlyph
{
public:
    u8 mCellWidth; // 0
    u8 mCellHeight; // 1
    s8 mBaselinePos; // 2
    u8 mMaxCharWidth; // 3
    s32 mSheetSize; // 4
    u16 mSheetNum; // 8
    u16 mSheetFormat; // A
    u16 mCellNumPerRow; // C
    u16 mCellNumPerColumn; // E
    u16 mSheetWidth; // 10
    u16 mSheetHeight; // 12
    u8* mSheetImage; // 14
};
