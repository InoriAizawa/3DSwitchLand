#include "Library/Sead/Stream.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::Stream::writeS16(s16 value)
{
    sead::TextStreamFormat* format = mFormat;
    format->writeS16(mSrc, field<u8>(this, 0xC), value);
}

void sead::Stream::writeS32(s32 value)
{
    sead::TextStreamFormat* format = mFormat;
    format->writeS32(mSrc, field<u8>(this, 0xC), value);
}

void sead::Stream::writeU16(u16 value)
{
    sead::TextStreamFormat* format = mFormat;
    format->writeU16(mSrc, field<u8>(this, 0xC), value);
}
