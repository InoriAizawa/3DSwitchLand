#include "Library/Nw/GraphicsResource.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Math/Ceil.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxShader.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nw/AutoStopwatch.hpp"
#include "Library/Nw/CharAttribute.hpp"
#include "Library/Nw/CharStrmReaderInitialize.hpp"
#include "Library/Nw/CmdCache.hpp"
#include "Library/Nw/Color8.hpp"
#include "Library/Nw/Drawer.hpp"
#include "Library/Nw/Glyph.hpp"
#include "Library/Nw/Material.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/ResExtUserDataList.hpp"
#include "Library/Nw/ResFont.hpp"
#include "Library/Nw/ResMaterial.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessor.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/TextBox.hpp"
#include "Library/Nw/TextWriterResource.hpp"
#include "Library/Nw/TextWriterVertex.hpp"
#include "Library/Nw/TextureLoader.hpp"
#include "Library/Nw/TextureObject.hpp"
#include "Library/Nw/WideTagProcessorBase.hpp"
#include "Library/Nw/WideTextWriter.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003AED48[];
extern u8 data_003AEDA8[];
extern u8 data_003AEDB8[];
extern u8 data_003AEDC8[];
extern u8 data_003AEDF8[];

void nw::lyt::Drawer::flushText(nw::font::DispStringBuffer* buffer, s32 a2, s32 a3)
{
    u8 quadCount = mQuadCount;
    s32 indexNum = quadCount * 6;
    unk90 = unk94;
    s32 quadCommandSize = quadCount * 16 + 16;
    unk94 = quadCount * 0x400000 + (s32)(s32)0xFFF00000 | 0xF02C1;
    memcpy(&buffer->mCommands[buffer->mCommandNum], &unk88, quadCommandSize);
    buffer->mCommandNum = buffer->mCommandNum + ((u32)quadCommandSize >> 2);
    mQuadCount = 0;
    if (mIsColorSet) {
        if (buffer->mColorCommandIndex == 0) buffer->mColorCommandIndex = buffer->mCommandNum;
        s32 colorVecNum = mColorCount << 2;
        unk244.unk3C = field<f32>(this, 0x284);
        s32 colorCommandSize = (colorVecNum << 2) + 16;
        field<s32>(this, 0x284) = (colorVecNum << 0x14) + (s32)(s32)0xFFF00000 | 0xF02C1;
        memcpy(&buffer->mCommands[buffer->mCommandNum], &unk244.unk34, colorCommandSize);
        buffer->mCommandNum = buffer->mCommandNum + ((u32)colorCommandSize >> 2);
        s32 restColorCount = (u8)(mColorCount - 4);
        if (restColorCount == 0) {
            field<s32>(this, 0x284) = bits(unk244.unk3C);
            mIsColorSet = false;
        } else {
            f32* vertexColors = mVertexColors;
            copy<4>(vertexColors, &vertexColors[restColorCount * 4]);
            f32* vertexColors2 = mVertexColors;
            copy<4>(&vertexColors2[4], &vertexColors2[restColorCount * 4 + 4]);
            f32* vertexColors3 = mVertexColors;
            copy<4>(&vertexColors3[8], &vertexColors3[restColorCount * 4 + 8]);
            f32* vertexColors4 = mVertexColors;
            copy<4>(&vertexColors4[12], &vertexColors4[restColorCount * 4 + 12]);
            mIsColorSet = true;
        }
        mIndices.mColorIndex = 3.0f;
        mColorCount = 4;
    }
    u8 rectTexCoordCount = mRectTexCoordCount;
    if (rectTexCoordCount != 0) {
        unk450 = field<s32>(this, 0x454);
        s32 texCoordCommandSize = rectTexCoordCount * 16 + 16;
        field<s32>(this, 0x454) = rectTexCoordCount * 0x400000 + (s32)(s32)0xFFF00000 | 0xF02C1;
        memcpy(&buffer->mCommands[buffer->mCommandNum], &unk448, texCoordCommandSize);
        buffer->mCommandNum = buffer->mCommandNum + ((u32)texCoordCommandSize >> 2);
        mRectTexCoordCount = 0;
    }
    u32 vertexBufferPhysicalAddress = mVertexBufferPhysicalAddress;
    s32 indexOffset = (u32)indexNum > 16 ? (indexNum << 1) - 32 : 0;
    u32* drawCommand = &buffer->mCommands[buffer->mCommandNum];
    *drawCommand = ((indexOffset + vertexBufferPhysicalAddress & 0xFFF) < 0xFE0 ? 0 : 32) | (s32)0x80000000;
    drawCommand[1] = 0xF0227;
    drawCommand[2] = indexNum;
    drawCommand[3] = 0xF0228;
    u32* commands = buffer->mCommands;
    s32 commandNum = (s32)((u8*)drawCommand + -(s32)commands + 0x10) >> 2;
    buffer->mCommandNum = commandNum;
    memcpy(&commands[commandNum], (void*)data_003AEEE0, 64);
    buffer->mCommandNum += 16;
}

// Four colors for the corners of a letter; the mode says whether the second color is at the right, at the bottom or nowhere.
void nw::font::calcVertexColors(f32* out, nw::ut::Color8* textColors, s32 gradationMode)
{
    s32 colors[8];
    f32 topAlpha = (f32)(u32)textColors->mA;
    f32 topG = (f32)(u32)textColors->mG * 0.003921569f;
    f32 topB = (f32)(u32)textColors->mB * 0.003921569f;
    field<f32>(colors, 0x0) = (f32)(u32)textColors->mR * 0.003921569f;
    field<f32>(colors, 0x4) = topG;
    field<f32>(colors, 0x8) = topB;
    field<f32>(colors, 0xC) = topAlpha * 0.003921569f;
    f32 bottomG = (f32)(u32)field<u8>(textColors, 0x5) * 0.003921569f;
    f32 bottomB = (f32)(u32)field<u8>(textColors, 0x6) * 0.003921569f;
    f32 bottomA = (f32)(u32)field<u8>(textColors, 0x7) * 0.003921569f;
    field<f32>(colors, 0x10) = (f32)(u32)field<u8>(textColors, 0x4) * 0.003921569f;
    field<f32>(colors, 0x14) = bottomG;
    field<f32>(colors, 0x18) = bottomB;
    field<f32>(colors, 0x1C) = bottomA;
    copy<4>(out, colors);
    copy<4>(&out[4], (void*)((s32)colors + ((gradationMode != 1 ? 0 : 1) << 4)));
    copy<4>(&out[8], (void*)((s32)colors + ((gradationMode != 2 ? 0 : 1) << 4)));
    copy<4>(&out[12], (void*)((s32)colors + ((gradationMode == 0 ? gradationMode : 1) << 4)));
}

