#include "Library/Nw/RomFileStream.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/S_003D7C0C.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Rail/RailRiderIsReachedStart.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::ut::RomFileStream::seek(s32 offset, s32 origin)
{
    mFilePosition.seek(offset, origin);
}

// Origin 0 is the start, 1 the current position, 2 the end.
void nw::ut::FilePosition::seek(s32 offset, s32 origin)
{
    u32 position = 0;
    if (origin == 0) {
        mPosition = position;
    } else if (origin != 1 && origin == 2) {
        mPosition = mFileSize;
    }
    if (offset != 0) {
        u32 fileSize = mFileSize;
        s32 newPosition = mPosition + offset;
        if ((s32)(position - position - ((fileSize >= (u32)newPosition) ^ 1)) < 0) {
            position = fileSize;
        } else if ((s32)(position - position - (((u32)newPosition >= position) ^ 1)) >= 0) {
            position = newPosition;
        }
        mPosition = position;
    }
}

u32 nw::ut::FilePosition::skip(s32 offset)
{
    if (offset != 0) {
        u32 fileSize = mFileSize;
        u32 position = 0;
        s32 newPosition = mPosition + offset;
        if ((s32)(position - position - ((fileSize >= (u32)newPosition) ^ 1)) < 0) {
            position = fileSize;
        } else if ((s32)(position - position - (((u32)newPosition >= position) ^ 1)) >= 0) {
            position = newPosition;
        }
        mPosition = position;
    }
    return mPosition;
}

s32 nw::ut::RomFileStream::read(void* buffer, u32 size)
{
    vcall<void>(mFile, 0xC, (s64)mFilePosition.mPosition, 0);
    s32 readSize = vcall<s32>(mFile, 0x2C, (s32)buffer, size);
    if (readSize > 0) mFilePosition.skip(readSize);
    return readSize;
}

void nw::ut::RomFileStream::close()
{
    if (mClosesFile) {
        bool isOpen = mIsOpen;
        if (isOpen) {
            nn::fs::FileInputStream* file = mFile;
            s32 fileHandle = file->mFile.mFile;
            if ((fileHandle & ~1) != 0) {
                nn::fs::closeFile((void*)(fileHandle & ~1));
                file->mFile.mFile = 0;
            }
            mIsOpen = false;
        }
    }
}

nw::ut::RomFileStream::RomFileStream(const char* path)
{
    s32 widePath[131];
    mIsOpen = false;
    unkC = 0;
    unk10 = 0;
    mFilePosition.mFileSize = 0;
    mFilePosition.mPosition = 0;
    mOwnFile.mFile.mFile = 0;
    mOwnFile.mFile.mPositionLow = 0;
    mOwnFile.mFile.mPositionHigh = 0;
    mOwnFile.mFile.mSizeLow = 0;
    mOwnFile.mFile.mSizeHigh = 0;
    S_003D7C0C* s_003D7C0C = data_003D7C0C;
    field<s32>(this, 0x1C) = (s32)s_003D7C0C;
    field<s32>(this, field<s32>(s_003D7C0C, -0x30) + 0x1C) = data_003D7C18;
    mIsOpen = false;
    mOwnsFile = false;
    s32 pathSize = mbstowcs(NULL, path, 0) + 1;
    if ((u32)pathSize > 0x106) pathSize = 0x106;
    mbstowcs((const char16*)widePath, path, pathSize);
    mOwnFile.mFile.mSizeLow = 0;
    mOwnFile.mFile.mSizeHigh = 0;
    mOwnFile.mFile.mPositionLow = 0;
    mOwnFile.mFile.mPositionHigh = 0;
    s32 result = mOwnFile.mFile.tryOpen((const char16*)widePath, 1);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    mFile = &mOwnFile;
    mFilePosition.mFileSize = vcall<s32>((&mOwnFile), 0x24);
    mFilePosition.seek(0, 0);
    mOwnsFile = true;
    mClosesFile = true;
    mIsOpen = true;
}

nw::ut::RomFileStream::RomFileStream(nn::fs::FileInputStream* file, bool closesFile)
{
    mIsOpen = false;
    unkC = 0;
    unk10 = 0;
    mFilePosition.mFileSize = 0;
    mFilePosition.mPosition = 0;
    mOwnFile.mFile.mFile = 0;
    mOwnFile.mFile.mPositionLow = 0;
    mOwnFile.mFile.mPositionHigh = 0;
    mOwnFile.mFile.mSizeLow = 0;
    mOwnFile.mFile.mSizeHigh = 0;
    S_003D7C0C* s_003D7C0C = data_003D7C0C;
    field<s32>(this, 0x1C) = (s32)s_003D7C0C;
    field<s32>(this, field<s32>(s_003D7C0C, -0x30) + 0x1C) = data_003D7C18;
    mIsOpen = false;
    mOwnsFile = false;
    mFile = file;
    mFilePosition.mFileSize = vcall<s32>(file, 0x24);
    mFilePosition.seek(0, 0);
    mOwnsFile = false;
    mClosesFile = closesFile;
    mIsOpen = true;
}

bool nw::ut::RomFileStream::canRead()
{
    return true;
}

bool nw::ut::RomFileStream::canSeek()
{
    return true;
}
