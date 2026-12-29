#include "Library/Nw/WaveSoundLoadTask.hpp"

#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/SoundFileTable.hpp"
#include "Library/Nw/WaveArchiveCheck.hpp"
#include "Library/Nw/WaveSoundFileReader.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool nw::snd::internal::SoundArchiveLoader::loadWaveArchiveByWaveSoundFile(void* waveSoundFile, s32 index, nw::snd::SoundMemoryAllocatable* allocator)
{
    nw::snd::internal::WaveSoundNoteInfo waveSoundNoteInfo;
    s32 waveSoundFileReader[2];
    if (waveSoundFile) {
        new (waveSoundFileReader) nw::snd::internal::WaveSoundFileReader(waveSoundFile);
        waveSoundNoteInfo.mAdshr.mAttack = 0;
        waveSoundNoteInfo.mAdshr.mDecay = 0;
        waveSoundNoteInfo.mAdshr.mSustain = 0;
        waveSoundNoteInfo.mAdshr.mHold = 0;
        waveSoundNoteInfo.mAdshr.mRelease = 0;
        if (((nw::snd::internal::WaveSoundFileReader*)waveSoundFileReader)->readNoteInfo(&waveSoundNoteInfo, index, 0) && loadWaveArchive(waveSoundNoteInfo.mWaveArchiveId, waveSoundNoteInfo.mWaveIndex, allocator, 8, 0)) return true;
    }
    return false;
}

void nw::snd::internal::WaveSoundLoadTask::execute()
{
    void* callback;
    nw::snd::SoundDataManager* soundDataManager;
    bool isWaveArchiveLoaded;
    if (!mWaveSoundData.mAddress) {
        s32 itemId = mWaveSoundData.mItemId;
        if (itemId != -1) {
            bool isLoaded = ((nw::snd::internal::SoundArchiveLoader&)*mPlayerHeapDataManager).loadItem(itemId, (nw::snd::SoundMemoryAllocatable*)mPlayerHeap, 2, 0);
            if (!isLoaded) {
                callback = mCallback;
                if (callback) goto L2F;
            }
            mWaveSoundData.mAddress = ((nw::snd::internal::SoundArchiveLoader&)*mPlayerHeapDataManager).getFileAddressOfItem(itemId);
        }
    }
    soundDataManager = mSoundDataManager;
    isWaveArchiveLoaded = nw::snd::internal::isWaveSoundWaveArchiveLoaded((nw::ut::BinaryFileHeader*)mWaveSoundData.mAddress, mIndex, mSoundArchive, soundDataManager ? &((nw::snd::internal::SoundArchiveLoader&)*soundDataManager) : (nw::snd::internal::SoundArchiveLoader*)(void*)soundDataManager);
    if (isWaveArchiveLoaded || ((nw::snd::internal::SoundArchiveLoader&)*mPlayerHeapDataManager).loadWaveArchiveByWaveSoundFile(mWaveSoundData.mAddress, mIndex, (nw::snd::SoundMemoryAllocatable*)mPlayerHeap)) {
        void* callback2 = mCallback;
        if (callback2) {
            ((void (*)(s32, s32, s32))callback2)(1, (s32)&mWaveSoundData, (s32)mCallbackArg);
            return;
        }
    } else {
        callback = mCallback;
        if (callback) goto L2F;
    }
    return;
L2F:;
    ((void (*)(s32, s32, s32))callback)(0, 0, (s32)mCallbackArg);
}
