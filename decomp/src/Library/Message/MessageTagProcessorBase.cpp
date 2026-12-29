#include "Library/Message/MessageTagProcessorBase.hpp"

#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/CharStrmReaderInitialize.hpp"
#include "Library/Nw/WideTagProcessorBase.hpp"
#include "Library/Nw/WideTextWriter.hpp"
#include "Message/MessageTag.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

s32 al::MessageTagProcessorBase::process(s32 code, nw::font::PrintContext* context)
{
    s32 tag[1];
    s32 result;
    f32 fixedWidth;
    s32 tagCode = 0xE;
    if (code != tagCode) tagCode = 0xF;
    if (code == tagCode) {
        new (tag) al::MessageTag(context);
        s32 size = ((al::MessageTag*)tag)->getSize();
        context->mString = &context->mString[size];
        return 0;
    }
    if (code != 9) {
        if (code != 0xA) {
            result = 0;
        } else {
            nw::font::WideTextWriter* writer2 = context->mWriter;
            f32 originX2 = context->mOriginX;
            f32 lineHeight3 = writer2->getLineHeight();
            f32 cursorY = writer2->mCursorY;
            writer2->mCursorX = originX2;
            result = 3;
            writer2->mCursorY = lineHeight3 + cursorY;
        }
        return result;
    }
    nw::font::WideTextWriter* writer = context->mWriter;
    s32 tabWidth = writer->mTabWidth;
    if (tabWidth > 0) {
        if (writer->mIsWidthFixed) {
            fixedWidth = writer->mFixedWidth;
        } else {
            fixedWidth = writer->getFontWidth();
        }
        f32 originX = context->mOriginX;
        f32 tabPixelWidth = (f32)tabWidth * fixedWidth;
        writer->mCursorX = originX + tabPixelWidth * (f32)(toInt((writer->mCursorX - originX) / tabPixelWidth) + 1);
    }
    return 1;
}

s32 al::MessageTagProcessorBase::calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context)
{
    if (code != 0xE && code != 0xF) return ((nw::font::WideTagProcessorBase*)this)->nw::font::WideTagProcessorBase::calcRect(rect, code, context);
    al::MessageTag tag(context);
    context->mString = &context->mString[tag.getSize()];
    return 0;
}

al::MessageTagProcessorBase::MessageTagProcessorBase()
{

}

f32 nw::font::WideTextWriter::getLineHeight()
{
    nw::font::Font* font = mFont;
    if (font) font = (nw::font::Font*)vcall<s32>(font, 0x24);
    return mLineSpace + (f32)(s32)font * mScaleY;
}
