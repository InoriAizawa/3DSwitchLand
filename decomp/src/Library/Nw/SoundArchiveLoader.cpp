#include "Library/Nw/SoundArchiveLoader.hpp"

#include "Library/Nw/BankFileInfoBlock.hpp"
#include "Library/Nw/BankFileReader.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/MemorySoundArchive.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RomFileStreamPart.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/WaveArchiveFileBlock.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Nw/WaveSoundFileNote.hpp"
#include "Library/Nw/WaveSoundFileReader.hpp"
#include "Library/Nw/WaveSoundInfoBlock.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Library/Resource/RomFileDevice.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/TickTimeParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::internal::BasicSound::detachExternalSoundPlayer()
{
    mExternalSoundPlayer = NULL;
}

void nw::snd::internal::SoundArchiveLoader::setupWaveArchiveTable(u32 waveArchiveId, nw::snd::SoundMemoryAllocatable* allocator)
{
    s32 tableReader[3];
    s32 sourceReader[3];
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    waveArchiveInfo.mFileId = -1;
    waveArchiveInfo.mIsLoadIndividual = false;
    if (mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo) && waveArchiveInfo.mIsLoadIndividual) {
        void* fileAddressFromTable = getFileAddressFromTable(waveArchiveInfo.mFileId);
        new (sourceReader) nw::snd::internal::WaveArchiveFileReader(fileAddressFromTable, false);
        if (!((nw::snd::internal::WaveArchiveFileReader*)sourceReader)->hasWaveAddressTable()) {
            s32 blockOffset = nw::snd::internal::getWaveArchiveFileBlockOffset(fileAddressFromTable);
            void* tableBuffer = (void*)vcall<s32>(allocator, 0x8, blockOffset + (waveArchiveInfo.mWaveCount << 2) + 4);
            if (tableBuffer) {
                memcpy(tableBuffer, fileAddressFromTable, blockOffset);
                field<u8>(tableBuffer, blockOffset) = sWaveAddressTableSignature[0];
                field<u8>(tableBuffer, blockOffset + 0x1) = sWaveAddressTableSignature[1];
                field<u8>(tableBuffer, blockOffset + 0x2) = sWaveAddressTableSignature[2];
                field<u8>(tableBuffer, blockOffset + 0x3) = sWaveAddressTableSignature[3];
                new (tableReader) nw::snd::internal::WaveArchiveFileReader(tableBuffer, true);
                ((nw::snd::internal::WaveArchiveFileReader*)tableReader)->clearWaveAddressTable();
                for (s32 i = 0; (u32)waveArchiveInfo.mWaveCount > (u32)i; i++) {
                    ((nw::snd::internal::WaveArchiveFileReader*)tableReader)->setWaveAddress(i, ((nw::snd::internal::WaveArchiveFileReader*)sourceReader)->getWaveAddress(i));
                }
                setFileAddress(waveArchiveInfo.mFileId, tableBuffer);
            }
        }
    }
}

nw::snd::internal::BankFileReader::BankFileReader(void* bankFile)
{
    mFile = NULL;
    mInfoBlockBody = NULL;
    if (field<s32>(bankFile, 0x0) == 0x4B4E4243) {
        s32 isVersionValid = (u32)(field<s32>(bankFile, 0x8) + (s32)(s32)0xFF000000) <= 0x100 ? 1 : 0;
        if (isVersionValid != 0) {
            mFile = bankFile;
            mInfoBlockBody = (u8*)nw::snd::internal::getBankInfoBlock(bankFile) + 0x8;
        }
    }
}

s32 nw::snd::internal::getWaveArchiveFileBlockOffset(void* waveArchiveFile)
{
    return field<s32>(field<u16>(waveArchiveFile, 0x14) == 0x6801 ? (u8*)waveArchiveFile + 0x14 : (u8*)(field<u16>(waveArchiveFile, 0x20) == 0x6801 ? (u8*)waveArchiveFile + 0x20 : NULL), 0x4);
}

