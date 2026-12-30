#include "Library/Sead/AudioPlayerCtr.hpp"

#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Sead/AudioDataMgr.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "Types.hpp"

extern u8 data_003D71FC[];

void sead::AudioPlayerCtr::loadData(u32 itemId, u32 loadFlag)
{
    sead::loadAudioData(mAudioDataMgr, itemId, loadFlag, 0, NULL);
}

sead::AudioPlayerCtr::AudioPlayerCtr()
{
    unkC0 = (s32)data_003D71FC;
}

s32 sead::loadAudioData(sead::AudioDataMgr* dataMgr, u32 itemId, u32 loadFlag, s32 a4, sead::SoundHeap* heap)
{
    sead::SoundHeap* dataHeap = heap;
    if (!dataHeap) {
        dataHeap = dataMgr->mSoundHeap;
        if (!dataHeap) return 0;
    }
    if (((nw::snd::internal::SoundArchiveLoader&)*dataMgr).isAvailable()) return ((nw::snd::internal::SoundArchiveLoader&)*dataMgr).loadItem(itemId, (nw::snd::SoundMemoryAllocatable*)dataHeap, loadFlag, a4);
    return 0;
}

void sead::AudioPlayerCtr::readSoundInfo(nw::snd::SequenceSoundInfo* info, u32 soundId)
{
    mAudioDataMgr->getSoundArchive()->readSequenceSoundInfo(soundId, info);
}
