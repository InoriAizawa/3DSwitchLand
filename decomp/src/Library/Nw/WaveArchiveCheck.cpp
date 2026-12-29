#include "Library/Nw/WaveArchiveCheck.hpp"

#include "Library/Nw/BankFileReader.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Nw/WaveSoundFileReader.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool nw::snd::internal::isBankWaveArchiveLoaded(nw::ut::BinaryFileHeader* bankFile, nw::snd::SoundArchive* archive, nw::snd::internal::SoundArchiveLoader* loader)
{
    s32 waveArchiveReader[3];
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    s32 bankFileReader[2];
    new (bankFileReader) nw::snd::internal::BankFileReader(bankFile);
    void* waveIdTable = ((nw::snd::internal::BankFileReader*)bankFileReader)->getWaveIdTable();
    s32 waveId = (s32)(field<s32>(waveIdTable, 0x0) != 0 ? (u8*)waveIdTable + 0x4 : NULL);
    if (waveId != 0) {
        void* waveArchive = loader->getFileAddressOfItem(field<s32>(waveId, 0x0));
        if (waveArchive) {
            waveArchiveInfo.mFileId = -1;
            waveArchiveInfo.mIsLoadIndividual = false;
            archive->readWaveArchiveInfo(field<s32>(waveId, 0x0), &waveArchiveInfo);
            if (waveArchiveInfo.mIsLoadIndividual) {
                new (waveArchiveReader) nw::snd::internal::WaveArchiveFileReader(waveArchive, true);
                for (s32 i = 0; (u32)field<s32>(waveIdTable, 0x0) > (u32)i; i++) {
                    void* waveAddress = ((nw::snd::internal::WaveArchiveFileReader*)waveArchiveReader)->getWaveAddress(field<s32>(waveId, 0x4));
                    if (!waveAddress) return false;
                }
            }
            return true;
        }
    }
    return false;
}

bool nw::snd::internal::isWaveSoundWaveArchiveLoaded(nw::ut::BinaryFileHeader* waveSoundFile, s32 index, nw::snd::SoundArchive* archive, nw::snd::internal::SoundArchiveLoader* loader)
{
    s32 waveArchiveReader[3];
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    nw::snd::internal::WaveSoundNoteInfo waveSoundNoteInfo;
    s32 waveSoundFileReader[2];
    new (waveSoundFileReader) nw::snd::internal::WaveSoundFileReader(waveSoundFile);
    waveSoundNoteInfo.mAdshr.mAttack = 0;
    waveSoundNoteInfo.mAdshr.mDecay = 0;
    waveSoundNoteInfo.mAdshr.mSustain = 0;
    waveSoundNoteInfo.mAdshr.mHold = 0;
    waveSoundNoteInfo.mAdshr.mRelease = 0;
    ((nw::snd::internal::WaveSoundFileReader*)waveSoundFileReader)->readNoteInfo(&waveSoundNoteInfo, index, 0);
    void* waveArchive = loader->getFileAddressOfItem(waveSoundNoteInfo.mWaveArchiveId);
    if (waveArchive) {
        waveArchiveInfo.mFileId = -1;
        s32 waveArchiveId = waveSoundNoteInfo.mWaveArchiveId;
        waveArchiveInfo.mIsLoadIndividual = false;
        archive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo);
        if (waveArchiveInfo.mIsLoadIndividual) {
            new (waveArchiveReader) nw::snd::internal::WaveArchiveFileReader(waveArchive, true);
            if (!((nw::snd::internal::WaveArchiveFileReader*)waveArchiveReader)->getWaveAddress(waveSoundNoteInfo.mWaveIndex)) return false;
        }
        return true;
    }
    return false;
}
