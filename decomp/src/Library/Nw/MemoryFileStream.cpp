#include "Library/Nw/MemoryFileStream.hpp"

#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::snd::internal::MemoryFileStream::read(void* buffer, u32 size)
{
    s32 position = mPosition;
    s32 restSize = mSize - position;
    u32 readSize = (u32)restSize >= size ? (s32)size : restSize;
    memcpy(buffer, (u8*)mData + position, readSize);
    return readSize;
}

void nw::snd::internal::MemoryFileStream::seek(s32 offset, s32 origin)
{
    if (origin != 0) {
        if (origin == 1) {
            offset += mPosition;
        } else {
            if (origin != 2) return;
            offset = mSize - offset;
        }
    }
    mPosition = offset;
}

void nw::snd::internal::MemoryFileStream::close()
{
    mData = NULL;
    mSize = 0;
    mPosition = 0;
}

bool nw::snd::internal::MemoryFileStream::canRead()
{
    return true;
}

bool nw::snd::internal::MemoryFileStream::canSeek()
{
    return true;
}