void nw::lyt::TextBox::allocStringBuffer(u16 maxLength)
{
    if (maxLength == 0) return;
    s32 textBufferSize = (maxLength + 1) * 2;
    if (mTextBufferSize < (u32)textBufferSize) {
        freeStringBuffer();
        s32 displayBufferSize = nw::font::WideTextWriter::getDispStringBufferSize(maxLength);
        void* textBuffer = nw::lyt::allocMemory(textBufferSize, 4);
        if (!textBuffer) {
            textBuffer = NULL;
        } else {
            s32 i = 0;
            if (maxLength + 1 != 0) {
                do {
                    s32 letter = (s32)((u8*)textBuffer + i * 2);
                    s32 letterOffset = i << 1;
                    i++;
                    if ((s32)((u8*)textBuffer + letterOffset) != 0) field<u16>(letter, 0x0) = 0;
                } while ((u32)i < (u32)(maxLength + 1));
            }
        }
        void* displayBuffer = nw::lyt::allocMemory(displayBufferSize, 4);
        if (!textBuffer) {
            if (displayBuffer) nw::lyt::freeMemory(displayBuffer);
        } else {
            if (!displayBuffer) {
                nw::lyt::freeMemory(textBuffer);
                return;
            }
            mTextBuffer = (const char16*)textBuffer;
            mTextBufferSize = textBufferSize;
            mDisplayStringBuffer = nw::font::WideTextWriter::initDispStringBuffer(displayBuffer, maxLength);
        }
    }
}

void nw::lyt::freeMemory(void* memory)
{
    nw::os::IAllocator* sLytAllocator2 = sLytAllocator;
    vcall<void>(sLytAllocator2, 0xC, (s32)memory);
}

void glDeleteShader(s32 shader)
{
    s32 bucket = (s32)((u8*)sProgramState + (shader & 0x1FF) * 4);
    s32 shaderEntry = field<s32>(bucket, 0x808);
    s32 firstEntry = shaderEntry;
    if (shaderEntry != 0) {
        while (field<s32>(shaderEntry, 0x8) != shader) {
            shaderEntry = field<s32>(shaderEntry, 0x18);
            if (shaderEntry == 0) break;
        }
    }
    s32 attachCount = field<s32>(shaderEntry, 0x10);
    if (attachCount != 0) {
        field<u8>(shaderEntry, 0x14) = 1;
    } else {
        s32 currentEntry = firstEntry;
        s32 previousEntry = 0;
        if (currentEntry != 0) {
            while (field<s32>(currentEntry, 0x8) != shader) {
                previousEntry = currentEntry;
                currentEntry = field<s32>(currentEntry, 0x18);
                if (currentEntry == 0) break;
            }
            if (previousEntry != 0) {
                field<s32>(previousEntry, 0x18) = field<s32>(currentEntry, 0x18);
                goto L23;
            }
        }
        field<s32>(bucket, 0x808) = field<s32>(firstEntry, 0x18);
    L23:;
        if ((u32)sNextShaderId > (u32)shader) sNextShaderId = shader;
        s32 binary = field<s32>(currentEntry, 0x0);
        if (binary != 0) {
            s32 referenceCount = field<s32>(binary, 0x18) - 1;
            field<s32>(binary, 0x18) = referenceCount;
            nngx::ShaderBinary* shaderBinary = (nngx::ShaderBinary*)field<s32>(currentEntry, 0x0);
            if (referenceCount == 0) nngx::deleteShaderBinary(shaderBinary);
        }
        void* sNngxDeallocator2 = sNngxDeallocator;
        if (sNngxDeallocator2) ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, currentEntry);
    }
}

void* nw::lyt::allocMemory(u32 size, u32 alignment)
{
    nw::os::IAllocator* sLytAllocator2 = sLytAllocator;
    return (void*)vcall<s32>(sLytAllocator2, 0x8, size, alignment);
}