bool nw::snd::internal::SoundArchiveLoader::loadSingleWave(u32 waveArchiveId, s32 waveIndex, nw::snd::SoundMemoryAllocatable* allocator, u32 loadBlockSize)
{
    s32 waveHeader[8];
    s32 reader[3];
    s32 fileId = mSoundArchive->getItemFileId(waveArchiveId);
    void* archiveAddress = getFileAddressFromTable(fileId);
    if (!archiveAddress) {
        archiveAddress = loadWaveArchiveTable(waveArchiveId, allocator, loadBlockSize);
        if (!archiveAddress) return false;
    }
    new (reader) nw::snd::internal::WaveArchiveFileReader(archiveAddress, true);
    if (((nw::snd::internal::WaveArchiveFileReader*)reader)->getWaveAddress(waveIndex)) return true;
    u32 waveSize = ((nw::snd::internal::WaveArchiveFileReader*)reader)->getWaveSize(waveIndex);
    void* waveBuffer = (void*)vcall<s32>(allocator, 0x8, (s32)waveSize + 32);
    void* deviceMemory = nn::os::getDeviceMemoryAddress();
    s32 deviceMemoryEnd = (s32)((u8*)deviceMemory + nn::os::getDeviceMemorySize());
    if (deviceMemory <= waveBuffer && (s32)((u8*)waveBuffer + waveSize + 0x20) <= (u32)deviceMemoryEnd) {
        field<s32>(waveHeader, 0x0) = 0x56574943;
        field<s32>(waveHeader, 0x4) = fileId;
        field<s32>(waveHeader, 0x8) = waveIndex;
        memcpy(waveBuffer, waveHeader, 32);
        if (readFile(fileId, (u8*)waveBuffer + 0x20, waveSize, ((nw::snd::internal::WaveArchiveFileReader*)reader)->getWaveOffset(waveIndex), loadBlockSize) == (s32)waveSize) {
            ((nw::snd::internal::WaveArchiveFileReader*)reader)->setWaveAddress(waveIndex, (u8*)waveBuffer + 0x20);
            nn::dsp::flushDataCache((u8*)waveBuffer + 0x20, waveSize);
            return true;
        }
    }
    return false;
}

s32 nw::snd::internal::SoundArchiveLoader::readFile(u32 fileId, void* buffer, u32 size, s32 offset, u32 loadBlockSize)
{
    void* readPosition = buffer;
    nw::snd::internal::RomFileStream* stream = mSoundArchive->openFileStream(fileId, (void*)mStreamBuffer, 0x200);
    if (stream) {
        bool canSeek = stream->canSeek();
        if (canSeek && stream->canRead()) {
            stream->seek(offset, 0);
            if ((s32)loadBlockSize != 0) {
                u32 restSize = size;
                if ((s32)size > 0) {
                    while (!mIsCanceled) {
                        s32 readSize = stream->read(readPosition, (s32)((s32)loadBlockSize > (s32)restSize ? (s32)restSize : (s32)loadBlockSize) + 0x1F & ~0x1F);
                        if (readSize < 0) {
                            if (stream) goto L18;
                            return -1;
                        }
                        if ((s32)restSize <= readSize) goto L4E;
                        restSize -= readSize;
                        readPosition = (u8*)readPosition + readSize;
                        if ((s32)restSize <= 0) goto L4E;
                    }
                    if (stream) goto L18;
                    return -1;
                }
            } else {
                s32 wholeReadSize = stream->read(readPosition, (s32)size + 0x1F & ~0x1F);
                if (wholeReadSize < 0) goto L18;
            }
        L4E:;
            if (stream) stream->close();
            return size;
        }
    L18:;
        stream->close();
    }
    return -1;
}

void* nw::snd::internal::WaveArchiveFileReader::getWaveAddress(s32 index)
{
    s32* infoBlockBody = mInfoBlockBody;
    if ((u32)*infoBlockBody <= (u32)index) return NULL;
    void** waveAddressTable = mWaveAddressTable;
    if (waveAddressTable) return waveAddressTable[index];
    s32 infoBlockBody2 = infoBlockBody[index * 3 + 2];
    return (u8*)nw::snd::internal::getWaveArchiveFileBlock(mFile) + infoBlockBody2 + 0x8;
}

bool nw::snd::internal::SoundArchiveLoader::loadBank(u32 bankId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize)
{
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    s32 reader[2];
    s32 fileId = mSoundArchive->getItemFileId(bankId);
    if ((s32)(loadFlag & 4) == 0) {
        if ((s32)(loadFlag & 8) == 0) return true;
    } else {
        void* loadedFile = loadFile(fileId, allocator, loadBlockSize, false);
        if (!loadedFile) return false;
        if ((s32)(loadFlag & 8) == 0) return true;
    }
    void* bankFile = getFileAddress(fileId);
    if (!bankFile) {
        s32* waveArchiveTable = mSoundArchive->getWaveArchiveTable(bankId);
        s32 i = 0;
        if (*waveArchiveTable == 0) return true;
        while ((s32)(loadFlag & 8) == 0 || loadFile(mSoundArchive->getItemFileId(waveArchiveTable[i + 1]), allocator, loadBlockSize, true)) {
            i++;
            if ((u32)*waveArchiveTable <= (u32)i) return true;
        }
    } else {
        new (reader) nw::snd::internal::BankFileReader(bankFile);
        void* waveIdTable = ((nw::snd::internal::BankFileReader*)reader)->getWaveIdTable();
        s32 j = 0;
        if (field<s32>(waveIdTable, 0x0) == 0) return true;
        for (;;) {
            s32 waveId = (s32)((u32)field<s32>(waveIdTable, 0x0) > (u32)j ? (u8*)waveIdTable + j * 8 + 0x4 : NULL);
            if (waveId == 0) break;
            s32 waveArchiveId = field<s32>(waveId, 0x0);
            s32 waveIndex = field<s32>(waveId, 0x4);
            waveArchiveInfo.mFileId = -1;
            waveArchiveInfo.mIsLoadIndividual = false;
            bool isInfoRead = mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo);
            if (!isInfoRead) break;
            if (!waveArchiveInfo.mIsLoadIndividual) {
                if ((s32)(loadFlag & 8) != 0 && !loadFile(mSoundArchive->getItemFileId(waveArchiveId), allocator, loadBlockSize, true)) break;
            } else {
                bool isWaveLoaded = loadSingleWave(waveArchiveId, waveIndex, allocator, loadBlockSize);
                if (!isWaveLoaded) break;
            }
            j++;
            if ((u32)field<s32>(waveIdTable, 0x0) <= (u32)j) return true;
        }
    }
    return false;
}

