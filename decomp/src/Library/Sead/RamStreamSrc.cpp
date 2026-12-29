#include "Library/Sead/RamStreamSrc.hpp"

#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32 sead::RamStreamSrc::read(void* data, u32 size)
{
    u32 pos = mPos;
    u32 bufferSize = mSize;
    u32 readSize = size;
    if (pos + readSize > bufferSize) readSize = bufferSize - pos;
    memcpy(data, &mBuffer[pos], readSize);
    mPos += readSize;
    return readSize;
}

void sead::RamStreamSrc::skip(s32 offset)
{
    s32 skipSize = offset;
    u32 pos = mPos;
    if (offset > 0) {
        u32 size = mSize;
        if (pos + skipSize <= size) goto LE;
        skipSize = size - pos;
    }
    if (skipSize < 0 && pos < (u32)-skipSize) skipSize = -pos;
LE:;
    mPos = pos + skipSize;
}

u32 sead::RamStreamSrc::write(void* data, u32 size)
{
    u32 pos = mPos;
    u32 writeSize = size;
    u32 bufferSize = mSize;
    if (pos + writeSize > bufferSize) writeSize = bufferSize - pos;
    memcpy(&mBuffer[pos], data, writeSize);
    mPos += writeSize;
    return writeSize;
}

void sead::RamStreamSrc::rewind()
{
    mPos = 0;
}

bool sead::RamStreamSrc::flush()
{
    return true;
}
