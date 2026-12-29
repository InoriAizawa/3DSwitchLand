#pragma once

#include "Library/Nw/CharWidths.hpp"
#include "Types.hpp"

namespace nw { namespace font { class FontCodeMap; } }
namespace nw { namespace font { class FontInformation; } }
namespace nw { namespace font { class FontTextureGlyph; } }
namespace nw { namespace font { class FontWidth; } }

// 0x18 bytes, as far as is known
class nw::font::FontInformation
{
public:
    u8 mFontType; // 0
    s8 mLineFeed; // 1
    u16 mAlterCharIndex; // 2
    nw::font::CharWidths mDefaultWidths; // 4
    u8 mEncoding; // 7
    nw::font::FontTextureGlyph* mGlyph; // 8
    nw::font::FontWidth* mWidths; // C
    nw::font::FontCodeMap* mCodeMaps; // 10
    u8 mHeight; // 14
    u8 mWidth; // 15
    u8 mAscent; // 16
    u8 unk17[0x1];
};
