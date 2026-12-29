#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Types.hpp"

bool nw::snd::internal::SoundArchiveLoader::loadItemByLabel(const char* label, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize)
{
    return loadItem(mSoundArchive->getItemId(label), allocator, loadFlag, loadBlockSize);
}
