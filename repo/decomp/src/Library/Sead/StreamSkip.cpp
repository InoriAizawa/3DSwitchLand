#include "Library/Sead/Stream.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Types.hpp"

void sead::Stream::skip(u32 size)
{
    sead::TextStreamFormat* format = mFormat;
    format->skip(mSrc, size);
}

void sead::Stream::rewind()
{
    sead::TextStreamFormat* format = mFormat;
    format->rewind(mSrc);
}
