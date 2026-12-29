#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Sead/AudioDataMgr.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "Types.hpp"

bool sead::AudioDataMgr::loadData(const char* label, u32 loadFlag, u32 loadBlockSize, sead::SoundHeap* heap)
{
    sead::SoundHeap* soundHeap = heap;
    if (!soundHeap) {
        soundHeap = mSoundHeap;
        if (!soundHeap) return false;
    }
    if (((nw::snd::internal::SoundArchiveLoader&)*this).isAvailable()) return ((nw::snd::internal::SoundArchiveLoader&)*this).loadItemByLabel(label, (nw::snd::SoundMemoryAllocatable*)soundHeap, loadFlag, loadBlockSize);
    return false;
}
