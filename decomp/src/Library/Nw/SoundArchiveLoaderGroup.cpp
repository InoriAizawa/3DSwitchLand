#include "Library/Nn/FsFileAccess.hpp"
#include "Library/Nw/BankFileReader.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/GroupFileReaderItem.hpp"
#include "Library/Nw/GroupItemLocationInfo.hpp"
#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/SoundType.hpp"
#include "Library/Nw/WaveArchiveFileBlock.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Nw/WaveSoundFileReader.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/TickTimeParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool nw::snd::internal::SoundArchiveLoader::loadSequenceSound(u32 soundId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize)
{
    nw::snd::SequenceSoundInfo sequenceSoundInfo;
    if ((s32)(loadFlag & 1) == 0) {
        if ((s32)(loadFlag & 0xC) == 0) return true;
    } else {
        if (!loadFile(mSoundArchive->getItemFileId(soundId), allocator, loadBlockSize, false)) return false;
        if ((s32)(loadFlag & 0xC) == 0) return true;
    }
    sequenceSoundInfo.mStartOffset = 0;
    sequenceSoundInfo.mChannelPriority = 0;
    sequenceSoundInfo.mAllocateTrackFlags = 0;
    sequenceSoundInfo.mIsReleasePriorityFix = false;
    s32 bankIdPos = (s32)&sequenceSoundInfo;
    s32 i = 2;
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
    return true;
}

bool nw::snd::internal::SoundArchiveLoader::loadWaveArchive(u32 waveArchiveId, s32 waveIndex, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize)
{
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    waveArchiveInfo.mFileId = -1;
    waveArchiveInfo.mIsLoadIndividual = false;
    if (mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo)) {
        if (!waveArchiveInfo.mIsLoadIndividual) {
            if ((s32)(loadFlag & 8) != 0 && !loadFile(mSoundArchive->getItemFileId(waveArchiveId), allocator, loadBlockSize, true)) return false;
        } else if (!loadSingleWave(waveArchiveId, waveIndex, allocator, loadBlockSize)) {
            return false;
        }
        return true;
    }
    return false;
}

void* nw::snd::internal::SoundArchiveLoader::loadWaveArchiveTable(u32 waveArchiveId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadBlockSize)
{
    u8 headerBuffer[0x2C + 0x1F];
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    s32 waveArchiveReader[3];
    void* header = (void*)(((s32)headerBuffer + 0x1F) & ~0x1F);
    s32 fileId = mSoundArchive->getItemFileId(waveArchiveId);
    void* fileAddressFromTable = getFileAddressFromTable(fileId);
    if (!fileAddressFromTable) {
        waveArchiveInfo.mFileId = -1;
        waveArchiveInfo.mIsLoadIndividual = false;
        if (mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo)) {
            s32 waveCount = waveArchiveInfo.mWaveCount;
            if (waveCount != 0 && readFile(fileId, header, 0x2C, 0, loadBlockSize) == 0x2C) {
                s32 tableOffset = nw::snd::internal::getWaveArchiveFileBlockOffset(header);
                if ((u32)nw::snd::internal::getWaveArchiveInfoBlockOffset(header) <= (u32)tableOffset) {
                    s32 bufferSize = tableOffset + (waveCount << 2) + 4;
                    void* buffer = (void*)vcall<s32>(allocator, 0x8, bufferSize);
                    void* deviceMemory = nn::os::getDeviceMemoryAddress();
                    s32 deviceMemoryEnd = (s32)((u8*)deviceMemory + nn::os::getDeviceMemorySize());
                    if (deviceMemory <= buffer && (u32)(s32)((u8*)buffer + bufferSize) <= (u32)deviceMemoryEnd && readFile(fileId, buffer, tableOffset, 0, loadBlockSize) == tableOffset) {
                        new (waveArchiveReader) nw::snd::internal::WaveArchiveFileReader(buffer, true);
                        field<u8>(buffer, tableOffset) = sWaveAddressTableSignature[0];
                        field<u8>(buffer, tableOffset + 0x1) = sWaveAddressTableSignature[1];
                        field<u8>(buffer, tableOffset + 0x2) = sWaveAddressTableSignature[2];
                        field<u8>(buffer, tableOffset + 0x3) = sWaveAddressTableSignature[3];
                        ((nw::snd::internal::WaveArchiveFileReader*)waveArchiveReader)->clearWaveAddressTable();
                        setFileAddress(fileId, buffer);
                        return buffer;
                    }
                }
            }
        }
        fileAddressFromTable = NULL;
    }
    return fileAddressFromTable;
}

