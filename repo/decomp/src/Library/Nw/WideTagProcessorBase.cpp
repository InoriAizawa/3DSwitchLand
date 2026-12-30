#include "Library/Nw/WideTagProcessorBase.hpp"

#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/CharStrmReaderInitialize.hpp"
#include "Library/Nw/WideTextWriter.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::font::WideTagProcessorBase::process(s32 code, nw::font::PrintContext* context)
{
    f32 fixedWidth;
    if (code == 9) {
        nw::font::WideTextWriter* writer = context->mWriter;
        s32 tabWidth = writer->mTabWidth;
        if (tabWidth > 0) {
            if (writer->mIsWidthFixed) {
                fixedWidth = writer->mFixedWidth;
            } else {
                fixedWidth = writer->getFontWidth();
            }
            f32 originX = context->mOriginX;
            f32 tabSize = (f32)tabWidth * fixedWidth;
            writer->mCursorX = originX + tabSize * (f32)(toInt((writer->mCursorX - originX) / tabSize) + 1);
        }
        return 1;
    }
    if (code != 0xA) return 0;
    nw::font::WideTextWriter* writer2 = context->mWriter;
    f32 originX2 = context->mOriginX;
    nw::font::Font* font = writer2->mFont;
    f32 cursorY = writer2->mCursorY;
    if (font) font = (nw::font::Font*)vcall<s32>(font, 0x24);
    f32 scaleY = writer2->mScaleY;
    f32 lineSpace = writer2->mLineSpace;
    writer2->mCursorX = originX2;
    writer2->mCursorY = cursorY + (lineSpace + (f32)(s32)font * scaleY);
    return 3;
}

s32 nw::font::WideTagProcessorBase::calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context)
{
    f32 minX;
    f32 minY;
    f32 minX2;
    f32 minY2;
    f32 fixedWidth;
    if (code == 9) {
        nw::font::WideTextWriter* writer = context->mWriter;
        rect->mLeft = writer->mCursorX;
        nw::font::WideTextWriter* writer2 = context->mWriter;
        s32 tabWidth = writer2->mTabWidth;
        if (tabWidth > 0) {
            if (writer2->mIsWidthFixed) {
                fixedWidth = writer2->mFixedWidth;
            } else {
                fixedWidth = writer2->getFontWidth();
            }
            f32 originX = context->mOriginX;
            f32 tabSize = (f32)tabWidth * fixedWidth;
            writer2->mCursorX = originX + tabSize * (f32)(toInt((writer2->mCursorX - originX) / tabSize) + 1);
        }
        rect->mRight = writer->mCursorX;
        rect->mTop = writer->mCursorY;
        f32 fontHeight_ = writer->getFontHeight();
        f32 top = rect->mTop;
        f32 bottom = fontHeight_ + top;
        rect->mBottom = bottom;
        f32 left = rect->mLeft;
        f32 right = rect->mRight;
        if (!(right - left >= 0.0f)) {
            minX = right;
        } else {
            minX = left;
            left = right;
        }
        rect->mLeft = minX;
        rect->mRight = left;
        if (!(bottom - top >= 0.0f)) {
            minY = bottom;
        } else {
            minY = top;
            top = bottom;
        }
        rect->mTop = minY;
        rect->mBottom = top;
        return 1;
    }
    if (code != 0xA) return 0;
    nw::font::WideTextWriter* writer3 = context->mWriter;
    rect->mRight = writer3->mCursorX;
    rect->mTop = writer3->mCursorY;
    nw::font::WideTextWriter* writer4 = context->mWriter;
    f32 originX2 = context->mOriginX;
    nw::font::Font* font = writer4->mFont;
    f32 cursorY = writer4->mCursorY;
    if (font) font = (nw::font::Font*)vcall<s32>(font, 0x24);
    f32 scaleY = writer4->mScaleY;
    f32 lineSpace = writer4->mLineSpace;
    writer4->mCursorX = originX2;
    writer4->mCursorY = cursorY + (lineSpace + (f32)(s32)font * scaleY);
    rect->mLeft = writer3->mCursorX;
    f32 cursorY2 = writer3->mCursorY;
    f32 bottom2 = cursorY2 + context->mWriter->getFontHeight();
    rect->mBottom = bottom2;
    f32 left2 = rect->mLeft;
    f32 right2 = rect->mRight;
    f32 top2 = rect->mTop;
    if (!(right2 - left2 >= 0.0f)) {
        minX2 = right2;
    } else {
        minX2 = left2;
        left2 = right2;
    }
    rect->mLeft = minX2;
    rect->mRight = left2;
    if (!(bottom2 - top2 >= 0.0f)) {
        minY2 = bottom2;
    } else {
        minY2 = top2;
        top2 = bottom2;
    }
    rect->mTop = minY2;
    rect->mBottom = top2;
    return 3;
}

nw::font::WideTagProcessorBase::~WideTagProcessorBase()
{

}
