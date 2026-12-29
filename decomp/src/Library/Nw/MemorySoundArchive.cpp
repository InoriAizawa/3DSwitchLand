#include "Library/Nw/MemorySoundArchive.hpp"

#include "Library/Nw/RomFileStreamPart.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D8C68[];

nw::snd::internal::RomFileStream* nw::snd::MemorySoundArchive::openStream(void* buffer, u32 bufferSize, s32 startOffset, u32 length)
{
    void* data = mData;
    if (!data || bufferSize < 32 || !buffer) return NULL;
    field<u8>(buffer, 0x4) = 0;
    field<s32>(buffer, 0xC) = 0;
    field<s32>(buffer, 0x10) = 0;
    field<s32>(buffer, 0x14) = (s32)((u8*)data + startOffset);
    field<s32>(buffer, 0x18) = length;
    field<s32>(buffer, 0x0) = (s32)data_003D8C68;
    field<s32>(buffer, 0x1C) = 0;
    return (nw::snd::internal::RomFileStream*)buffer;
}

nw::snd::MemorySoundArchive::MemorySoundArchive()
{
    mData = NULL;
}

nw::snd::MemorySoundArchive::~MemorySoundArchive()
{

}

nw::snd::internal::RomFileStream* nw::snd::MemorySoundArchive::openExtStream(void* buffer, u32 bufferSize, const char* path, s32 startOffset, u32 length)
{
    return NULL;
}

void* nw::snd::MemorySoundArchive::getFileAddress(u32 fileId)
{
    nw::snd::SoundArchiveFileInfo soundArchiveFileInfo;
    soundArchiveFileInfo.mFileSize = -1;
    soundArchiveFileInfo.mOffsetFromFileBlock = -1;
    soundArchiveFileInfo.mExternalFilePath = NULL;
    s32 result = readFileInfo(fileId, &soundArchiveFileInfo);
    if (result != 0) {
        void* data = mData;
        s32 fileBlockOffset = mArchiveReader.getFileBlockOffset();
        result = (s32)((u8*)data + fileBlockOffset + soundArchiveFileInfo.mOffsetFromFileBlock);
    }
    return (void*)result;
}

bool nw::snd::SoundArchive::readFileInfo(u32 fileId, nw::snd::SoundArchiveFileInfo* outInfo)
{
    return mFileReader->readFileInfo(fileId, outInfo);
}
