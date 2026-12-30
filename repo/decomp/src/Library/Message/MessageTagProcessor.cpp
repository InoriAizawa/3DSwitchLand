#include "Library/Message/MessageTagProcessor.hpp"

#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Layout/FontHolder.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Ceil.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Message/LmsMessage.hpp"
#include "Library/Message/MessageProject.hpp"
#include "Library/Message/MessageSystemAccess.hpp"
#include "Library/Message/MessageTagProcessorBase.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/CharStrmReader.hpp"
#include "Library/Nw/CharStrmReaderInitialize.hpp"
#include "Library/Nw/Color8.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TextBox.hpp"
#include "Library/Nw/WideTagProcessorBase.hpp"
#include "Library/Nw/WideTextWriter.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Message/MessageTag.hpp"
#include "Raw.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u32 sMessageColors[8];

const char* LMS_GetTagGroupName(LmsBinary* project, s32 group)
{
    const char* groupName = LMSi_GetTagGroup(project, group);
    if (groupName) groupName = &groupName[field<u16>(groupName, 0x0) * 2 + 2];
    return groupName;
}

const char* LMS_GetTagName(LmsBinary* project, s32 group, s32 tag)
{
    const char* entry = LMSi_GetTagGroup(project, group);
    if (entry) {
        s32 tagBlock = project->mTagBlock;
        if (tagBlock != -1) {
            LmsBlock* lmsBlock = &project->mBlocks[tagBlock];
            if (field<u16>(entry, 0x0) > (u32)tag) {
                LmsBlockData* data = lmsBlock->mData;
                s32 num = data[field<u16>(entry, tag * 2 + 0x2) + 1].mNum;
                if ((s32)((u8*)data + num) != 0) {
                    entry = (const char*)((u8*)data + num + field<u16>(data, num) * 2 + 0x2);
                    return entry;
                }
            }
        }
        return NULL;
    }
    return entry;
}

nw::font::Font* al::getRubyFont()
{
    const char* fontName = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("LCFont.bcfnt"))->cstr();
    return al::getFontHolder()->findFont(fontName);
}

nw::font::Font* al::getPictureFont()
{
    const char* fontName = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("PictureFont20.bcfnt"))->cstr();
    return al::getFontHolder()->findFont(fontName);
}

void al::getMessageColor(nw::ut::Color8* color, s32 index)
{
    u32 sMessageColors2 = sMessageColors[index];
    color->mR = sMessageColors2;
    color->mG = sMessageColors2 << 16 >> 0x18;
    color->mB = sMessageColors2 << 8 >> 0x18;
    color->mA = sMessageColors2 >> 0x18;
}

