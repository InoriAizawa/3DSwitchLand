#include "Library/Nw/SequenceSoundLoadTask.hpp"

#include "Library/Nw/BankFileReader.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/SoundFileTable.hpp"
#include "Library/Nw/WaveArchiveCheck.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::internal::SequenceSoundLoadTask::execute()
{
    if (!mSequenceData.mAddress) {
        s32 itemId = mSequenceData.mItemId;
        if (itemId != -1) {
            bool isLoaded = ((nw::snd::internal::SoundArchiveLoader&)*mPlayerHeapDataManager).loadItem(itemId, (nw::snd::SoundMemoryAllocatable*)mPlayerHeap, 1, 0);
            if (!isLoaded) {
                void* callback = mCallback;
                if (callback) {
                    ((void (*)(s32, s32, s32, s32))callback)(0, 0, 0, (s32)mCallbackArg);
                    return;
                }
            }
            mSequenceData.mAddress = ((nw::snd::internal::SoundArchiveLoader&)*mPlayerHeapDataManager).getFileAddressOfItem(itemId);
        }
    }
    for (s32 i = 0; (u32)i < 4; i++) {
        s32 bankSlot = (s32)((u8*)this + i * 8);
        if (field<s32>(bankSlot, 0x3C) == 0) {
            s32 bankId = field<s32>(bankSlot, 0x38);
            if (bankId == -1) goto L60;
            bool isBankLoaded = ((nw::snd::internal::SoundArchiveLoader&)*mPlayerHeapDataManager).loadItem(bankId, (nw::snd::SoundMemoryAllocatable*)mPlayerHeap, 4, 0);
            if (!isBankLoaded) {
                void* callback2 = mCallback;
                if (callback2) {
                    ((void (*)(s32, s32, s32, s32))callback2)(0, 0, 0, (s32)mCallbackArg);
                    return;
                }
            }
            field<s32>(bankSlot, 0x3C) = (s32)((nw::snd::internal::SoundArchiveLoader&)*mPlayerHeapDataManager).getFileAddressOfItem(bankId);
        }
        if (field<s32>(bankSlot, 0x38) != -1) {
            nw::snd::SoundDataManager* soundDataManager = mSoundDataManager;
            bool isWaveArchiveLoaded = nw::snd::internal::isBankWaveArchiveLoaded((nw::ut::BinaryFileHeader*)field<s32>(bankSlot, 0x3C), mSoundArchive, soundDataManager ? &((nw::snd::internal::SoundArchiveLoader&)*soundDataManager) : (nw::snd::internal::SoundArchiveLoader*)(void*)soundDataManager);
            if (!isWaveArchiveLoaded && !((nw::snd::internal::SoundArchiveLoader&)*mPlayerHeapDataManager).loadWaveArchiveByBankFile((void*)field<s32>(bankSlot, 0x3C), (nw::snd::SoundMemoryAllocatable*)mPlayerHeap)) {
                ((void (*)(s32, s32, s32, s32))mCallback)(0, 0, 0, (s32)mCallbackArg);
                return;
            }
        }
    L60:;
    }
    void* callback3 = mCallback;
    if (!callback3) return;
    ((void (*)(s32, s32, s32, s32))callback3)(1, (s32)&mSequenceData, (s32)mBanks, (s32)mCallbackArg);
}

bool nw::snd::internal::SoundArchiveLoader::loadWaveArchiveByBankFile(void* bankFile, nw::snd::SoundMemoryAllocatable* allocator)
{
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    s32 bankFileReader[2];
    if (bankFile) {
        new (bankFileReader) nw::snd::internal::BankFileReader(bankFile);
        void* waveIdTable = ((nw::snd::internal::BankFileReader*)bankFileReader)->getWaveIdTable();
        for (s32 i = 0; (u32)field<s32>(waveIdTable, 0x0) > (u32)i; i++) {
            s32 waveId = (s32)((u32)field<s32>(waveIdTable, 0x0) > (u32)i ? (u8*)waveIdTable + i * 8 + 0x4 : NULL);
            if (waveId == 0) return false;
            s32 waveArchiveId = field<s32>(waveId, 0x0);
            s32 waveIndex = field<s32>(waveId, 0x4);
            waveArchiveInfo.mFileId = -1;
            waveArchiveInfo.mIsLoadIndividual = false;
            bool isRead = mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo);
            if (!isRead) return false;
            if (!waveArchiveInfo.mIsLoadIndividual) {
                void* waveArchive = loadFile(mSoundArchive->getItemFileId(waveArchiveId), allocator, 0, true);
                if (!waveArchive) return false;
            } else {
                bool isLoaded = loadSingleWave(waveArchiveId, waveIndex, allocator, 0);
                if (!isLoaded) return false;
            }
        }
        return true;
    }
    return false;
}
