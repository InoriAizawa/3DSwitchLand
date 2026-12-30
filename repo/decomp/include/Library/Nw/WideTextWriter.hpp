#pragma once

#include "Library/Nw/Color8.hpp"
#include "Types.hpp"

namespace nw { namespace font { class DispStringBuffer; } }
namespace nw { namespace font { class Font; } }
namespace nw { namespace font { class Glyph; } }
namespace nw { namespace font { class TextWriterResource; } }
namespace nw { namespace font { class WideTagProcessorBase; } }
namespace nw { namespace font { class WideTextWriter; } }
namespace nw { namespace ut { class Rect; } }

// Prints a string in a font with the scale, colors and spacing it is set to.
// 0x64 bytes, as far as is known
class nw::font::WideTextWriter
{
public:
    WideTextWriter(); // 00394E00
    f32 printImpl(u16* string, s32 length); // 003948E4
    f32 adjustCursor(f32* originX, f32* originY, u16* string, s32 length); // 003946B4
    void calcStringRect(nw::ut::Rect* rect, u16* string, s32 length); // 00244250
    f32 calcStringWidth(u16* string, s32 length); // 00244AC4
    f32 getFontAscent(); // 00244A98
    f32 getFontDescent(); // 00343840
    f32 getFontHeight(); // 00244224
    f32 getLineHeight(); // 0039D034
    void updateVertexColor(); // 0024415C
    void printLetter(s32 letter); // 002CA2AC
    nw::font::WideTextWriter* destroy(); // 002CA49C
    bool calcLineRect(nw::ut::Rect* rect, u16** string, s32 length); // 00205654
    void printGlyph(const nw::font::Glyph& glyph, f32 x); // 002C9E60
    void resetDisplayString(); // 002CA114
    void setFontSize(f32 width, f32 height); // 002CA12C
    void useDisplayString(); // 002CA188
    static nw::font::DispStringBuffer* initDispStringBuffer(void* memory, s32 charNum); // 002CA26C
    static s32 getDispStringBufferSize(s32 charNum); // 002CA27C
    void initCharWriter(); // 002CA37C
    f32 getFontWidth(); // 002409B4
    f32 calcLineWidth(u16* string, s32 length, u16* a3); // 00394864
    f32 print(u16* string, s32 length); // 00244A34

    nw::ut::Color8 mColorMappingMin; // 0
    nw::ut::Color8 mColorMappingMax; // 4
    nw::ut::Color8 mVertexColors[4]; // 8
    nw::ut::Color8 mTextColors[2]; // 18
    u8 mGradationMode; // 20
    u8 unk21[0x3];
    f32 mScaleX; // 24
    f32 mScaleY; // 28
    f32 mCursorX; // 2C
    f32 mCursorY; // 30
    f32 mCursorZ; // 34
    f32 mFixedWidth; // 38
    nw::font::Font* mFont; // 3C
    nw::font::TextWriterResource* mResource; // 40
    nw::font::DispStringBuffer* mDisplayString; // 44
    bool mIsWidthFixed; // 48
    u8 mAlpha; // 49
    u8 unk4A[0x2];
    f32 mWidthLimit; // 4C
    f32 mCharSpace; // 50
    f32 mLineSpace; // 54
    s32 mTabWidth; // 58
    u32 mDrawFlags; // 5C
    nw::font::WideTagProcessorBase* mTagProcessor; // 60
};
