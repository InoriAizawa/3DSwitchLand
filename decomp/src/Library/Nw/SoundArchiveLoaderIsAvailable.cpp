#include "Library/Nw/SoundArchiveLoaderIsAvailable.hpp"

#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Types.hpp"

bool nw::snd::internal::SoundArchiveLoader::isAvailable()
{
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (soundArchive && soundArchive->isAvailable()) return true;
    return false;
}

void* nw::snd::internal::SoundArchiveLoader::getFileAddressFromArchive(u32 fileId)
{
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (!soundArchive) return soundArchive;
    return soundArchive->getFileAddress(fileId);
}

void nw::snd::internal::SoundArchiveLoader::setSoundArchive(nw::snd::SoundArchive* soundArchive)
{
    mSoundArchive = soundArchive;
}