void nw::lyt::Drawer::drawTextBox(nw::lyt::TextBox* textBox, nw::lyt::Material* material, nw::lyt::DrawInfo* drawInfo)
{
    s32 textColors[2];
    nw::font::DispStringBuffer* displayStringBuffer = textBox->mDisplayStringBuffer;
    if (displayStringBuffer->mCommandNum != 0) {
        mTevMode = 4;
        mIsDefaultBlend = true;
        mIsAlphaTest = false;
        textBox->calcTextMtx((sead::Matrix34f*)mMtxColors);
        mMtxColorCount = 3;
        flushMtx();
        nw::lyt::GraphicsResource* graphicsResource = drawInfo->mGraphicsResource;
        graphicsResource->mTextWriter.mDisplayString = displayStringBuffer;
        field<u8>(textColors, 0x4) = textBox->mTextColors[0].mR;
        field<u8>(textColors, 0x5) = textBox->mTextColors[0].mG;
        field<u8>(textColors, 0x6) = textBox->mTextColors[0].mB;
        field<u8>(textColors, 0x7) = textBox->mTextColors[0].mA;
        field<u8>(textColors, 0x0) = textBox->mTextColors[1].mR;
        field<u8>(textColors, 0x1) = textBox->mTextColors[1].mG;
        field<u8>(textColors, 0x2) = textBox->mTextColors[1].mB;
        field<u8>(textColors, 0x3) = textBox->mTextColors[1].mA;
        u32 topColorValue = ((nw::ut::Color8*)((s32)textColors + 4))->toU32();
        u32 bottomColorValue = ((nw::ut::Color8*)textColors)->toU32();
        graphicsResource->mTextWriter.mGradationMode = (s32)topColorValue == (s32)bottomColorValue ? (s32)(topColorValue - bottomColorValue) : 2;
        graphicsResource->mTextWriter.updateVertexColor();
        s32 topColor = field<s32>(textColors, 0x4);
        s32 bottomColor = field<s32>(textColors, 0x0);
        graphicsResource->mTextWriter.mTextColors[0].mR = topColor;
        graphicsResource->mTextWriter.mTextColors[0].mG = (u32)(topColor << 16) >> 0x18;
        graphicsResource->mTextWriter.mTextColors[0].mB = (u32)(topColor << 8) >> 0x18;
        graphicsResource->mTextWriter.mTextColors[0].mA = (u32)topColor >> 0x18;
        graphicsResource->mTextWriter.mTextColors[1].mR = bottomColor;
        graphicsResource->mTextWriter.mTextColors[1].mG = (u32)(bottomColor << 16) >> 0x18;
        graphicsResource->mTextWriter.mTextColors[1].mB = (u32)(bottomColor << 8) >> 0x18;
        graphicsResource->mTextWriter.mTextColors[1].mA = (u32)bottomColor >> 0x18;
        graphicsResource->mTextWriter.updateVertexColor();
        s32 mappingMin = (((material->mColors[0].mR | bottomColor & ~0xFF) & ~0xFF00 | material->mColors[0].mG << 8 & 0xFF00) & ~0xFF0000 | material->mColors[0].mB << 16 & 0xFF0000) & 0xFFFFFF | material->mColors[0].mA << 0x18;
        s32 mappingMax = (((material->mColors[1].mR | topColor & ~0xFF) & ~0xFF00 | material->mColors[1].mG << 8 & 0xFF00) & ~0xFF0000 | material->mColors[1].mB << 16 & 0xFF0000) & 0xFFFFFF | material->mColors[1].mA << 0x18;
        graphicsResource->mTextWriter.mColorMappingMin.mR = mappingMin;
        graphicsResource->mTextWriter.mColorMappingMin.mG = (u32)(mappingMin << 16) >> 0x18;
        graphicsResource->mTextWriter.mColorMappingMin.mB = (u32)(mappingMin << 8) >> 0x18;
        graphicsResource->mTextWriter.mColorMappingMin.mA = (u32)mappingMin >> 0x18;
        graphicsResource->mTextWriter.mColorMappingMax.mR = mappingMax;
        graphicsResource->mTextWriter.mColorMappingMax.mG = (u32)(mappingMax << 16) >> 0x18;
        graphicsResource->mTextWriter.mColorMappingMax.mB = (u32)(mappingMax << 8) >> 0x18;
        graphicsResource->mTextWriter.mColorMappingMax.mA = (u32)mappingMax >> 0x18;
        graphicsResource->mTextWriter.mAlpha = textBox->mGlobalAlpha;
        graphicsResource->mTextWriter.useDisplayString();
        graphicsResource->mTextWriter.mDisplayString = NULL;
        setTextures(NULL, true);
    }
}

void nw::lyt::TextBox::setupTextWriter(nw::font::WideTextWriter* writer)
{
    writer->mFont = mFont;
    if (mFont) {
        writer->setFontSize(mFontSize.x, mFontSize.y);
        writer->mLineSpace = mLineSpace;
        writer->mCharSpace = mCharSpace;
        writer->mWidthLimit = mSize.x;
    }
    nw::font::WideTagProcessorBase* tagProcessor = mTagProcessor;
    if (tagProcessor) writer->mTagProcessor = tagProcessor;
    s32 drawFlags = 0;
    s32 textAlignment = mBits & 3;
    if (textAlignment != 1) {
        if (textAlignment != 2) {
            if (textAlignment != 3) {
                u8 textPosition = mTextPosition;
                s32 alignmentRow = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)textPosition)) >> 32) >> 1;
                s32 alignmentColumn = (u8)(textPosition + (alignmentRow - (alignmentRow << 2)));
                if (alignmentColumn == 1) goto L6A;
                if (alignmentColumn != 2) goto L2A;
            }
            drawFlags = 2;
            goto L2A;
        }
    L6A:;
        drawFlags = 1;
    }
L2A:;
    u8 textPosition2 = mTextPosition;
    s32 originRow = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)textPosition2)) >> 32) >> 1;
    s32 originColumn = (u8)(originRow - (originRow << 2) + textPosition2);
    if (originColumn == 1) {
        drawFlags |= 16;
    } else if (originColumn == 2) {
        drawFlags |= 32;
    }
    s32 verticalOrigin = (u32)(textPosition2 * 0xAB) >> 9;
    if (verticalOrigin == 1) {
        drawFlags |= 0x100;
    } else if (verticalOrigin == 2) {
        drawFlags |= 0x200;
    }
    writer->mDrawFlags = drawFlags;
    s32 topColor = field<s32>(this, 0xD8);
    s32 bottomColor = field<s32>(this, 0xDC);
    s32 topColorValue = topColor << 0x18 | (u32)(topColor << 16) >> 0x18 << 16 | (u32)(topColor << 8) >> 0x18 << 8 | (u32)topColor >> 0x18;
    s32 bottomColorValue = bottomColor << 0x18 | (u32)(bottomColor << 16) >> 0x18 << 16 | (u32)(bottomColor << 8) >> 0x18 << 8 | (u32)bottomColor >> 0x18;
    writer->mGradationMode = topColorValue == bottomColorValue ? topColorValue - bottomColorValue : 2;
    writer->updateVertexColor();
    writer->mTextColors[0].mR = topColor;
    writer->mTextColors[0].mG = (u32)(topColor << 16) >> 0x18;
    writer->mTextColors[0].mB = (u32)(topColor << 8) >> 0x18;
    writer->mTextColors[0].mA = (u32)topColor >> 0x18;
    writer->mTextColors[1].mR = bottomColor;
    writer->mTextColors[1].mG = (u32)(bottomColor << 16) >> 0x18;
    writer->mTextColors[1].mB = (u32)(bottomColor << 8) >> 0x18;
    writer->mTextColors[1].mA = (u32)bottomColor >> 0x18;
    writer->updateVertexColor();
}