bool nw::snd::internal::WaveSoundFileReader::readNoteInfo(nw::snd::internal::WaveSoundNoteInfo* outInfo, s32 index, s32 noteIndex)
{
    nw::snd::internal::WaveSoundFileNote* noteInfo = (((nw::snd::internal::WaveSoundInfoBlock*)mInfoBlockBody)->getWaveSoundData(index))->getNote(noteIndex);
    void* waveIdTable = ((nw::snd::internal::WaveSoundInfoBlock*)mInfoBlockBody)->getWaveIdTable();
    s32 waveIdIndex = noteInfo->mWaveIdIndex;
    s32 waveId = (s32)((u32)field<s32>(waveIdTable, 0x0) > (u32)waveIdIndex ? (u8*)waveIdTable + waveIdIndex * 8 + 0x4 : NULL);
    if (waveId != 0) {
        outInfo->mWaveArchiveId = field<s32>(waveId, 0x0);
        outInfo->mWaveIndex = field<s32>(waveId, 0x4);
        outInfo->mPitch = noteInfo->getPitch();
        outInfo->mAdshr.copy(*noteInfo->getAdshrCurve());
        outInfo->mOriginalKey = noteInfo->getOriginalKey();
        outInfo->mPan = noteInfo->getPan();
        outInfo->mSurroundPan = noteInfo->getSurroundPan();
        outInfo->mVolume = noteInfo->getVolume();
        waveId = 1;
    }
    return waveId;
}

nw::snd::internal::WaveSoundFileReader::WaveSoundFileReader(void* waveSoundFile)
{
    mFile = NULL;
    mInfoBlockBody = NULL;
    if (field<s32>(waveSoundFile, 0x0) == 0x44535743) {
        s32 isVersionValid = field<s32>(waveSoundFile, 0x8) == 0x1000000 ? 1 : 0;
        if (isVersionValid != 0) {
            mFile = waveSoundFile;
            void* infoBlock = nw::snd::internal::getWaveSoundInfoBlock(waveSoundFile);
            if (infoBlock) mInfoBlockBody = (u8*)infoBlock + 0x8;
        }
    }
}

void* nw::snd::internal::SoundArchiveLoader::loadFile(u32 fileId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadBlockSize, bool isDeviceMemoryNeeded)
{
    nw::snd::SoundArchiveFileInfo fileInfo;
    void* loadedFile;
    void* fileAddress = getFileAddress(fileId);
    if (!fileAddress) {
        fileInfo.mFileSize = -1;
        fileInfo.mOffsetFromFileBlock = -1;
        fileInfo.mExternalFilePath = NULL;
        if (mSoundArchive->readFileInfo(fileId, &fileInfo)) {
            s32 fileSize = fileInfo.mFileSize;
            if (fileSize != 0) {
                loadedFile = (void*)vcall<s32>(allocator, 0x8, fileSize);
                if (loadedFile) {
                    if (isDeviceMemoryNeeded) {
                        void* deviceMemory = nn::os::getDeviceMemoryAddress();
                        s32 deviceMemoryEnd = (s32)((u8*)deviceMemory + nn::os::getDeviceMemorySize());
                        if (deviceMemory > loadedFile || (u32)(s32)((u8*)loadedFile + fileSize) > (u32)deviceMemoryEnd) goto L2B;
                    }
                    if (readFile(fileId, loadedFile, fileSize, 0, loadBlockSize) == fileSize) {
                        nn::dsp::flushDataCache(loadedFile, fileSize);
                        goto L3A;
                    }
                }
            }
        }
    L2B:;
        loadedFile = NULL;
    L3A:;
        if (loadedFile) {
            setFileAddress(fileId, loadedFile);
            return loadedFile;
        }
        fileAddress = NULL;
    }
    return fileAddress;
}
