void nw::font::WideTextWriter::printGlyph(const nw::font::Glyph& glyph, f32 x)
{
    s32 textureName;
    s32 isTextureUpdated;
    f32 cursorY = mCursorY;
    u16 cellX = glyph.mCellX;
    u16 sheetWidth = glyph.mSheetWidth;
    u8 glyphWidth = glyph.mGlyphWidth;
    u16 cellY = glyph.mCellY;
    f32 scaleX = mScaleX;
    f32 scaleY = mScaleY;
    f32 texCoordLeft = (f32)(u32)cellX / (f32)(u32)sheetWidth;
    u16 sheetHeight = glyph.mSheetHeight;
    f32 texCoordRight = (f32)(u32)(cellX + glyphWidth) / (f32)(u32)sheetWidth;
    u8 height = glyph.mHeight;
    nw::font::DispStringBuffer* displayString = mDisplayString;
    f32 texCoordTop = (f32)(sheetHeight - cellY) / (f32)(u32)sheetHeight;
    f32 texCoordBottom = (f32)(sheetHeight - (cellY + height)) / (f32)(u32)sheetHeight;
    if (displayString) {
        u16 charNum = displayString->mCharNum;
        if (displayString->mMaxCharNum > charNum) {
            displayString->mCharNum = charNum + 1;
            nw::font::CharAttribute* charAttribute = &((nw::font::CharAttribute*)mDisplayString->mCharData)[charNum];
            charAttribute->mSize.x = (f32)(u32)glyphWidth * scaleX;
            charAttribute->mSize.y = (f32)-height * scaleY;
            charAttribute->mPosition.x = x;
            charAttribute->mPosition.y = cursorY;
            field<s32>(charAttribute, 0x10) = field<s32>(this, 0x18);
            field<s32>(charAttribute, 0x14) = field<s32>(this, 0x1C);
            charAttribute->mTexCoordLeft = texCoordLeft;
            charAttribute->mTexCoordTop = texCoordTop;
            charAttribute->mTexCoordRight = texCoordRight;
            charAttribute->mTexCoordBottom = texCoordBottom;
            charAttribute->mTextureObject = glyph.mTextureObject;
        }
        return;
    }
    nw::font::TextWriterVertex* vertices = &mResource->unk8[0];
    f32 right = x + (f32)(u32)glyphWidth * scaleX;
    vertices->mPosition.x = right;
    vertices->mPosition.y = cursorY;
    field<f32>(vertices, 0x14) = x;
    field<f32>(vertices, 0x18) = cursorY;
    field<f32>(vertices, 0x28) = x;
    f32 bottom = cursorY + (f32)(u32)height * scaleY;
    field<f32>(vertices, 0x2C) = bottom;
    field<f32>(vertices, 0x3C) = right;
    field<f32>(vertices, 0x40) = bottom;
    field<s32>(vertices, 0x8) = field<s32>(this, 0x8);
    field<s32>(vertices, 0x1C) = field<s32>(this, 0xC);
    field<s32>(vertices, 0x30) = field<s32>(this, 0x10);
    field<s32>(vertices, 0x44) = field<s32>(this, 0x14);
    vertices->mTexCoord.x = texCoordRight;
    vertices->mTexCoord.y = texCoordTop;
    field<f32>(vertices, 0x20) = texCoordLeft;
    field<f32>(vertices, 0x24) = texCoordTop;
    field<f32>(vertices, 0x34) = texCoordLeft;
    field<f32>(vertices, 0x38) = texCoordBottom;
    field<f32>(vertices, 0x48) = texCoordRight;
    field<f32>(vertices, 0x4C) = texCoordBottom;
    textureName = 0;
    nw::font::TextureObject* textureObject = glyph.mTextureObject;
    if (textureObject) {
        u32 texture = textureObject->mTexture;
        textureName = texture;
        if ((s32)texture != 0) {
            bool isSheetUpdated = glyph.mIsSheetUpdated;
            isTextureUpdated = !isSheetUpdated ? isSheetUpdated : 1;
        } else {
            glGenTextures(1, &textureName);
            isTextureUpdated = 1;
            glyph.mTextureObject->mTexture = textureName;
        }
    } else {
        textureName = mResource->mTexture;
        nw::font::TextWriterResource* resource = mResource;
        void* sheet = glyph.mSheet;
        void* lastSheet = resource->mLoadedSheet;
        resource->mLoadedSheet = sheet;
        isTextureUpdated = (s32)(lastSheet == sheet ? (u8*)lastSheet + -(s32)sheet : (u8*)(void*)1);
    }
    glBindTexture(0xDE1, textureName);
    if (isTextureUpdated != 0) {
        nw::font::Font* font = mFont;
        s32 isLinearFilterLarge = vcall<s32>(font, 0x60);
        nw::font::Font* font2 = mFont;
        s32 isLinearFilterSmall = vcall<s32>(font2, 0x5C);
        nw::font::loadTexture(glyph.mSheetWidth, glyph.mSheetHeight, glyph.mSheetFormat, glyph.mSheet, isLinearFilterSmall, isLinearFilterLarge);
    }
    nw::font::TextWriterResource* resource2 = mResource;
    f32 cursorZ = mCursorZ;
    if (resource2->mPositionZ != cursorZ) resource2->setPositionZ(cursorZ);
    glDrawArrays(6, 0, 4);
}
