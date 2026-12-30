#include "Library/Nw/RomFileStream.hpp"
#include "Library/Nw/RomFileStreamPart.hpp"
#include "Types.hpp"

s32 nw::snd::internal::RomFileStream::read(void* buffer, u32 size)
{
    u32 position = mFilePosition.mPosition;
    s32 end = mStartOffset + mLength;
    s32 readEnd = position + size;
    if ((u32)end < (u32)readEnd) size = (s32)(end - position) + 0x1F;
    if ((u32)end < (u32)readEnd) size &= ~0x1F;
    return nw::ut::RomFileStream::read(buffer, size);
}

void nw::snd::internal::RomFileStream::seek(s32 offset, s32 origin)
{
    u32 base;
    s32 newPosition;
    if (origin == 0) {
        base = mStartOffset;
    } else {
        if (origin != 1) {
            if (origin != 2) return;
            newPosition = mStartOffset + mLength - offset;
            goto LA;
        }
        base = mFilePosition.mPosition;
    }
    newPosition = offset + base;
LA:;
    s32 limit = mStartOffset;
    if (limit <= newPosition) {
        limit += mLength;
        if (limit >= newPosition) goto L12;
    }
    newPosition = limit;
L12:;
    nw::ut::RomFileStream::seek(newPosition, 0);
}
