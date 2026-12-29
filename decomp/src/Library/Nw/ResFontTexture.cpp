#include "Library/Cfl/CflShape.hpp"
#include "Library/Nw/CharStrmReaderInitialize.hpp"
#include "Library/Nw/FontInformation.hpp"
#include "Library/Nw/FontTextureGlyph.hpp"
#include "Library/Nw/ResFont.hpp"
#include "Library/Nw/TextureObject.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::font::ResFont::initTextures()
{
    void* drawBuffer = mDrawBuffer;
    nw::font::FontTextureGlyph* glyph = mFontInfo->mGlyph;
    s32 activeSheetNum = getActiveSheetNum();
    s32 imageOffset = 0;
    s32 sheetIndex = imageOffset;
    if (activeSheetNum > 0) {
        do {
            ((nw::font::TextureObject*)((u8*)drawBuffer + sheetIndex * 20))->set(0, (nw::font::Font*)this, &glyph->mSheetImage[imageOffset], glyph->mSheetFormat, glyph->mSheetWidth, glyph->mSheetHeight);
            sheetIndex++;
            imageOffset += glyph->mSheetSize;
        } while (sheetIndex < activeSheetNum);
    }
    flushDataCache(glyph->mSheetImage, glyph->mSheetSize * activeSheetNum);
}

void nw::font::ResFont::deleteTextures()
{
    s32 texture;
    void* drawBuffer = mDrawBuffer;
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
}