void nw::lyt::TextBox::freeStringBuffer()
{
    if (mTextBuffer) {
        nw::lyt::freeMemory(mDisplayStringBuffer);
        const char16* textBuffer = mTextBuffer;
        if (textBuffer) nw::lyt::freeMemory((void*)textBuffer);
        mDisplayStringBuffer = NULL;
        mTextBuffer = NULL;
        mTextBufferSize = 0;
        mTextLength = 0;
    }
}

void nw::lyt::TextBox::updateDisplayString(nw::lyt::Drawer* drawer)
{
    nw::font::WideTextWriter wideTextWriter;
    wideTextWriter.mDisplayString = mDisplayStringBuffer;
    setupTextWriter(&wideTextWriter);
    if ((mBits & 4) != 0) {
        wideTextWriter.resetDisplayString();
        wideTextWriter.print((u16*)mTextBuffer, mTextLength);
        mBits &= ~4;
    }
    if (!mDisplayStringBuffer->mIsCommandBuilt && drawer) drawer->buildTextCommand(&wideTextWriter);
    wideTextWriter.destroy();
}

void nw::lyt::TextBox::setVtxColorElement(s32 index, u8 value)
{
    field<u8>(this, ((u32)index >> 3) * 4 + (index & 3) + 0xD8) = value;
}

void nw::lyt::TextBox::init(u16 maxLength)
{
    mTextBuffer = NULL;
    mTextBufferSize = 0;
    mTextLength = 0;
    mFont = NULL;
    mFontSize.x = 0.0f;
    mFontSize.y = 0.0f;
    u8 textPosition = mTextPosition;
    u8 bits = mBits;
    s32 row = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)textPosition)) >> 32) >> 1;
    s32 isColumnChanged = (u8)(row - (row << 2) + textPosition) - 1;
    if (isColumnChanged != 0) isColumnChanged = 1;
    mBits = bits | isColumnChanged << 2;
    if (isColumnChanged != 0) {
        s32 keptRow = (u32)((s16)textPosition * (s16)0xAB) >> 9;
        mTextPosition = keptRow * 3 + 1;
    }
    u8 textPosition2 = mTextPosition;
    u8 bits2 = mBits;
    s32 isRowChanged = (s32)((u32)((s16)textPosition2 * (s16)0xAB) >> 9) - 1;
    if (isRowChanged != 0) isRowChanged = 1;
    mBits = bits2 | isRowChanged << 2;
    if (isRowChanged != 0) {
        s32 oldRow = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)textPosition2)) >> 32) >> 1;
        mTextPosition = oldRow - (oldRow << 2) + textPosition2 + 3;
    }
    mLineSpace = 0.0f;
    mCharSpace = 0.0f;
    mTagProcessor = NULL;
    mDisplayStringBuffer = NULL;
    mBits = 0;
    if (maxLength == 0) return;
    allocStringBuffer(maxLength);
}

s32 nw::lyt::TextBox::setString(const char16* string, u16 start, u16 length)
{
    if (mFont) {
        const char16* textBuffer = mTextBuffer;
        if (textBuffer) {
            s32 textBufferSize = mTextBufferSize;
            if (textBufferSize != 0) textBufferSize = (u16)((s32)((u32)textBufferSize >> 1) - 1);
            if (start < (u32)textBufferSize) {
                s32 copyLength = textBufferSize - start;
                if (length <= (u32)copyLength) copyLength = length;
                memcpy((void*)&textBuffer[start], (void*)string, copyLength << 1);
                s32 textLength = (u16)(start + copyLength);
                mTextLength = textLength;
                ((char16*)mTextBuffer)[textLength] = 0;
                mBits |= 4;
                return (u16)copyLength;
            }
        }
    }
    return 0;
}

