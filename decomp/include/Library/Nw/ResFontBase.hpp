#pragma once

#include "Types.hpp"

namespace nw { namespace font { class FontInformation; } }
namespace nw { namespace font { class Glyph; } }
namespace nw { namespace font { class ResFontBase; } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x18 bytes, as far as is known
class nw::font::ResFontBase
{
public:
    ResFontBase(); // 002CB888
    virtual ~ResFontBase(); // 002CC08C v00
    virtual s32 getWidth(); // 00343C48 v08
    virtual s32 getHeight(); // 00343C60 v0C
    virtual s32 getAscent(); // 00343C54 v10
    virtual s32 getDescent(); // 003438A8 v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 getLineFeed(); // 003438BC v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual s32 getCharWidth(s32 code); // 003438C8 v38
    virtual s32 getCharWidths(s32 code); // 003438E4 v3C
    virtual void getGlyph(nw::font::Glyph* glyph, s32 code); // 00343AC0 v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 getCharacterEncoding(); // 00343AA4 v48
    virtual s32 getBaselinePos(); // 00343A94 v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual s32 vf58() { return 0; } // never called: not in the game, v58
    virtual bool isLinearFilterEnabledAtSmall(); // 00343C38 v5C
    virtual bool isLinearFilterEnabledAtLarge(); // 00343C28 v60
    virtual s32 getTextureWrapFilterValue(); // 00343C20 v64
    virtual s32 getActiveSheetNum(); // 00343AB0 v68
    u16 findGlyphIndex(s32 code); // 00343978

    nw::ut::BinaryFileHeader* mFile; // 4
    nw::font::FontInformation* mFontInfo; // 8
    void* mDrawBuffer; // C
    s32 mWrapFilter; // 10
    u16 mLastCode; // 14
    u16 mLastGlyphIndex; // 16
};
