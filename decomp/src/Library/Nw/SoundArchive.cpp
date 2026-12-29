#include "Library/Nw/SoundArchive.hpp"

#include "Library/Nw/MemorySoundArchive.hpp"
#include "Library/Nw/RomFileStreamPart.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Types.hpp"

nw::snd::internal::RomFileStream* nw::snd::SoundArchive::openFileStream(u32 fileId, void* buffer, u32 size)
{
    nw::snd::SoundArchiveFileInfo soundArchiveFileInfo;
    soundArchiveFileInfo.mFileSize = -1;
    soundArchiveFileInfo.mOffsetFromFileBlock = -1;
    soundArchiveFileInfo.mExternalFilePath = NULL;
    nw::snd::internal::RomFileStream* result = (nw::snd::internal::RomFileStream*)mFileReader->readFileInfo(fileId, &soundArchiveFileInfo);
    if (result) {
        const char* externalFilePath = soundArchiveFileInfo.mExternalFilePath;
        if (!externalFilePath) return openStream(buffer, size, soundArchiveFileInfo.mOffsetFromFileBlock + mFileBlockOffset, soundArchiveFileInfo.mFileSize);
        result = openExtStreamImpl(buffer, size, externalFilePath, 0, 0);
    }
    return result;
}

nw::snd::SoundArchive::SoundArchive()
{
    mFileReader = NULL;
    mExtFileRoot[0] = 0x2F;
    mExtFileRoot[1] = 0;
}

nw::snd::SoundArchive::~SoundArchive()
{

}
