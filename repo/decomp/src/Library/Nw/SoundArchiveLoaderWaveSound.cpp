#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/SoundType.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Nw/WaveSoundFileReader.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool nw::snd::internal::SoundArchiveLoader::loadWaveSound(u32 soundId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize, u32 waveSoundSetId)
{
    s32 waveSoundFileReader[2];
    s32 infos[8];
    s32 fileId = mSoundArchive->getItemFileId(soundId);
    if ((s32)(loadFlag & 2) == 0) {
        if ((s32)(loadFlag & 8) == 0) return true;
    } else {
        void* loadedFile = loadFile(fileId, allocator, loadBlockSize, false);
        if (!loadedFile) return false;
        if ((s32)(loadFlag & 8) == 0) return true;
    }
    void* waveSoundFile = getFileAddress(fileId);
    if (!waveSoundFile) {
        s32* waveArchiveTable = mSoundArchive->getWaveArchiveTable((s32)waveSoundSetId == -1 ? (s32)soundId : (s32)waveSoundSetId);
        for (s32 i = 0; (u32)*waveArchiveTable > (u32)i; i++) {
            if ((s32)(loadFlag & 8) != 0 && !loadFile(mSoundArchive->getItemFileId(waveArchiveTable[i + 1]), allocator, loadBlockSize, true)) return false;
        }
    } else {
        field<u8>(infos, 0x1C) = 0;
        field<s32>(infos, 0x18) = 0;
        field<u8>(infos, 0x1D) = 0;
        bool isRead = mSoundArchive->readWaveSoundInfo(soundId, (nw::snd::WaveSoundInfo*)((s32)infos + 0x14));
        if (!isRead) return false;
        s32 waveSoundIndex = field<s32>(infos, 0x14);
        new (waveSoundFileReader) nw::snd::internal::WaveSoundFileReader(waveSoundFile);
        field<u8>(infos, 0x8) = 0;
        field<u8>(infos, 0x9) = 0;
        field<u8>(infos, 0xA) = 0;
        field<u8>(infos, 0xB) = 0;
        field<u8>(infos, 0xC) = 0;
        bool isNoteRead = ((nw::snd::internal::WaveSoundFileReader*)waveSoundFileReader)->readNoteInfo((nw::snd::internal::WaveSoundNoteInfo*)infos, waveSoundIndex, 0);
        if (!isNoteRead || !loadWaveArchive(field<s32>(infos, 0x0), field<s32>(infos, 0x4), allocator, loadFlag, loadBlockSize)) return false;
    }
    return true;
}

bool nw::snd::internal::SoundArchiveLoader::loadSoundGroup(u32 soundGroupId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize)
{
    nw::snd::SequenceSoundInfo sequenceSoundInfo;
    nw::snd::SoundGroupInfo soundGroupInfo;
    s32 bankIdPos;
    s32 i;
    soundGroupInfo.mStartId = -1;
    soundGroupInfo.mFileIdTable = 0;
    soundGroupInfo.mEndId = -1;
    if (mSoundArchive->readSoundGroupInfo(soundGroupId, &soundGroupInfo)) {
        s32 startId = soundGroupInfo.mStartId;
        if (startId != -1) {
            SoundType soundType = mSoundArchive->getSoundType(startId);
            if (soundType == cSoundType_Sequence) {
                s32 soundId = soundGroupInfo.mStartId;
                while ((u32)soundGroupInfo.mEndId >= (u32)soundId) {
                    if ((s32)(loadFlag & 1) == 0) {
                        if ((s32)(loadFlag & 0xC) == 0) goto L56;
                    } else {
                        if (!loadFile(mSoundArchive->getItemFileId(soundId), allocator, loadBlockSize, false)) return false;
                        if ((s32)(loadFlag & 0xC) == 0) goto L56;
                    }
                    sequenceSoundInfo.mStartOffset = 0;
                    sequenceSoundInfo.mChannelPriority = 0;
                    bankIdPos = (s32)&sequenceSoundInfo;
                    i = 2;
                    sequenceSoundInfo.mAllocateTrackFlags = 0;
                    sequenceSoundInfo.mIsReleasePriorityFix = false;
                    do {
                        field<s32>(bankIdPos, 0x4) = -1;
                        i--;
                        field<s32>(bankIdPos, 0x8) = -1;
                        bankIdPos += 8;
                    } while (i != 0);
                    if (!mSoundArchive->readSequenceSoundInfo(soundId, &sequenceSoundInfo)) return false;
                    for (s32 j = 0; (u32)j < 4; j++) {
                        s32 bankId = sequenceSoundInfo.mBankIds[j];
                        if (bankId != -1 && !loadBank(bankId, allocator, loadFlag, loadBlockSize)) return false;
                    }
                L56:;
                    soundId++;
                }
            } else if (soundType == cSoundType_Wave) {
                s32 waveSoundId = soundGroupInfo.mStartId;
                while ((u32)soundGroupInfo.mEndId >= (u32)waveSoundId) {
                    sequenceSoundInfo.mStartOffset = soundGroupId;
                    if (!loadWaveSound(waveSoundId, allocator, loadFlag, loadBlockSize, sequenceSoundInfo.mStartOffset)) return false;
                    waveSoundId++;
                }
            }
        }
        return true;
    }
    return false;
}