s32 al::MessageTagProcessor::processSystemTag(nw::ut::Rect* rect, al::MessageTag* tag, nw::font::PrintContext* context)
{
    s32 wideTextWriter[25];
    s32 bb0[16];
    s32 baseText[21];
    s32 color8[1];
    f32 cursorX;
    s32 result;
    al::MessageTagData* data = tag->mData;
    const char* tagName = mProject->getTagName(data->mGroup, data->mTag);
    if (!tagName) return skipTag(rect, context);
    bool isColor = al::isEqualString(tagName, "Color");
    if (!isColor) {
        bool isRuby = al::isEqualString(tagName, "Ruby");
        if (isRuby) {
            s32 baseLength = (u32)tag->getParamU16(0) >> 1;
            void* rubyParam = tag->getParam(4);
            s32 rubyLength = (u32)tag->getParamU16(1) >> 1;
            memcpy(bb0, rubyParam, rubyLength << 1);
            field<u16>(bb0, rubyLength * 2) = 0;
            s32 size = tag->getSize();
            memcpy(baseText, &context->mString[size], baseLength << 1);
            field<u16>(baseText, baseLength * 2) = 0;
            nw::font::WideTextWriter* writer = context->mWriter;
            memcpy(((nw::font::WideTextWriter*)wideTextWriter), writer, 0x64);
            ((nw::font::WideTextWriter*)wideTextWriter)->mFont = al::getRubyFont();
            ((nw::font::WideTextWriter*)wideTextWriter)->mDrawFlags = 0x300;
            ((nw::font::WideTextWriter*)wideTextWriter)->mLineSpace = 0.0f;
            ((nw::font::WideTextWriter*)wideTextWriter)->mCharSpace = 2.0f;
            ((nw::font::WideTextWriter*)wideTextWriter)->mScaleX = 1.0f;
            ((nw::font::WideTextWriter*)wideTextWriter)->mScaleY = 1.0f;
            ((nw::font::WideTextWriter*)wideTextWriter)->mTagProcessor = (nw::font::WideTagProcessorBase*)this;
            f32 baseWidth = writer->calcStringWidth((u16*)baseText, baseLength);
            f32 rubyWidth = ((nw::font::WideTextWriter*)wideTextWriter)->calcStringWidth((u16*)bb0, rubyLength);
            if (!rect) {
                if (!(baseWidth - rubyWidth > 0.0f)) {
                    cursorX = ((nw::font::WideTextWriter*)wideTextWriter)->mCursorX + (baseWidth - rubyWidth) * 0.5f;
                } else {
                    f32 spacing = (baseWidth - rubyWidth) / (f32)(rubyLength + 1);
                    f32 charSpace = spacing + 2.0f;
                    cursorX = ((nw::font::WideTextWriter*)wideTextWriter)->mCursorX + spacing;
                    ((nw::font::WideTextWriter*)wideTextWriter)->mCharSpace = (f32)toInt(charSpace >= 0.0f ? charSpace + 0.5f : charSpace - 0.5f);
                }
                f32 fontAscent3 = writer->getFontAscent();
                f32 cursorY = ((nw::font::WideTextWriter*)wideTextWriter)->mCursorY + -fontAscent3;
                ((nw::font::WideTextWriter*)wideTextWriter)->mCursorY = cursorY;
                ((nw::font::WideTextWriter*)wideTextWriter)->mCursorX = (f32)toInt(cursorX >= 0.0f ? cursorX + 0.5f : cursorX - 0.5f);
                ((nw::font::WideTextWriter*)wideTextWriter)->mCursorY = (f32)toInt(cursorY >= 0.0f ? cursorY + 0.5f : cursorY - 0.5f);
                ((nw::font::WideTextWriter*)wideTextWriter)->print((u16*)bb0, rubyLength);
            }
            s32 size2 = tag->getSize();
            context->mString = &context->mString[size2];
            ((nw::font::WideTextWriter*)wideTextWriter)->destroy();
            return 1;
        }
        bool isPageBreak = al::isEqualString(tagName, "PageBreak");
        if (isPageBreak) return al::processPageBreakTag();
        result = 1;
    } else {
        field<s32>(((nw::ut::Color8*)color8), 0x0) = mBaseColor;
        field<s32>(baseText, 0x50) = mIsShadow;
        result = al::processColorTag(rect, tag, context, ((nw::ut::Color8*)color8), field<s32>(baseText, 0x50));
    }
    return result;
}

s32 al::MessageTagProcessor::process(s32 code, nw::font::PrintContext* context)
{
    s32 tag[1];
    s32 checkTag[1];
    s32 tagMark = 0xE;
    if (code != tagMark) tagMark = 0xF;
    if (code == tagMark) {
        new (checkTag) al::MessageTag(context);
        s32 checkTagData = field<s32>(checkTag, 0x0);
        if (checkTagData != 0 && mProject->getTagGroupName(field<u16>(checkTagData, 0x0))) {
            new (tag) al::MessageTag(context);
            const char* tagGroupName2 = mProject->getTagGroupName(field<u16>(field<s32>(tag, 0x0), 0x0));
            s32 tagData = field<s32>(tag, 0x0);
            const char* groupName = tagGroupName2;
            mProject->getTagName(field<u16>(tagData, 0x0), field<u16>(tagData, 0x2));
            if (al::isEqualString(groupName, "System")) return processSystemTag(NULL, (al::MessageTag*)tag, context);
            if (al::isEqualString(groupName, "PictureFont")) return al::processPictureFontTag(NULL, (al::MessageTag*)tag, context, mIsShadow);
            if (al::isEqualString(groupName, "Number")) return al::processNumberTag(NULL, (al::MessageTag*)tag, context);
        }
    }
    return al::MessageTagProcessorBase::process(code, context);
}