nw::lyt::TextBox::TextBox(nw::lyt::ResPane* resTextBox, const nw::lyt::ResBlockSet& blockSet)
    : nw::lyt::Pane(resTextBox)
{
    nw::lyt::ResBlockSet resBlockSet;
    s32 r7;
    mFontSize.x = 0.0f;
    mFontSize.y = 0.0f;
    u16 textBufferSize = resTextBox->mTextBufferSize;
    s32 maxLength = textBufferSize >> 1;
    if (maxLength != 0) maxLength = (u16)(maxLength - 1);
    init(maxLength);
    s32 i = 0;
    do {
        r7 &= ~0xFF;
        s32 sourceColor = (s32)((u8*)resTextBox + i * 4);
        s32 color = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(color, 0xD8) = ((field<u8>(sourceColor, 0x5D) << 8 & 0xFF00 | (field<u8>(sourceColor, 0x5C) | r7) & ~0xFF00) & ~0xFF0000 | field<u8>(sourceColor, 0x5E) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(sourceColor, 0x5F) << 0x18;
    } while (i < 2);
    mFontSize = resTextBox->mFontSize;
    mTextPosition = resTextBox->mTextPosition;
    mBits = mBits & ~3 | resTextBox->mTextAlignment & 3;
    mCharSpace = resTextBox->mCharSpace;
    mLineSpace = resTextBox->mLineSpace;
    s32 fontNames = (s32)((u8*)blockSet.mFontList + 0xC);
    nw::lyt::ResourceAccessor* resourceAccessor = blockSet.mResourceAccessor;
    nw::font::ResFont* font = resourceAccessor->getFont((const char*)(field<s32>(fontNames, resTextBox->mFontIndex * 4) + fontNames));
    mFont = (nw::font::Font*)font;
    u16 textSize = resTextBox->mTextSize;
    if (textSize >= 2) {
        const char16* textBuffer = mTextBuffer;
        if (textBuffer) {
            void* text = (u8*)resTextBox + resTextBox->mTextOffset;
            s32 textLength = (u16)((s32)(textSize >> 1) - 1);
            if (font) {
                u16 textBufferSize2 = mTextBufferSize;
                s32 copyLength = textBufferSize2 != 0 ? (u16)((s32)(textBufferSize2 >> 1) - 1) : 0;
                if (copyLength != 0) {
                    if ((u32)textLength <= (u32)copyLength) copyLength = textLength;
                    memcpy((void*)textBuffer, text, copyLength << 1);
                    mTextLength = copyLength;
                    ((char16*)mTextBuffer)[(u16)copyLength] = 0;
                    mBits |= 4;
                }
            }
        }
    }
    void* materialList = blockSet.mMaterialList;
    nw::lyt::ResMaterial* resMaterial = (nw::lyt::ResMaterial*)((u8*)materialList + field<s32>(materialList, resTextBox->mMaterialIndex * 4 + 0xC));
    resBlockSet = blockSet;
    void* material = nw::lyt::allocMemory(0x50, 4);
    if (material) new (material) nw::lyt::Material(resMaterial, &resBlockSet);
    mMaterial = (nw::lyt::Material*)material;
}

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

void nw::font::WideTextWriter::resetDisplayString()
{
    mDisplayString->mCharNum = 0;
    mDisplayString->mIsCommandBuilt = false;
}

void nw::font::WideTextWriter::setFontSize(f32 width, f32 height)
{
    nw::font::Font* font = mFont;
    s32 fontWidth = vcall<s32>(font, 0x8);
    nw::font::Font* font2 = mFont;
    f32 scaleX = width / (f32)fontWidth;
    s32 fontHeight = vcall<s32>(font2, 0xC);
    mScaleX = scaleX;
    mScaleY = height / (f32)fontHeight;
}

// Puts the present colors into the finished commands and hands these to the GPU.
void nw::font::WideTextWriter::useDisplayString()
{
    nw::font::DispStringBuffer* displayString = mDisplayString;
    if (displayString->mCommandNum != 0) {
        u32* colorCommand = &displayString->mCommands[displayString->mColorCommandIndex];
        u32 uniformHeader = colorCommand[3];
        nw::font::calcVertexColors((f32*)&colorCommand[3], &mTextColors[0], mGradationMode);
        colorCommand[2] = colorCommand[3];
        colorCommand[3] = uniformHeader;
        s32 mappingMax = field<s32>(this, 0x4);
        u8 alpha = mAlpha;
        s32 mappingMin = field<s32>(this, 0x0);
        u32* mappingCommand = &mDisplayString->mCommands[24];
        mappingCommand[4] = mappingMax & 0xFFFFFF | (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x80808081 * (u32)((s16)((u32)mappingMax >> 0x18) * (s16)alpha))) >> 32) >> 7 << 0x18;
        mappingCommand[data_003F03E4 + 4] = mappingMin & 0xFFFFFF | (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x80808081 * (u32)((s16)((u32)mappingMin >> 0x18) * (s16)alpha))) >> 32) >> 7 << 0x18;
        nw::font::DispStringBuffer* displayString2 = mDisplayString;
        memcpy(sCommandPointer, displayString2->mCommands, displayString2->mCommandNum << 2);
        sCommandPointer = &sCommandPointer[mDisplayString->mCommandNum];
    }
}

nw::font::DispStringBuffer* nw::font::WideTextWriter::initDispStringBuffer(void* memory, s32 charNum)
{
    if (!memory) return (nw::font::DispStringBuffer*)memory;
    new (memory) nw::font::DispStringBuffer(charNum);
    return (nw::font::DispStringBuffer*)memory;
}

s32 nw::font::WideTextWriter::getDispStringBufferSize(s32 charNum)
{
    return (s32)(((s32)((u32)(charNum + 7) >> 3) + 3 & ~3) + charNum * 0x2C + (nw::font::DispStringBuffer::getCommandNum(charNum) << 2)) + 32;
}

void nw::font::WideTextWriter::printLetter(s32 letter)
{
    nw::font::Font* font;
    f32 fixedWidth;
    f32 offsetX;
    nw::font::Glyph glyph;
    font = mFont;
    vcall<void>(font, 0x40, (s32)&glyph, letter);
    if (!mIsWidthFixed) {
        f32 scaleX = mScaleX;
        fixedWidth = (f32)glyph.mCharWidth * scaleX;
        offsetX = (f32)glyph.mLeft * scaleX;
    } else {
        fixedWidth = mFixedWidth;
        f32 scaleX2 = mScaleX;
        offsetX = (fixedWidth - (f32)glyph.mCharWidth * scaleX2) * 0.5f + (f32)glyph.mLeft * scaleX2;
    }
    printGlyph(glyph, mCursorX + offsetX);
    mCursorX += fixedWidth;
}