// Enters the files that a group holds, and loads the items that it only refers to.
bool nw::snd::internal::SoundArchiveLoader::postProcessGroupFile(nw::ut::BinaryFileHeader* groupFile, nw::snd::SoundMemoryAllocatable* allocator, u32 loadBlockSize)
{
    nw::snd::internal::WaveSoundNoteInfo waveSoundNoteInfo;
    s32 waveSoundFileReader[14];
    nw::snd::internal::GroupItemLocationInfo item;
    s32 groupFileReader[3];
    new (groupFileReader) nw::snd::internal::GroupFileReader(groupFile);
    s32 itemIndex = 0;
    s32 itemCount = field<s32>(field<s32>(groupFileReader, 0x0), 0x0);
    if (itemCount != 0) {
        for (;;) {
            bool isItemRead = ((nw::snd::internal::GroupFileReader*)groupFileReader)->readGroupItemLocationInfo(&item, itemIndex);
            if (isItemRead) {
                s32 itemAddress = item.mAddress;
                if (itemAddress == 0) {
                    if (itemIndex == 0) break;
                } else {
                    setFileAddress(item.mFileId, (void*)itemAddress);
                }
                itemIndex++;
                if ((u32)itemIndex < (u32)itemCount) continue;
                if (0 == 0) goto L40;
                break;
            }
            return false;
        }
        u32 extraItemCount2 = ((nw::snd::internal::GroupFileReader*)groupFileReader)->getGroupItemExtraInfoNum();
        s32 extraItemIndex = 0;
        if ((s32)extraItemCount2 == 0) return true;
        for (;;) {
            bool isExtraItemRead2 = ((nw::snd::internal::GroupFileReader*)groupFileReader)->readGroupItemExtraInfo((nw::snd::internal::GroupItemExtraInfo*)&item, extraItemIndex);
            if (isExtraItemRead2 && !loadItem(item.mFileId, allocator, item.mAddress, loadBlockSize)) return false;
            extraItemIndex++;
            if ((u32)extraItemIndex >= extraItemCount2) return true;
        }
    }
L40:;
    u32 extraItemCount = ((nw::snd::internal::GroupFileReader*)groupFileReader)->getGroupItemExtraInfoNum();
    for (s32 i = 0; (u32)i < extraItemCount; i++) {
        bool isExtraItemRead = ((nw::snd::internal::GroupFileReader*)groupFileReader)->readGroupItemExtraInfo((nw::snd::internal::GroupItemExtraInfo*)&item, i);
        if (isExtraItemRead && (item.mAddress & 8) != 0) {
            s32 itemType = item.mFileId >> 0x18;
            if (itemType == 1) {
                SoundType soundType = mSoundArchive->getSoundType(item.mFileId);
                if (soundType == cSoundType_Sequence) {
                    u32 soundId = item.mFileId;
                    field<s32>(waveSoundFileReader, 0x1C) = 0;
                    field<u8>(waveSoundFileReader, 0x34) = 0;
                    s32 bankIdPos = (s32)waveSoundFileReader + 0x1C;
                    s32 j = 2;
                    field<s32>(waveSoundFileReader, 0x30) = 0;
                    field<u8>(waveSoundFileReader, 0x35) = 0;
                    do {
                        field<s32>(bankIdPos, 0x4) = -1;
                        j--;
                        field<s32>(bankIdPos, 0x8) = -1;
                        bankIdPos += 8;
                    } while (j != 0);
                    bool isSoundRead = mSoundArchive->readSequenceSoundInfo(soundId, (nw::snd::SequenceSoundInfo*)((s32)waveSoundFileReader + 0x1C));
                    if (isSoundRead) {
                        for (s32 k = 0; (u32)k < 4; k++) {
                            s32 bankId = field<s32>(waveSoundFileReader, k * 4 + 0x20);
                            if (bankId != -1) {
                                field<s32>(waveSoundFileReader, 0x18) = -1;
                                bool isBankRead = mSoundArchive->readBankInfo(bankId, (s32*)((s32)waveSoundFileReader + 0x18));
                                if (isBankRead) {
                                    void* fileAddressFromTable = getFileAddressFromTable(field<s32>(waveSoundFileReader, 0x18));
                                    if (fileAddressFromTable) {
                                        new ((void*)((s32)waveSoundFileReader + 16)) nw::snd::internal::BankFileReader(fileAddressFromTable);
                                        void* waveIdTable = ((nw::snd::internal::BankFileReader*)((s32)waveSoundFileReader + 16))->getWaveIdTable();
                                        s32 waveIdCount = field<s32>(waveIdTable, 0x0);
                                        if (waveIdCount != 0) {
                                            s32 waveId = (s32)(waveIdCount != 0 ? (u8*)waveIdTable + 0x4 : NULL);
                                            if (waveId != 0) setupWaveArchiveTable(field<s32>(waveId, 0x0), allocator);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else if (itemType == 2) {
                field<s32>(waveSoundFileReader, 0x2C) = -1;
                field<s32>(waveSoundFileReader, 0x30) = -1;
                field<s32>(waveSoundFileReader, 0x34) = 0;
                bool isGroupRead = mSoundArchive->readSoundGroupInfo(item.mFileId, (nw::snd::SoundGroupInfo*)((s32)waveSoundFileReader + 0x2C));
                if (isGroupRead) {
                    s32 startId = field<s32>(waveSoundFileReader, 0x2C);
                    if (startId != -1) {
                        SoundType soundType3 = mSoundArchive->getSoundType(startId);
                        if (soundType3 == cSoundType_Sequence) {
                            s32 groupSoundId = field<s32>(waveSoundFileReader, 0x2C);
                            while ((u32)field<s32>(waveSoundFileReader, 0x30) >= (u32)groupSoundId) {
                                field<s32>(waveSoundFileReader, 0x10) = 0;
                                field<u8>(waveSoundFileReader, 0x28) = 0;
                                s32 bankIdPos2 = (s32)waveSoundFileReader + 16;
                                s32 m = 2;
                                field<s32>(waveSoundFileReader, 0x24) = 0;
                                field<u8>(waveSoundFileReader, 0x29) = 0;
                                do {
                                    field<s32>(bankIdPos2, 0x4) = -1;
                                    m--;
                                    field<s32>(bankIdPos2, 0x8) = -1;
                                    bankIdPos2 += 8;
                                } while (m != 0);
                                bool isSoundRead2 = mSoundArchive->readSequenceSoundInfo(groupSoundId, (nw::snd::SequenceSoundInfo*)((s32)waveSoundFileReader + 16));
                                if (isSoundRead2) {
                                    for (s32 n = 0; (u32)n < 4; n++) {
                                        s32 bankId2 = field<s32>(waveSoundFileReader, n * 4 + 0x14);
                                        if (bankId2 != -1) {
                                            field<s32>(waveSoundFileReader, 0xC) = -1;
                                            bool isBankRead2 = mSoundArchive->readBankInfo(bankId2, (s32*)((s32)waveSoundFileReader + 0xC));
                                            if (isBankRead2) {
                                                void* fileAddressFromTable7 = getFileAddressFromTable(field<s32>(waveSoundFileReader, 0xC));
                                                if (fileAddressFromTable7) {
                                                    new ((void*)((s32)waveSoundFileReader + 4)) nw::snd::internal::BankFileReader(fileAddressFromTable7);
                                                    void* waveIdTable3 = ((nw::snd::internal::BankFileReader*)((s32)waveSoundFileReader + 4))->getWaveIdTable();
                                                    s32 waveIdCount2 = field<s32>(waveIdTable3, 0x0);
                                                    if (waveIdCount2 != 0) {
                                                        s32 waveId2 = (s32)(waveIdCount2 != 0 ? (u8*)waveIdTable3 + 0x4 : NULL);
                                                        if (waveId2 != 0) setupWaveArchiveTable(field<s32>(waveId2, 0x0), allocator);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                groupSoundId++;
                            }
                        } else if (soundType3 == cSoundType_Wave) {
                            s32 waveSoundId = field<s32>(waveSoundFileReader, 0x2C);
                            if (waveSoundId != -1 && mSoundArchive->readSoundInfo(waveSoundId, (nw::snd::SoundInfo*)((s32)waveSoundFileReader + 0x14))) {
                                field<u8>(waveSoundFileReader, 0x10) = 0;
                                field<s32>(waveSoundFileReader, 0xC) = 0;
                                field<u8>(waveSoundFileReader, 0x11) = 0;
                                bool isWaveSoundRead = mSoundArchive->readWaveSoundInfo(waveSoundId, (nw::snd::WaveSoundInfo*)((s32)waveSoundFileReader + 8));
                                if (isWaveSoundRead) {
                                    void* fileAddressFromTable13 = getFileAddressFromTable(field<s32>(waveSoundFileReader, 0x14));
                                    if (fileAddressFromTable13) {
                                        new (waveSoundFileReader) nw::snd::internal::WaveSoundFileReader(fileAddressFromTable13);
                                        waveSoundNoteInfo.mAdshr.mAttack = 0;
                                        waveSoundNoteInfo.mAdshr.mDecay = 0;
                                        waveSoundNoteInfo.mAdshr.mSustain = 0;
                                        waveSoundNoteInfo.mAdshr.mRelease = 0;
                                        s32 waveSoundIndex = field<s32>(waveSoundFileReader, 0x8);
                                        waveSoundNoteInfo.mAdshr.mHold = 0;
                                        bool isNoteRead = ((nw::snd::internal::WaveSoundFileReader*)waveSoundFileReader)->readNoteInfo(&waveSoundNoteInfo, waveSoundIndex, 0);
                                        if (isNoteRead) setupWaveArchiveTable(waveSoundNoteInfo.mWaveArchiveId, allocator);
                                    }
                                }
                            }
                        }
                    }
                }
            } else if (itemType == 3) {
                u32 bankId3 = item.mFileId;
                if ((s32)bankId3 != -1) {
                    field<s32>(waveSoundFileReader, 0x34) = -1;
                    bool isBankRead3 = mSoundArchive->readBankInfo(bankId3, (s32*)((s32)waveSoundFileReader + 0x34));
                    if (isBankRead3) {
                        void* fileAddressFromTable19 = getFileAddressFromTable(field<s32>(waveSoundFileReader, 0x34));
                        if (fileAddressFromTable19) {
                            new ((void*)((s32)waveSoundFileReader + 0x2C)) nw::snd::internal::BankFileReader(fileAddressFromTable19);
                            void* waveIdTable5 = ((nw::snd::internal::BankFileReader*)((s32)waveSoundFileReader + 0x2C))->getWaveIdTable();
                            s32 waveIdCount3 = field<s32>(waveIdTable5, 0x0);
                            if (waveIdCount3 != 0) {
                                s32 waveId3 = (s32)(waveIdCount3 != 0 ? (u8*)waveIdTable5 + 0x4 : NULL);
                                if (waveId3 != 0) setupWaveArchiveTable(field<s32>(waveId3, 0x0), allocator);
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}