s32 al::MessageTagProcessor::calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context)
{
    s32 checkTag[1];
    s32 tag[1];
    s32 tagMark = 0xE;
    if (code != tagMark) tagMark = 0xF;
    if (code == tagMark) {
        new (checkTag) al::MessageTag(context);
        s32 checkTagData = field<s32>(checkTag, 0x0);
        if (checkTagData != 0 && mProject->getTagGroupName(field<u16>(checkTagData, 0x0))) {
            new (tag) al::MessageTag(context);
            const char* tagGroupName2 = mProject->getTagGroupName(field<u16>(field<s32>(tag, 0x0), 0x0));
            s32 tagData = field<s32>(tag, 0x0);
            const char* groupName = tagGroupName2;
            mProject->getTagName(field<u16>(tagData, 0x0), field<u16>(tagData, 0x2));
            if (al::isEqualString(groupName, "System")) return processSystemTag(rect, (al::MessageTag*)tag, context);
            if (al::isEqualString(groupName, "PictureFont")) return al::processPictureFontTag(rect, (al::MessageTag*)tag, context, mIsShadow);
        }
    }
    return al::MessageTagProcessorBase::calcRect(rect, code, context);
}

al::MessageTagProcessor::MessageTagProcessor(al::MessageProject* project, nw::lyt::TextBox* textBox)
{
    s32 b18;
    mProject = project;
    unk8 = 7.0f;
    unkC = 7.0f;
    field<u8>(this, 0x10) = 0xFF;
    field<u8>(this, 0x11) = 0;
    field<u8>(this, 0x12) = 0;
    field<u8>(this, 0x13) = 0;
    mTextBox = textBox;
    mIsShadow = false;
    ((void (*)(s32, s32, s32))field<s32>(field<s32>(textBox, 0x0), 0xC))((s32)&b18, (s32)textBox, 0);
    s32 v4 = b18;
    mBaseColor = v4 << 0x18 | (u32)(v4 << 16) >> 0x18 << 16 | (u32)(v4 << 8) >> 0x18 << 8 | (u32)v4 >> 0x18;
}

