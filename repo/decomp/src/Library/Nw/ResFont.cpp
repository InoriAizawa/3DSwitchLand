#include "Library/Nw/Glyph.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Nw/CharWidths.hpp"
#include "Library/Nw/FontCodeMap.hpp"
#include "Library/Nw/FontInformation.hpp"
#include "Library/Nw/FontTextureGlyph.hpp"
#include "Library/Nw/FontWidth.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/ResFont.hpp"
#include "Library/Nw/ResFontBase.hpp"
#include "Library/Nw/TextureObject.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::ut::BinaryFileHeader* nw::font::ResFont::removeResource()
{
    s32 texture;
    void* drawBuffer = mDrawBuffer;
    if (drawBuffer) {
        s32 activeSheetNum = getActiveSheetNum();
        for (s32 i = 0; i < activeSheetNum; i++) {
            s32 objectOffset = i * 5;
            s32 textureName = field<s32>(drawBuffer, objectOffset * 4);
            texture = textureName;
            if (textureName != 0) {
                glDeleteTextures(1, &texture);
                field<s32>(drawBuffer, objectOffset * 4) = 0;
            }
        }
        mDrawBuffer = NULL;
    }
    nw::ut::BinaryFileHeader* file = mFile;
    mFile = NULL;
    mFontInfo = NULL;
    return file;
}

nw::font::ResFontBase::ResFontBase()
{
    mFile = NULL;
    mFontInfo = NULL;
    mDrawBuffer = NULL;
    mLastCode = 0;
    mLastGlyphIndex = -1;
    mWrapFilter = 6;
}

nw::font::ResFont::ResFont()
{

}

nw::font::ResFont::~ResFont()
{
    if (mFile) removeResource();
}

s32 nw::font::ResFontBase::getDescent()
{
    nw::font::FontInformation* fontInfo = mFontInfo;
    return fontInfo->mHeight - fontInfo->mAscent;
}

s32 nw::font::ResFontBase::getLineFeed()
{
    return mFontInfo->mLineFeed;
}

s32 nw::font::ResFontBase::getCharWidth(s32 code)
{
    return getCharWidths(code) << 8 >> 0x18;
}

// Returns the three bytes of a CharWidths.
s32 nw::font::ResFontBase::getCharWidths(s32 code)
{
    s32 result[1];
    nw::font::CharWidths* charWidths;
    s32 glyphIndex = findGlyphIndex(code);
    nw::font::FontInformation* fontInfo = mFontInfo;
    nw::font::FontWidth* widths = fontInfo->mWidths;
    if (glyphIndex - 0xFF00 == 0xFF) glyphIndex = mFontInfo->mAlterCharIndex;
    if (widths) {
        while (widths->mIndexBegin > (u32)glyphIndex || widths->mIndexEnd < (u32)glyphIndex) {
            widths = widths->mNext;
            if (!widths) goto L1A;
        }
        s32 widthIndex = glyphIndex - widths->mIndexBegin;
        charWidths = &widths->mTable[widthIndex];
        goto L1B;
    }
L1A:;
    charWidths = &fontInfo->mDefaultWidths;
L1B:;
    field<u8>(result, 0x0) = (u8)charWidths->mLeft;
    field<u8>(result, 0x1) = charWidths->mGlyphWidth;
    field<u8>(result, 0x2) = (u8)charWidths->mCharWidth;
    return field<u16>(result, 0x0) | field<u8>(result, 0x2) << 16;
}

// Keeps the last letter that was asked for. 0xFFFF when the font doesn't have it.
u16 nw::font::ResFontBase::findGlyphIndex(s32 code)
{
    s32 scanEntry;
    if (mLastCode == code) return mLastGlyphIndex;
    mLastCode = code;
    s32 glyphIndex = 0xFFFF;
    nw::font::FontCodeMap* codeMaps = mFontInfo->mCodeMaps;
    if (codeMaps) {
        while (codeMaps->mCodeBegin > (u32)code || codeMaps->mCodeEnd < (u32)code) {
            codeMaps = codeMaps->mNext;
            if (!codeMaps) goto L42;
        }
        u16 mappingMethod = codeMaps->mMappingMethod;
        if (mappingMethod == 0) {
            glyphIndex = (u16)(code - codeMaps->mCodeBegin + codeMaps->mMapInfo[0]);
        } else if (mappingMethod == 1) {
            glyphIndex = codeMaps->mMapInfo[code + codeMaps->mCodeBegin * -1];
        } else if (mappingMethod == 2) {
            s32 scanBegin = (s32)((u8*)codeMaps + 0xE);
            s32 scanEnd = (s32)((u8*)codeMaps + codeMaps->mMapInfo[0] * 4 + 0xA);
            if ((u32)scanBegin <= (u32)scanEnd) {
                for (;;) {
                    s32 scanNum = scanEnd - scanBegin >> 2;
                    scanEntry = scanBegin + ((s32)(scanNum + ((u32)scanNum >> 0x1F)) >> 1 << 2);
                    u16 scanCode = field<u16>(scanEntry, 0x0);
                    if (scanCode < (u32)code) {
                        scanBegin = scanEntry + 4;
                    } else {
                        if (scanCode <= (u32)code) break;
                        scanEnd = scanEntry - 4;
                    }
                    if ((u32)scanBegin > (u32)scanEnd) goto L3B;
                }
                glyphIndex = field<u16>(scanEntry, 0x2);
            }
        }
    L3B:;
        mLastGlyphIndex = glyphIndex;
        return (u16)glyphIndex;
    }
L42:;
    mLastGlyphIndex = glyphIndex;
    return glyphIndex;
}