// The constructor of the base class, the writer of single characters.
void nw::font::WideTextWriter::initCharWriter()
{
    field<s32>(this, 0x0) = -1;
    field<s32>(this, 0x4) = -1;
    constructArray((void*)mVertexColors, (void*)&construct<nw::ut::Color8>, 4, 4);
    constructArray((void*)mTextColors, (void*)&construct<nw::ut::Color8>, 4, 2);
    mFixedWidth = 0.0f;
    mFont = NULL;
    mResource = NULL;
    mDisplayString = NULL;
    mIsWidthFixed = false;
    mAlpha = 0xFF;
    mColorMappingMin.mR = 0;
    mColorMappingMin.mG = 0 >> 0x18;
    mColorMappingMin.mB = 0 >> 0x18;
    mColorMappingMin.mA = 0 >> 0x18;
    mColorMappingMax.mR = -1;
    mColorMappingMax.mG = (u32)-0x10000 >> 0x18;
    mColorMappingMax.mB = (u32)-0x100 >> 0x18;
    mColorMappingMax.mA = (u32)-1 >> 0x18;
    mGradationMode = 0;
    mTextColors[0].mR = -1;
    mTextColors[0].mG = (u32)-0x10000 >> 0x18;
    mTextColors[0].mB = (u32)-0x100 >> 0x18;
    mTextColors[0].mA = (u32)-1 >> 0x18;
    s32 vertexColor = field<s32>(this, 0x18);
    field<s32>(this, 0xC) = vertexColor;
    field<s32>(this, 0x8) = vertexColor;
    field<s32>(this, 0x10) = vertexColor;
    field<s32>(this, 0x14) = vertexColor;
    mScaleX = 1.0f;
    mScaleY = 1.0f;
    mCursorX = 0.0f;
    mCursorY = 0.0f;
    mCursorZ = 0.0f;
}

nw::font::WideTextWriter* nw::font::WideTextWriter::destroy()
{
    return this;
}