void al::printString(nw::ut::Rect* rect, u16* string, nw::font::PrintContext* context)
{
    s32 wideTextWriter[25];
    if (!string) {
    }
    nw::font::WideTextWriter* writer = context->mWriter;
    if (string) {
        if (!rect) {
            f32 fontAscent3 = writer->getFontAscent();
            u16* letter = string;
            s32 i = 0;
            writer->mCursorY += -fontAscent3;
            u16 code = *string;
            if (code != 0) {
                do {
                    if (al::isMessageTagMark((u16)code)) {
                        if (al::isPageBreakTag(letter)) goto L40;
                        u16 paramSize = letter[3];
                        letter = (u16*)((u8*)letter + (paramSize & ~1) + 0x6);
                        i = (s32)(i + (paramSize >> 1)) + 3;
                    }
                    code = letter[1];
                    letter = &letter[1];
                    i++;
                    if (code == 0) goto L40;
                } while ((u32)i < 0x1000);
                i = 0;
            }
        L40:;
            writer->print(string, i);
            f32 fontAscent9 = writer->getFontAscent();
            writer->mCursorY += fontAscent9;
        } else {
            memcpy(((nw::font::WideTextWriter*)wideTextWriter), writer, 0x64);
            u16 string3 = *string;
            u16* p4 = string;
            f32 cursorX = ((nw::font::WideTextWriter*)wideTextWriter)->mCursorX;
            f32 cursorY = ((nw::font::WideTextWriter*)wideTextWriter)->mCursorY;
            s32 j = 0;
            if (string3 != 0) {
                do {
                    if (al::isMessageTagMark((u16)string3)) {
                        if (al::isPageBreakTag(p4)) goto L67;
                        u16 paramSize2 = p4[3];
                        p4 = (u16*)((u8*)p4 + (paramSize2 & ~1) + 0x6);
                        j = (s32)(j + (paramSize2 >> 1)) + 3;
                    }
                    string3 = p4[1];
                    p4 = &p4[1];
                    j++;
                    if (string3 == 0) goto L67;
                } while ((u32)j < 0x1000);
                j = 0;
            }
        L67:;
            ((nw::font::WideTextWriter*)wideTextWriter)->calcStringRect(rect, string, j);
            nw::font::WideTextWriter* writer2 = context->mWriter;
            writer2->mCursorX = writer2->mCursorX + (rect->mRight - rect->mLeft);
            nw::font::WideTextWriter* writer3 = context->mWriter;
            f32 fontHeight3 = ((nw::font::WideTextWriter*)wideTextWriter)->getFontHeight();
            writer3->mCursorY = writer3->mCursorY + (rect->mBottom - rect->mTop - fontHeight3);
            rect->mLeft += cursorX;
            rect->mRight += cursorX;
            rect->mTop += cursorY;
            rect->mBottom += cursorY;
            ((nw::font::WideTextWriter*)wideTextWriter)->destroy();
        }
    }
}

s32 al::processNumberTag(nw::ut::Rect* rect, al::MessageTag* tag, nw::font::PrintContext* context)
{
    s32 numberText[8];
    void* param = tag->getParam(0);
    s32 v = field<s32>(param, 0x0);
    u16 tag2 = tag->mData->mTag;
    if (tag2 == 1) {
        swprintf((const char16*)numberText, 0x100, L"%02d", v);
    } else if (tag2 != 2) {
        if (tag2 != 3) goto L21;
        goto L1C;
    }
    swprintf((const char16*)numberText, 0x100, L"%03d", v);
L1C:;
    swprintf((const char16*)numberText, 0x100, L"%04d", v);
L21:;
    swprintf((const char16*)numberText, 0x100, L"%d", v);
    al::printString(rect, (u16*)numberText, context);
    return 0;
}

