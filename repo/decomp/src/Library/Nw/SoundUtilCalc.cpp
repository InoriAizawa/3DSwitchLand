#include "Library/Nw/SoundUtilCalc.hpp"

#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u16 sLowPassFreqTable[24];
extern f32 sSemitonePitchTable[12];
extern f32 sFinePitchTable[256];
extern f32 sVolumeTableZero;

s32 nw::snd::internal::Util::calcLowPassFreq(f32 scale)
{
    if (scale > 1.0f) {
        scale = 1.0f;
    } else if (scale < 0.0f) {
        scale = 0.0f;
    }
    if (scale < 0.13561438f) return 0x50;
    if (scale < 0.9f) return sLowPassFreqTable[toInt((scale - 0.13561438f) * 29.999998f)];
    return 0x3E80;
}

void* nw::snd::internal::Util::getWaveFileOfPlayerHeap(u32 waveArchiveId, s32 waveIndex, nw::snd::SoundArchive* archive, nw::snd::internal::PlayerHeapDataManager* playerHeapDataManager)
{
    s32 waveArchiveReader[3];
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    void* waveAddress;
    waveArchiveInfo.mFileId = -1;
    waveArchiveInfo.mIsLoadIndividual = false;
    if (archive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo)) {
        void* waveArchive = playerHeapDataManager->nw::snd::internal::PlayerHeapDataManager::getFileAddress(waveArchiveInfo.mFileId);
        if (waveArchive) {
            new (waveArchiveReader) nw::snd::internal::WaveArchiveFileReader(waveArchive, waveArchiveInfo.mIsLoadIndividual);
            waveAddress = ((nw::snd::internal::WaveArchiveFileReader*)waveArchiveReader)->getWaveAddress(waveIndex);
            if (waveAddress) return waveAddress;
        }
    }
    waveAddress = NULL;
    return waveAddress;
}

void* nw::snd::internal::Util::getWaveFile(u32 waveArchiveId, s32 waveIndex, nw::snd::SoundArchive* archive, nw::snd::SoundArchivePlayer* player)
{
    s32 waveArchiveReader[3];
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    void* waveAddress;
    waveArchiveInfo.mFileId = -1;
    waveArchiveInfo.mIsLoadIndividual = false;
    if (archive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo)) {
        void* fileAddress = player->getFileAddress(waveArchiveInfo.mFileId);
        if (fileAddress) {
            new (waveArchiveReader) nw::snd::internal::WaveArchiveFileReader(fileAddress, waveArchiveInfo.mIsLoadIndividual);
            waveAddress = ((nw::snd::internal::WaveArchiveFileReader*)waveArchiveReader)->getWaveAddress(waveIndex);
            if (waveAddress) return waveAddress;
        }
    }
    waveAddress = NULL;
    return waveAddress;
}

f32 nw::snd::internal::Util::calcPitchRatio(s32 pitch)
{
    s32 octave = 0;
    s32 v2 = 0xBFF - pitch;
    if (v2 >= 0xC00) {
        s32 v3 = (s32)(((s64)0x2AAAAAAB * v2) >> 32);
        octave = -((v3 >> 9) - (v3 >> 0x1F));
        s32 v4 = (s32)(((s64)0x2AAAAAAB * v2) >> 32);
        s32 v5 = (v4 >> 9) - (v4 >> 0x1F);
        pitch = pitch + v5 * 0xC00;
    }
    s32 v6 = (s32)(((s64)0x2AAAAAAB * -pitch) >> 32);
    if (-((v6 >> 9) - (v6 >> 0x1F)) > 0) {
        s32 v7 = (s32)(((s64)0x2AAAAAAB * pitch) >> 32);
        octave = octave + ((v7 >> 9) - (v7 >> 0x1F));
        s32 v8 = (s32)(((s64)0x2AAAAAAB * pitch) >> 32);
        s32 v9 = (v8 >> 9) - (v8 >> 0x1F);
        pitch = pitch + (v9 - (v9 << 2) << 0xA);
    }
    f32 ratio = 1.0f;
    s32 semitone = (s32)(pitch + ((u32)(pitch >> 0x1F) >> 0x18)) >> 8;
    s32 fraction = pitch + (-semitone << 8);
    if (octave > 0) {
        if ((octave & 1) != 0) ratio = 2.0f;
        s32 doubleCount = octave >> 1;
        if (doubleCount != 0) {
            do {
                doubleCount--;
                ratio = ratio * 2.0f * 2.0f;
            } while (doubleCount != 0);
        }
        octave -= octave;
    }
    s32 downOctave = -octave;
    if (downOctave > 0) {
        if ((octave & 1) != 0) ratio *= 0.5f;
        s32 halveCount = downOctave >> 1;
        if (halveCount != 0) {
            do {
                halveCount--;
                ratio = ratio * 0.5f * 0.5f;
            } while (halveCount != 0);
        }
    }
    if (semitone != 0) ratio = sSemitonePitchTable[semitone] * ratio;
    if (fraction != 0) ratio = sFinePitchTable[fraction] * ratio;
    return ratio;
}

f32 nw::snd::internal::Util::calcVolumeRatio(f32 decibels)
{
    if (decibels > 6.0f) {
        decibels = 6.0f;
    } else if (decibels < -90.4f) {
        decibels = -90.4f;
    }
    return ((f32*)&sVolumeTableZero)[toInt(decibels * 10.0f)];
}