// Letters on the same sheet are drawn together, whatever their order in the string.
void nw::lyt::Drawer::buildTextCommand(nw::font::WideTextWriter* writer)
{
    s32 textColors[5];
    s32 scanByte2;
    s32 commandPos2;
    u32 commandNum;
    s32 v28;
    s32 commandPos;
    nw::font::Font* font;
    s32 visibleNum2;
    u8 colorCount2;
    nw::font::DispStringBuffer* displayString = writer->mDisplayString;
    displayString->mCommandNum = 0;
    displayString->mColorCommandIndex = 0;
    displayString->mIsCommandBuilt = true;
    s32 charNum = displayString->mCharNum;
    u16 visibleCharNum = displayString->mVisibleCharNum;
    if ((u32)charNum > visibleCharNum) charNum = visibleCharNum;
    field<s32>(textColors, 0x8) = charNum;
    if (charNum != 0) {
        mIndices.mMtxIndex = 0.0f;
        mIsColorSet = false;
        unk244.unk34 = -4.9e-44f;
        (s32&)unk244.unk38 = 0xF02C0;
        memcpy(&displayString->mCommands[displayString->mCommandNum], (void*)data_003AED48, 0x60);
        displayString->mCommandNum += 0x18;
        field<u8>(textColors, 0x0) = writer->mTextColors[0].mR;
        field<u8>(textColors, 0x1) = writer->mTextColors[0].mG;
        field<u8>(textColors, 0x2) = writer->mTextColors[0].mB;
        field<u8>(textColors, 0x3) = writer->mTextColors[0].mA;
        field<u8>(textColors, 0x4) = writer->mTextColors[1].mR;
        field<u8>(textColors, 0x5) = writer->mTextColors[1].mG;
        field<u8>(textColors, 0x6) = writer->mTextColors[1].mB;
        field<u8>(textColors, 0x7) = writer->mTextColors[1].mA;
        nw::font::calcVertexColors(&mVertexColors[mColorCount * 4], (nw::ut::Color8*)textColors, writer->mGradationMode);
        u8 colorCount = mColorCount;
        mIndices.mColorIndex = (f32)(u32)(colorCount + 3);
        mColorCount = colorCount + 4;
        mIsColorSet = true;
        u8* drawnFlags = displayString->mDrawnFlags;
        s32 flagByteNum = (u32)(field<s32>(textColors, 0x8) + 7 & ~0x10000) >> 3;
        if (flagByteNum > 0) {
            u8* flagPointer = &drawnFlags[flagByteNum];
            if ((flagByteNum & 1) != 0) {
                commandNum = 0;
                flagPointer[-1] = commandNum;
                flagPointer = &flagPointer[-1];
            }
            s32 flagPairNum = flagByteNum >> 1;
            if (flagPairNum != 0) {
                commandNum = 0;
                do {
                    flagPointer[-1] = commandNum;
                    flagPairNum--;
                    flagPointer[-2] = commandNum;
                    flagPointer = &flagPointer[-2];
                } while (flagPairNum != 0);
            }
        }
        u32 textureAddress = 0;
        s32 lastTextureSize = 0;
        s32 lastFormat = -1;
        s32 lastWrapFilter = -1;
        s32 nextStart = 0;
        s32 drawnNum = 0;
        if (field<s32>(textColors, 0x8) != 0) {
            field<s32>(textColors, 0x10) = (s32)&mIndices;
            do {
                s32 charIndex = nextStart;
                s32 scanByte2 = charIndex + ((u32)(charIndex >> 0x1F) >> 0x1D);
                if ((lsr(drawnFlags[(scanByte2 >> 3)], charIndex - (scanByte2 & ~7)) & 1) != 0) {
                    do {
                        charIndex++;
                        scanByte2 = charIndex + ((u32)(charIndex >> 0x1F) >> 0x1D);
                    } while ((lsr(drawnFlags[(scanByte2 >> 3)], charIndex - (scanByte2 & ~7)) & 1) != 0);
                }
                nextStart = charIndex + 1;
                nw::font::CharAttribute* charAttribute = &((nw::font::CharAttribute*)displayString->mCharData)[charIndex];
                u32 physicalAddress = charAttribute->mTextureObject->mPhysicalAddress;
                if ((s32)textureAddress != (s32)physicalAddress) {
                    textureAddress = physicalAddress;
                    if (drawnNum != 0 && mQuadCount != 0) flushText(displayString, commandNum, v28);
                    u8 format = charAttribute->mTextureObject->mFormat;
                    if (lastFormat == format) {
                        copy<4>(&displayString->mCommands[displayString->mCommandNum], (void*)data_003AED38);
                        commandPos = displayString->mCommandNum + 4;
                    } else {
                        s32 previousFormat = lastFormat;
                        s32 isAlphaFormat = format == 0xB || format == 8 ? 1 : 0;
                        if (previousFormat != -1) {
                            s32 isPreviousAlphaFormat = previousFormat == 0xB || previousFormat == 8 ? 1 : 0;
                            if (isPreviousAlphaFormat != isAlphaFormat) {
                                memcpy(&displayString->mCommands[displayString->mCommandNum], isAlphaFormat == 0 ? (void*)data_003AEDA8 : (void*)data_003AEDB8, 16);
                                displayString->mCommandNum += 4;
                            }
                            copy<4>(&displayString->mCommands[displayString->mCommandNum], (void*)data_003AED38);
                            commandPos2 = displayString->mCommandNum + 4;
                        } else {
                            memcpy(&displayString->mCommands[displayString->mCommandNum], isAlphaFormat == 0 ? (void*)data_003AEDC8 : (void*)data_003AEDF8, 0x30);
                            commandPos2 = displayString->mCommandNum + 0xC;
                        }
                        displayString->mCommandNum = commandPos2;
                        lastFormat = format;
                        displayString->mCommands[displayString->mCommandNum] = format;
                        displayString->mCommands[displayString->mCommandNum + 1] = 0xF008E;
                        commandPos = displayString->mCommandNum + 2;
                    }
                    displayString->mCommandNum = commandPos;
                    displayString->mCommands[commandPos] = 0x11001;
                    displayString->mCommands[displayString->mCommandNum + 1] = 0x40080;
                    s32 addressCommandPos = displayString->mCommandNum + 2;
                    displayString->mCommandNum = addressCommandPos;
                    displayString->mCommands[addressCommandPos] = textureAddress;
                    displayString->mCommands[displayString->mCommandNum + 1] = 0xF0085;
                    s32 textureSize = field<s32>(charAttribute->mTextureObject, 0xC);
                    s32 sizeCommandPos = displayString->mCommandNum + 2;
                    displayString->mCommandNum = sizeCommandPos;
                    if (textureSize != lastTextureSize) {
                        lastTextureSize = textureSize;
                        displayString->mCommands[sizeCommandPos] = textureSize;
                        displayString->mCommands[displayString->mCommandNum + 1] = 0xF0082;
                        displayString->mCommandNum += 2;
                    }
                    font = charAttribute->mTextureObject->mFont;
                    s32 wrapFilter = vcall<s32>(font, 0x64);
                    if (lastWrapFilter != wrapFilter) {
                        lastWrapFilter = wrapFilter;
                        commandNum = displayString->mCommandNum;
                        v28 = 0xF0083;
                        displayString->mCommands[commandNum] = wrapFilter;
                        displayString->mCommands[displayString->mCommandNum + 1] = v28;
                        displayString->mCommandNum += 2;
                    }
                }
                visibleNum2 = field<s32>(textColors, 0x8);
                while ((u32)charIndex < (u32)visibleNum2) {
                    s32 v30 = charIndex + ((u32)(charIndex >> 0x1F) >> 0x1D);
                    u8* drawnFlag = &drawnFlags[(v30 >> 3)];
                    field<s32>(textColors, 0xC) = (s32)drawnFlag;
                    s32 flagBit = charIndex - (v30 & ~7);
                    if ((lsr(*drawnFlag, flagBit) & 1) == 0) {
                        s32 charOffset = charIndex * 0xB;
                        commandNum = textureAddress;
                        if (field<s32>(field<s32>(displayString, charOffset * 4 + 0x48), 0x8) == (s32)commandNum) {
                            s32 drawnChar = (s32)((u8*)displayString + charOffset * 4 + 0x20);
                            s32 lastTopColor = field<s32>(textColors, 0x0);
                            s32 topColor = field<s32>(drawnChar, 0x10);
                            if ((s32)(lastTopColor << 0x18 | (u32)(lastTopColor << 16) >> 0x18 << 16 | (u32)(lastTopColor << 8) >> 0x18 << 8 | (u32)lastTopColor >> 0x18) == (s32)(topColor << 0x18 | (u32)(topColor << 16) >> 0x18 << 16 | (u32)(topColor << 8) >> 0x18 << 8 | (u32)topColor >> 0x18)) {
                                s32 lastBottomColor = field<s32>(textColors, 0x4);
                                s32 bottomColor = field<s32>(drawnChar, 0x14);
                                if ((s32)(lastBottomColor << 0x18 | (u32)(lastBottomColor << 16) >> 0x18 << 16 | (u32)(lastBottomColor << 8) >> 0x18 << 8 | (u32)lastBottomColor >> 0x18) == (s32)(bottomColor << 0x18 | (u32)(bottomColor << 16) >> 0x18 << 16 | (u32)(bottomColor << 8) >> 0x18 << 8 | (u32)bottomColor >> 0x18)) goto L164;
                            }
                            field<s32>(textColors, 0x0) = topColor;
                            field<s32>(textColors, 0x4) = field<s32>(drawnChar, 0x14);
                            nw::font::calcVertexColors(&mVertexColors[mColorCount * 4], (nw::ut::Color8*)textColors, writer->mGradationMode);
                            colorCount2 = mColorCount;
                            mIndices.mColorIndex = (f32)(u32)(colorCount2 + 3);
                            mColorCount = colorCount2 + 4;
                            mIsColorSet = true;
                        L164:;
                            u8 rectTexCoordCount = mRectTexCoordCount;
                            drawnNum++;
                            mIndices.mTexCoordIndex = (f32)(u32)rectTexCoordCount;
                            copy<4>(&mRectTexCoords[rectTexCoordCount], (void*)(drawnChar + 0x18));
                            s32 rectCount = (u8)(mRectTexCoordCount + 1);
                            mRectTexCoordCount = rectCount;
                            mIndices.mRectIndex = (f32)(u32)rectCount;
                            copy<4>(&mRectTexCoords[rectCount], (void*)drawnChar);
                            mRectTexCoordCount++;
                            s32 v41 = field<s32>(textColors, 0xC);
                            field<u8>(v41, 0x0) = lsl(1, flagBit) | field<u8>(v41, 0x0) & ~lsl(1, flagBit);
                            s32 v42 = field<s32>(textColors, 0x10);
                            nw::lyt::QuadIndices* quadIndices = &mQuadIndices[mQuadCount];
                            commandNum = field<s32>(v42, 0x0);
                            v28 = field<s32>(v42, 0x4);
                            f32 x15 = field<f32>(v42, 0x8);
                            f32 x14 = field<f32>(v42, 0xC);
                            quadIndices->mMtxIndex = flt(commandNum);
                            quadIndices->mRectIndex = flt(v28);
                            quadIndices->mTexCoordIndex = x15;
                            quadIndices->mColorIndex = x14;
                            s32 newQuadCount = (u8)(mQuadCount + 1);
                            mQuadCount = newQuadCount;
                            if ((u32)newQuadCount > 0x19 || mRectTexCoordCount > 0x1E || mColorCount > 0x18) flushText(displayString, commandNum, v28);
                        }
                    }
                    visibleNum2 = field<s32>(textColors, 0x8);
                    charIndex++;
                }
            } while ((u32)drawnNum < (u32)visibleNum2);
        }
        if (mQuadCount != 0) flushText(displayString, commandNum, v28);
        mColorCount = 0;
    }
}