s32 al::processPictureFontTag(nw::ut::Rect* rect, al::MessageTag* tag, nw::font::PrintContext* context, bool isShadow)
{
    s32 wideTextWriter[25];
    s32 pictureLetter[1];
    s32 color8[1];
    nw::font::Font* font;
    memcpy(((nw::font::WideTextWriter*)wideTextWriter), context->mWriter, 0x64);
    ((nw::font::WideTextWriter*)wideTextWriter)->mFont = al::getPictureFont();
    field<u16>(pictureLetter, 0x0) = tag->getParamU16(0);
    f32 letterWidth = ((nw::font::WideTextWriter*)wideTextWriter)->calcStringWidth((u16*)pictureLetter, 1);
    nw::font::WideTextWriter* writer = context->mWriter;
    f32 width = letterWidth + ((nw::font::WideTextWriter*)wideTextWriter)->mCharSpace * 2.0f;
    writer->mCursorX += width;
    if (!rect) {
        if (!isShadow) {
            al::getMessageColor(((nw::ut::Color8*)color8), 0);
            field<s32>(((nw::font::WideTextWriter*)wideTextWriter), 0x18) = field<s32>(((nw::ut::Color8*)color8), 0x0);
            ((nw::font::WideTextWriter*)wideTextWriter)->updateVertexColor();
        }
        if ((s32)(((nw::font::WideTextWriter*)wideTextWriter)->mDrawFlags & 0x100) != 0) {
            f32 fontDescent3 = ((nw::font::WideTextWriter*)wideTextWriter)->getFontDescent();
            font = ((nw::font::WideTextWriter*)wideTextWriter)->mFont;
            f32 descent = fontDescent3;
            s32 fontHeight_ = vcall<s32>(font, 0xC);
            ((nw::font::WideTextWriter*)wideTextWriter)->mCursorY = ((nw::font::WideTextWriter*)wideTextWriter)->mCursorY - ((f32)fontHeight_ * 0.5f - descent);
        }
        if ((s32)(((nw::font::WideTextWriter*)wideTextWriter)->mDrawFlags & 16) != 0) {
            nw::font::Font* font2 = ((nw::font::WideTextWriter*)wideTextWriter)->mFont;
            s32 fontWidth = vcall<s32>(font2, 0x8);
            ((nw::font::WideTextWriter*)wideTextWriter)->mCursorX = ((nw::font::WideTextWriter*)wideTextWriter)->mCursorX + (f32)fontWidth * 0.5f;
        }
        ((nw::font::WideTextWriter*)wideTextWriter)->print((u16*)pictureLetter, 1);
    } else {
        rect->mRight = rect->mLeft + width;
        f32 fontHeight3 = ((nw::font::WideTextWriter*)wideTextWriter)->getFontHeight();
        rect->mBottom = rect->mTop + (fontHeight3 + ((nw::font::WideTextWriter*)wideTextWriter)->mLineSpace);
    }
    s32 size = tag->getSize();
    context->mString = &context->mString[size];
    ((nw::font::WideTextWriter*)wideTextWriter)->destroy();
    return 0;
}

s32 al::processColorTag(nw::ut::Rect* rect, al::MessageTag* tag, nw::font::PrintContext* context, nw::ut::Color8* baseColor, bool isShadow)
{
    s32 color8[1];
    nw::font::WideTextWriter* wideTextWriter;
    field<s32>(((nw::ut::Color8*)color8), 0x0) = (s32)baseColor;
    if (isShadow) {
        s32 size2 = tag->getSize();
        context->mString = &context->mString[size2];
        return 1;
    }
    s32 paramU16 = tag->getParamU16(0);
    if (paramU16 - 0xFF00 == 0xFF || paramU16 == 0) {
        nw::font::WideTextWriter* writer = context->mWriter;
        field<s32>(writer, 0x18) = (((baseColor->mA | paramU16 & ~0xFF) & ~0xFF00 | baseColor->mB << 8 & 0xFF00) & ~0xFF0000 | baseColor->mG << 16 & 0xFF0000) & 0xFFFFFF | baseColor->mR << 0x18;
        wideTextWriter = writer;
    } else {
        nw::font::WideTextWriter* writer2 = context->mWriter;
        al::getMessageColor(((nw::ut::Color8*)color8), paramU16);
        field<s32>(writer2, 0x18) = field<s32>(((nw::ut::Color8*)color8), 0x0);
        wideTextWriter = writer2;
    }
    wideTextWriter->updateVertexColor();
    s32 size = tag->getSize();
    context->mString = &context->mString[size];
    return 1;
}

s32 al::processPageBreakTag()
{
    return 4;
}

s32 al::MessageTagProcessor::skipTag(nw::ut::Rect* rect, nw::font::PrintContext* context)
{
    s32 tag[1];
    new (tag) al::MessageTag(context);
    s32 size = ((al::MessageTag*)tag)->getSize();
    context->mString = &context->mString[size];
    return 0;
}

const char* al::MessageProject::getTagGroupName(s32 group)
{
    return LMS_GetTagGroupName(mBinary, (u16)group);
}

al::MessageTag::MessageTag(nw::font::PrintContext* context)
{
    mData = (al::MessageTagData*)context->mString;
}

