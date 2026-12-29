#include "Library/Sead/MemorySoundArchive.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Nw/MemorySoundArchive.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Types.hpp"

bool nw::snd::MemorySoundArchive::initialize(void* data)
{
    mArchiveReader.initialize(data);
    nw::snd::SoundArchive::initialize(&mArchiveReader);
    s32 infoBlockOffset_ = mArchiveReader.getInfoBlockOffset();
    mArchiveReader.getInfoBlockSize();
    mArchiveReader.setInfoBlock((u8*)data + infoBlockOffset_);
    s32 stringBlockOffset_ = mArchiveReader.getStringBlockOffset();
    u32 stringBlockSize = mArchiveReader.getStringBlockSize();
    if (stringBlockOffset_ != -1 && (s32)stringBlockSize != -1) mArchiveReader.setStringBlock((u8*)data + stringBlockOffset_);
    mData = data;
    return true;
}

void nw::snd::MemorySoundArchive::finalize()
{
    mData = NULL;
    mArchiveReader.finalize();
    nw::snd::SoundArchive::finalize();
}

bool sead::MemorySoundArchive::open(const char* path)
{
    ((nw::snd::MemorySoundArchive&)*this).initialize((void*)path);
    return true;
}

sead::MemorySoundArchive::~MemorySoundArchive()
{
    nw::snd::MemorySoundArchive& archive = *this;
    if (((nw::snd::SoundArchive*)&archive)->isAvailable()) archive.finalize();
}