s32 nw::font::DispStringBuffer::getCommandNum(s32 charNum)
{
    return charNum * 0x4E + 0x34;
}

nw::font::DispStringBuffer::DispStringBuffer(s32 charNum)
{
    mMaxCharNum = charNum;
    mCharNum = 0;
    mCommandNum = 0;
    mColorCommandIndex = 0;
    mVisibleCharNum = -1;
    mIsCommandBuilt = false;
    nw::font::CharAttribute* charAttribute = &((nw::font::CharAttribute*)mCharData)[charNum];
    mDrawnFlags = (u8*)charAttribute;
    mCommands = (u32*)((u8*)charAttribute + ((s32)((u32)(charNum + 7) >> 3) + 3 & ~3));
    mMaxCommandNum = nw::font::DispStringBuffer::getCommandNum(charNum);
}

nw::font::Glyph::Glyph()
{
    mIsSheetUpdated = false;
}

nw::lyt::Material* nw::lyt::TextBox::getMaterial(s32 index)
{
    return index == 0 ? mMaterial : NULL;
}

// The color is returned in memory, so the object is really the place for it and the pane the first argument.
void nw::lyt::TextBox::getVtxColor(nw::lyt::Pane* pane, s32 index)
{
    s32 colorBase = (s32)((u8*)pane + ((u32)index >> 1) * 4);
    field<u8>(this, 0x0) = field<u8>(colorBase, 0xD8);
    field<u8>(this, 0x1) = field<u8>(colorBase, 0xD9);
    field<u8>(this, 0x2) = field<u8>(colorBase, 0xDA);
    field<u8>(this, 0x3) = field<u8>(colorBase, 0xDB);
}

F2 nw::lyt::TextBox::calcTextOffset(const sead::Vector2f& size, bool isRounded)
{
    f32 offsetX;
    f32 offsetY;
    u8 textPosition = mTextPosition;
    s32 row = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)textPosition)) >> 32) >> 1;
    s32 column = (u8)(row - (row << 2) + textPosition);
    if (column == 1) {
        f32 halfWidth = size.x * 0.5f;
        if (isRounded) halfWidth = ceilF(halfWidth);
        offsetX = halfWidth;
    } else {
        offsetX = column != 2 ? 0.0f : size.x;
    }
    s32 verticalPosition = (u32)(textPosition * 0xAB) >> 9;
    if (verticalPosition == 1) {
        f32 halfHeight = size.y * 0.5f;
        if (isRounded) halfHeight = ceilF(halfHeight);
        offsetY = halfHeight;
    } else {
        offsetY = verticalPosition != 2 ? 0.0f : size.y;
    }
    return pack(offsetX, offsetY);
}

u8 nw::lyt::TextBox::getMaterialNum()
{
    s32 material = (s32)mMaterial;
    if (material != 0) material = 1;
    return material;
}

void nw::lyt::TextBox::calcTextMtx(sead::Matrix34f* out)
{
    F2 q1;
    F2 q2;
    nn::math::MTX34Copy(out, &mGlobalMtx);
    q1 = getVtxPos();
    f32 posX = q1.v[0];
    f32 posY = q1.v[1];
    q2 = calcTextOffset(mSize, false);
    f32 x5 = q2.v[0];
    f32 offsetY = q2.v[1];
    f32 axisYX = out->m[0][1];
    out->m[0][3] = out->m[0][0] * (posX + x5) + axisYX * (posY - offsetY) + out->m[0][3];
    f32 axisYY = out->m[1][1];
    out->m[1][3] = out->m[1][0] * (posX + x5) + axisYY * (posY - offsetY) + out->m[1][3];
    f32 axisYZ = out->m[2][1];
    out->m[2][3] = out->m[2][0] * (posX + x5) + axisYZ * (posY - offsetY) + out->m[2][3];
    out->m[0][1] = -axisYX;
    out->m[1][1] = -axisYY;
    out->m[2][1] = -axisYZ;
}

nw::ut::internal::RuntimeTypeInfo* nw::lyt::TextBox::getRuntimeTypeInfo()
{
    return &sTextBoxTypeInfo;
}

void nw::lyt::TextBox::drawSelf(nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer)
{
    if (mTextLength == 0 || !mFont || !mMaterial) return;
    if (drawer->mQuadCount != 0) drawer->flush();
    if ((mBits & 4) != 0 || (!mDisplayStringBuffer->mIsCommandBuilt && drawer)) updateDisplayString(drawer);
    drawer->drawTextBox(this, mMaterial, drawInfo);
}