f32 nw::font::WideTextWriter::print(u16* string, s32 length)
{
    s32 wideTextWriter[25];
    memcpy(((nw::font::WideTextWriter*)wideTextWriter), this, 0x64);
    f32 x = ((nw::font::WideTextWriter*)wideTextWriter)->printImpl(string, length);
    f32 cursorY = ((nw::font::WideTextWriter*)wideTextWriter)->mCursorY;
    f32 x5 = x;
    mCursorX = ((nw::font::WideTextWriter*)wideTextWriter)->mCursorX;
    mCursorY = cursorY;
    return x5;
}

f32 nw::font::WideTextWriter::getFontAscent()
{
    nw::font::Font* font = mFont;
    s32 ascent = vcall<s32>(font, 0x10);
    return (f32)ascent * mScaleY;
}

f32 nw::font::WideTextWriter::calcStringWidth(u16* string, s32 length)
{
    nw::ut::Rect rect;
    rect.mLeft = 0.0f;
    rect.mTop = 0.0f;
    rect.mRight = 0.0f;
    rect.mBottom = 0.0f;
    calcStringRect(&rect, string, length);
    return rect.mRight - rect.mLeft;
}

// In letters, with the mark.
s32 al::MessageTag::getSize()
{
    return (s32)(mData->mParamSize >> 1) + 3;
}

void* al::MessageTag::getParam(s32 offset)
{
    return (u8*)mData + offset + 0x6;
}

s32 al::MessageTag::getParamU16(s32 index)
{
    return field<u16>(mData, index * 2 + 0x6);
}

const char* al::getMessageTagName(s32 group, s32 tag)
{
    return al::getMessageSystem()->mProject->getTagName(group, tag);
}

const char* al::MessageProject::getTagName(s32 group, s32 tag)
{
    return LMS_GetTagName(mBinary, (u16)group, (u16)tag);
}

f32 nw::font::WideTextWriter::getFontDescent()
{
    nw::font::Font* font = mFont;
    s32 descent = vcall<s32>(font, 0x14);
    return (f32)descent * mScaleY;
}

