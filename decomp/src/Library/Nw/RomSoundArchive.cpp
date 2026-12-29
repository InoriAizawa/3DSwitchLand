#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/S_003D7C0C.hpp"
#include "Library/Nw/RomFileStream.hpp"
#include "Library/Nw/RomFileStreamPart.hpp"
#include "Library/Nw/RomSoundArchive.hpp"
#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D8BAC[];

void nw::snd::SoundArchive::finalize()
{
    mFileReader = NULL;
    mExtFileRoot[0] = 0x2F;
    mExtFileRoot[1] = 0;
}

void nw::snd::internal::SoundArchiveFileReader::finalize()
{
    mStringBlock = NULL;
    mInfoBlock = NULL;
    field<s32>(this, 0x40) = 0;
}

nw::snd::internal::RomFileStream* nw::snd::RomSoundArchive::openStream(void* buffer, u32 bufferSize, s32 startOffset, u32 length)
{
    if (!mIsOpened || bufferSize < 0x44 || !buffer) return NULL;
    new (buffer) nw::ut::RomFileStream(&mFile, false);
    field<s32>(buffer, 0x0) = (s32)data_003D8BAC;
    field<s32>(buffer, 0x3C) = startOffset;
    field<s32>(buffer, 0x40) = length;
    if ((s32)length == 0) field<s32>(buffer, 0x40) = field<s32>(buffer, 0x14);
    ((nw::ut::RomFileStream*)buffer)->nw::ut::RomFileStream::seek(startOffset, 0);
    return (nw::snd::internal::RomFileStream*)buffer;
}

nw::snd::RomSoundArchive::RomSoundArchive()
{
    mFile.mFile.mFile = 0;
    mFile.mFile.mPositionLow = 0;
    mFile.mFile.mPositionHigh = 0;
    mFile.mFile.mSizeLow = 0;
    mFile.mFile.mSizeHigh = 0;
    S_003D7C0C* s_003D7C0C = data_003D7C0C;
    field<s32>(this, 0x150) = (s32)s_003D7C0C;
    field<s32>(this, field<s32>(s_003D7C0C, -0x30) + 0x150) = data_003D7C18;
    mIsOpened = false;
}

nw::snd::RomSoundArchive::~RomSoundArchive()
{
    bool isOpened = mIsOpened;
    if (isOpened) {
        s32 fileHandle = mFile.mFile.mFile;
        if ((fileHandle & ~1) != 0) {
            nn::fs::closeFile((void*)(fileHandle & ~1));
            mFile.mFile.mFile = 0;
        }
        mArchiveReader.finalize();
        mIsOpened = false;
    }
    finalize();
    s32 restFileHandle = mFile.mFile.mFile;
    if ((restFileHandle & ~1) != 0) {
        nn::fs::closeFile((void*)(restFileHandle & ~1));
        mFile.mFile.mFile = 0;
    }
}

nw::snd::internal::RomFileStream* nw::snd::RomSoundArchive::openExtStream(void* buffer, u32 bufferSize, const char* path, s32 startOffset, u32 length)
{
    if (!mIsOpened || bufferSize < 0x44 || !buffer) return NULL;
    new (buffer) nw::ut::RomFileStream(path);
    field<s32>(buffer, 0x0) = (s32)data_003D8BAC;
    field<s32>(buffer, 0x3C) = startOffset;
    field<s32>(buffer, 0x40) = length;
    if ((s32)length == 0) field<s32>(buffer, 0x40) = field<s32>(buffer, 0x14);
    ((nw::ut::RomFileStream*)buffer)->nw::ut::RomFileStream::seek(startOffset, 0);
    return (nw::snd::internal::RomFileStream*)buffer;
}

void* nw::snd::RomSoundArchive::getFileAddress(u32 fileId)
{
    return NULL;
}