s32 nw::font::ResFontBase::getBaselinePos()
{
    return mFontInfo->mGlyph->mBaselinePos;
}

s32 nw::font::ResFontBase::getCharacterEncoding()
{
    return mFontInfo->mEncoding;
}

s32 nw::font::ResFontBase::getActiveSheetNum()
{
    return mFontInfo->mGlyph->mSheetNum;
}

void nw::font::ResFontBase::getGlyph(nw::font::Glyph* glyph, s32 code)
{
    nw::font::CharWidths* charWidths;
    s32 glyphIndex = findGlyphIndex(code);
    if (glyphIndex - 0xFF00 == 0xFF) glyphIndex = mFontInfo->mAlterCharIndex;
    s32 drawGlyphIndex = glyphIndex;
    nw::font::FontTextureGlyph* textureGlyph = mFontInfo->mGlyph;
    s32 sheetIndex = (u32)glyphIndex / (u32)(textureGlyph->mCellNumPerRow * textureGlyph->mCellNumPerColumn);
    glyph->mSheet = &textureGlyph->mSheetImage[textureGlyph->mSheetSize * sheetIndex];
    nw::font::FontInformation* fontInfo = mFontInfo;
    nw::font::FontWidth* widths = fontInfo->mWidths;
    if (widths) {
        while (widths->mIndexBegin > (u32)drawGlyphIndex || widths->mIndexEnd < (u32)drawGlyphIndex) {
            widths = widths->mNext;
            if (!widths) goto L31;
        }
        s32 widthIndex = drawGlyphIndex - widths->mIndexBegin;
        charWidths = &widths->mTable[widthIndex];
        goto L32;
    }
L31:;
    charWidths = &fontInfo->mDefaultWidths;
L32:;
    glyph->mLeft = (u8)charWidths->mLeft;
    glyph->mGlyphWidth = charWidths->mGlyphWidth;
    glyph->mCharWidth = (u8)charWidths->mCharWidth;
    void* drawBuffer = mDrawBuffer;
    glyph->mTextureObject = drawBuffer ? (nw::font::TextureObject*)((u8*)drawBuffer + sheetIndex * 20) : NULL;
    u16 cellNumPerRow = textureGlyph->mCellNumPerRow;
    s32 cellIndex = (u32)drawGlyphIndex % (u32)(cellNumPerRow * textureGlyph->mCellNumPerColumn);
    s32 cellOffsetX = (textureGlyph->mCellWidth + 1) * ((u32)cellIndex % cellNumPerRow);
    u8 cellHeight = textureGlyph->mCellHeight;
    glyph->mHeight = cellHeight;
    glyph->mSheetFormat = textureGlyph->mSheetFormat;
    glyph->mSheetWidth = textureGlyph->mSheetWidth;
    glyph->mSheetHeight = textureGlyph->mSheetHeight;
    glyph->mCellX = cellOffsetX + 1;
    glyph->mCellY = (s32)((cellHeight + 1) * ((u32)cellIndex / cellNumPerRow)) + 1;
}

s32 nw::font::ResFontBase::getTextureWrapFilterValue()
{
    return mWrapFilter;
}

bool nw::font::ResFontBase::isLinearFilterEnabledAtLarge()
{
    return (u32)(mWrapFilter & 2) >> 1;
}

bool nw::font::ResFontBase::isLinearFilterEnabledAtSmall()
{
    return (u32)(mWrapFilter & 4) >> 2;
}

s32 nw::font::ResFontBase::getWidth()
{
    return mFontInfo->mWidth;
}

s32 nw::font::ResFontBase::getAscent()
{
    return mFontInfo->mAscent;
}

s32 nw::font::ResFontBase::getHeight()
{
    return mFontInfo->mHeight;
}