f32 nw::font::WideTextWriter::printImpl(u16* string, s32 length)
{
    s32 wideTextWriter3[25];
    nw::ut::Rect rect3;
    s32 wideTextWriter2[25];
    nw::ut::Rect rect2;
    nw::ut::Rect rect;
    s32 wideTextWriter[25];
    nw::font::PrintContext printContext2;
    nw::font::CharStrmReader charStrmReader;
    nw::font::PrintContext printContext;
    f32 b54;
    f32 b50;
    f32 letterRight;
    nw::font::Font* font;
    s32 readFuncAdjust2;
    s32 v38;
    s32 isSpaceNeeded = 0;
    u16* lineStart = string;
    b50 = mCursorX;
    f32 cursorY = mCursorY;
    f32 lineWidth = 0.0f;
    b54 = cursorY;
    f32 lineLeft = lineWidth;
    s32 isWidthLimited = mWidthLimit >= 3.40282347e38f ? 0 : 1;
    f32 textWidth = adjustCursor(&b50, &b54, string, length);
    f32 x7 = b54;
    f32 cursorOffsetY = cursorY - mCursorY;
    f32 x9 = b50;
    printContext.mWriter = this;
    printContext.mString = string;
    printContext.mOriginX = x9;
    printContext.mOriginY = x7;
    printContext.mIsFirstLetter = 0;
    charStrmReader.initialize(mFont);
    s32 readFuncAdjust = charStrmReader.mReadFuncAdjust;
    u16* letterStart = string;
    charStrmReader.mCharStrm = string;
    s32 v7 = (s32)((u8*)&charStrmReader + (readFuncAdjust >> 1));
    s32 code = ((s32 (*)(s32))((charStrmReader.mReadFuncAdjust & 1) == 0 ? charStrmReader.mReadFunc : field<s32>(field<s32>(v7, 0x0), charStrmReader.mReadFunc)))(v7);
    while (length >= (s32)((u8*)charStrmReader.mCharStrm + -(s32)string) >> 1) {
        if ((u32)code >= 32) {
            f32 letterLeft = lineWidth;
            bool isWidthFixed = mIsWidthFixed;
            f32 cursorY2 = mCursorY;
            if (isSpaceNeeded != 0) letterLeft = mCharSpace + letterLeft;
            if (isWidthFixed) {
                letterRight = mFixedWidth + letterLeft;
            } else {
                font = mFont;
                s32 charWidth = vcall<s32>(font, 0x38, code);
                letterRight = letterLeft + (f32)charWidth * mScaleX;
            }
            if (isWidthLimited != 0) {
                u16* p = letterStart;
                u16* p2 = lineStart;
                if (p != p2) {
                    if (!(mWidthLimit < letterRight - lineLeft)) goto L106;
                } else if (p >= p2) {
                    goto L106;
                }
            } else if ((u32)isWidthLimited >= 0) {
                goto L106;
            }
            code = 0xA;
            charStrmReader.mCharStrm = letterStart;
            goto L12D;
        L106:;
            lineWidth = letterRight;
            if (isSpaceNeeded != 0) mCursorX += mCharSpace;
            nw::font::Font* font2 = mFont;
            isSpaceNeeded = 1;
            s32 baseline = vcall<s32>(font2, 0x4C);
            mCursorY = mCursorY + (f32)-baseline * mScaleY;
            printLetter(code);
            mCursorY = cursorY2;
        } else {
            u16* charStrm3 = charStrmReader.mCharStrm;
            u16* p3 = (u16*)isWidthLimited;
            s32 v16 = 0;
            if ((u32)(s32)p3 != (u32)v16) {
                p3 = (u16*)code;
                v16 = 0xA;
            }
            printContext.mString = charStrm3;
            s32 v17 = isSpaceNeeded ^ 1;
            if ((u32)(s32)p3 != (u32)v16) {
                p3 = letterStart;
                v16 = (s32)lineStart;
            }
            printContext.mIsFirstLetter = v17;
            if ((u32)(s32)p3 != (u32)v16) {
                u16* string2 = printContext.mString;
                f32 originX = printContext.mOriginX;
                f32 originY = printContext.mOriginY;
                s32 isFirstLetter = printContext.mIsFirstLetter;
                printContext2.mWriter = printContext.mWriter;
                printContext2.mString = string2;
                printContext2.mOriginX = originX;
                printContext2.mOriginY = originY;
                printContext2.mIsFirstLetter = isFirstLetter;
                memcpy(((nw::font::WideTextWriter*)wideTextWriter), this, 0x64);
                rect.mLeft = 0.0f;
                rect.mTop = 0.0f;
                rect.mRight = 0.0f;
                rect.mBottom = 0.0f;
                printContext2.mWriter = ((nw::font::WideTextWriter*)wideTextWriter);
                nw::font::WideTagProcessorBase* tagProcessor = mTagProcessor;
                tagProcessor->calcRect(&rect, code, &printContext2);
                if (rect.mRight - rect.mLeft > 0.0f && ((nw::font::WideTextWriter*)wideTextWriter)->mCursorX - printContext.mOriginX > mWidthLimit) {
                    code = 0xA;
                    charStrmReader.mCharStrm = letterStart;
                    goto L12D;
                }
            }
            nw::font::WideTagProcessorBase* tagProcessor2 = mTagProcessor;
            s32 operation = tagProcessor2->process(code, &printContext);
            f32 cursorX = mCursorX;
            lineWidth = cursorX - b50;
            if (operation != 3) {
                if (operation != 1) {
                    if (operation == 2) {
                        isSpaceNeeded = 1;
                        goto LE6;
                    }
                    if (operation == 4) break;
                    goto LE6;
                }
            } else {
                s32 alignment = mDrawFlags & 3;
                s32 isCenter = alignment != 1 ? 0 : 1;
                if (isCenter == 0) {
                    s32 isRight = alignment != 2 ? 0 : 1;
                    if (isRight == 0) {
                        f32 originX2 = printContext.mOriginX;
                        mCursorX = originX2;
                        f32 x40 = cursorX - originX2;
                        if (textWidth >= x40) x40 = textWidth;
                        textWidth = x40;
                    } else {
                        s32 restLength = length - ((s32)((u8*)printContext.mString + -(s32)string) >> 1);
                        printContext2.mIsFirstLetter = (s32)printContext.mString;
                        rect2.mLeft = 0.0f;
                        rect2.mTop = 0.0f;
                        rect2.mRight = 0.0f;
                        rect2.mBottom = 0.0f;
                        memcpy(((nw::font::WideTextWriter*)wideTextWriter2), this, 0x64);
                        ((nw::font::WideTextWriter*)wideTextWriter2)->mCursorX = 0.0f;
                        ((nw::font::WideTextWriter*)wideTextWriter2)->mCursorY = 0.0f;
                        ((nw::font::WideTextWriter*)wideTextWriter2)->calcLineRect(&rect2, (u16**)&printContext2.mIsFirstLetter, restLength);
                        mCursorX = printContext.mOriginX + (textWidth - (rect2.mRight - rect2.mLeft));
                    }
                } else {
                    s32 restLength2 = length - ((s32)((u8*)printContext.mString + -(s32)string) >> 1);
                    printContext2.mIsFirstLetter = (s32)printContext.mString;
                    rect3.mLeft = 0.0f;
                    rect3.mTop = 0.0f;
                    rect3.mRight = 0.0f;
                    rect3.mBottom = 0.0f;
                    memcpy(((nw::font::WideTextWriter*)wideTextWriter3), this, 0x64);
                    ((nw::font::WideTextWriter*)wideTextWriter3)->mCursorX = 0.0f;
                    ((nw::font::WideTextWriter*)wideTextWriter3)->mCursorY = 0.0f;
                    ((nw::font::WideTextWriter*)wideTextWriter3)->calcLineRect(&rect3, (u16**)&printContext2.mIsFirstLetter, restLength2);
                    f32 halfLineWidth = (rect3.mRight - rect3.mLeft) * 0.5f;
                    f32 halfWidth = ceilF(textWidth * 0.5f);
                    f32 halfRestWidth = ceilF(halfLineWidth);
                    mCursorX = printContext.mOriginX + (halfWidth - halfRestWidth);
                }
                if (isWidthLimited != 0) lineStart = charStrmReader.mCharStrm;
            }
            isSpaceNeeded = 0;
        LE6:;
            charStrmReader.mCharStrm = printContext.mString;
        }
        readFuncAdjust2 = charStrmReader.mReadFuncAdjust;
        if (isWidthLimited != 0) letterStart = charStrmReader.mCharStrm;
        v38 = (s32)((u8*)&charStrmReader + (readFuncAdjust2 >> 1));
        code = ((s32 (*)(s32))((charStrmReader.mReadFuncAdjust & 1) == 0 ? charStrmReader.mReadFunc : field<s32>(field<s32>(v38, 0x0), charStrmReader.mReadFunc)))(v38);
    L12D:;
    }
    f32 lastLineWidth = mCursorX - printContext.mOriginX;
    f32 resultWidth = textWidth;
    s32 verticalAlignment = mDrawFlags & 0x300;
    if (!(resultWidth >= lastLineWidth)) resultWidth = lastLineWidth;
    if (verticalAlignment == 0x100 || verticalAlignment == 0x200) {
        mCursorY = cursorY;
        return resultWidth;
    }
    mCursorY += cursorOffsetY;
    return resultWidth;
}
