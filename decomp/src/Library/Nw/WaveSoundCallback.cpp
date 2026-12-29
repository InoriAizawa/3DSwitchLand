#include "Library/Nw/WaveSoundNoteInfo.hpp"

#include "Library/Nw/AdshrCurve.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/InternalWaveFileReader.hpp"
#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/SoundArchiveInfo.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundUtilCalc.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveSoundCallback.hpp"
#include "Library/Nw/WaveSoundCallbackInfo.hpp"
#include "Library/Nw/WaveSoundFileNote.hpp"
#include "Library/Nw/WaveSoundFileReader.hpp"
#include "Library/Nw/WaveSoundInfoBlock.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool nw::snd::internal::WaveSoundCallback::getWaveSoundData(nw::snd::internal::WaveSoundParam* outParam, nw::snd::internal::WaveSoundNoteInfo* outNoteInfo, nw::snd::internal::WaveInfo* outWaveInfo, nw::snd::internal::WaveSoundCallbackInfo* info)
{
    s32 waveFileReader[2];
    s32 waveSoundFileReader[2];
    nw::snd::SoundArchive* soundArchive = mSoundArchivePlayer->mSoundArchive;
    if (soundArchive && soundArchive->isAvailable()) {
        new (waveSoundFileReader) nw::snd::internal::WaveSoundFileReader(info->mWaveSoundFile);
        if (((nw::snd::internal::WaveSoundFileReader*)waveSoundFileReader)->readWaveSoundParam(outParam, info->mIndex) && ((nw::snd::internal::WaveSoundFileReader*)waveSoundFileReader)->readNoteInfo(outNoteInfo, info->mIndex, info->mNoteIndex)) {
            nw::snd::SoundArchivePlayer* soundArchivePlayer = mSoundArchivePlayer;
            nw::snd::SoundArchive* soundArchive2 = soundArchivePlayer->mSoundArchive;
            void* waveFile = nw::snd::internal::Util::getWaveFile(outNoteInfo->mWaveArchiveId, outNoteInfo->mWaveIndex, soundArchive2, soundArchivePlayer);
            if (!waveFile) {
                nw::snd::internal::PlayerHeapDataManager* playerHeapDataManager = info->mPlayerHeapDataManager;
                if (!playerHeapDataManager) return false;
                waveFile = nw::snd::internal::Util::getWaveFileOfPlayerHeap(outNoteInfo->mWaveArchiveId, outNoteInfo->mWaveIndex, soundArchive2, playerHeapDataManager);
                if (!waveFile) return false;
            }
            new (waveFileReader) nw::snd::internal::WaveFileReader((nw::ut::BinaryFileHeader*)waveFile);
            if (((nw::snd::internal::WaveFileReader*)waveFileReader)->readWaveInfo(outWaveInfo)) return true;
        }
    }
    return false;
}

nw::snd::internal::WaveSoundData* nw::snd::internal::WaveSoundInfoBlock::getWaveSoundData(u32 index)
{
    s32 waveSoundData;
    s32 waveSoundTableOffset = mWaveSoundTableOffset;
    if ((u32)field<s32>(this, waveSoundTableOffset) > index) {
        s32 reference = (s32)((u8*)this + waveSoundTableOffset + index * 8);
        if (field<u16>(reference, 0x4) == 0x4900) {
            waveSoundData = (s32)((u8*)this + waveSoundTableOffset + field<s32>(reference, 0x8));
            return (nw::snd::internal::WaveSoundData*)waveSoundData;
        }
    }
    waveSoundData = 0;
    return (nw::snd::internal::WaveSoundData*)waveSoundData;
}

nw::snd::internal::WaveSoundFileNote* nw::snd::internal::WaveSoundData::getNote(u32 index)
{
    s32 note;
    s32 noteTableOffset = mNoteTableOffset;
    if ((u32)field<s32>(this, noteTableOffset) > index) {
        s32 reference = (s32)((u8*)this + noteTableOffset + index * 8);
        if (field<u16>(reference, 0x4) - 0x4900 == 2) {
            note = (s32)((u8*)this + noteTableOffset + field<s32>(reference, 0x8));
            return (nw::snd::internal::WaveSoundFileNote*)note;
        }
    }
    note = 0;
    return (nw::snd::internal::WaveSoundFileNote*)note;
}

nw::snd::internal::WaveSoundFileInfo* nw::snd::internal::WaveSoundData::getInfo()
{
    return (nw::snd::internal::WaveSoundFileInfo*)((u8*)this + mInfoOffset);
}

void nw::snd::internal::WaveSoundFileInfo::getSendValue(u8* outMainSend, u8* outFxSends, u32 fxNum)
{
    u32 offset;
    s32 i;
    offset = fxNum;
    if (((nw::snd::internal::OptionalParameters*)this)->getValue(&offset, 8)) {
        i = (s32)((u8*)this + offset);
        *outMainSend = field<u8>(i, 0x0);
        s32 sendNum = field<u8>(i, 0x1);
        if ((u32)sendNum > 2) sendNum = 2;
        if (sendNum > 0) {
            u8* outFxSend = &outFxSends[-1];
            i++;
            if ((sendNum & 1) != 0) {
                u8 v2 = field<u8>(i, 0x1);
                i++;
                outFxSend[1] = v2;
                outFxSend = &outFxSend[1];
            }
            u8 v3 = field<u8>(i, 0x1);
            s32 v4 = sendNum >> 1;
            if (v4 != 0) {
                do {
                    u8 v5 = field<u8>(i, 0x2);
                    i += 2;
                    outFxSend[1] = v3;
                    v3 = field<u8>(i, 0x1);
                    v4--;
                    outFxSend[2] = v5;
                    outFxSend = &outFxSend[2];
                } while (v4 != 0);
            }
        }
    } else {
        i = 0x7F;
        *outMainSend = i;
        if ((s32)fxNum != 0) {
            i = (s32)&outFxSends[-1];
            if ((s32)(fxNum & 1) != 0) {
                field<u8>(i, 0x1) = 0;
                i++;
            }
            s32 v6 = fxNum >> 1;
            if (v6 != 0) {
                do {
                    field<u8>(i, 0x1) = 0;
                    v6--;
                    field<u8>(i, 0x2) = 0;
                    i += 2;
                } while (v6 != 0);
            }
        }
    }
}

nw::snd::internal::AdshrCurve* nw::snd::internal::WaveSoundFileInfo::getAdshrCurve()
{
    u32 b10;
    if (!((nw::snd::internal::OptionalParameters*)this)->getValue(&b10, 9)) return &sWaveSoundDefaultAdshrCurve;
    s32 v = (s32)((u8*)this + b10);
    return (nw::snd::internal::AdshrCurve*)(v + field<s32>(v, 0x4));
}

s32 nw::snd::internal::WaveSoundFileInfo::getSurroundPan()
{
    u32 b8;
    s32 value = ((nw::snd::internal::OptionalParameters*)this)->getValue(&b8, 0);
    if (value != 0) value = (s8)((s32)b8 >> 8);
    return value;
}

s32 nw::snd::internal::WaveSoundFileInfo::getPan()
{
    u32 pan;
    s32 v;
    if (((nw::snd::internal::OptionalParameters*)this)->getValue(&pan, 0)) {
        v = (u8)pan;
    } else {
        v = 64;
    }
    return v;
}

f32 nw::snd::internal::WaveSoundFileInfo::getPitch()
{
    f32 x0;
    s32 v = 0;
    u32 bits = mOptions.mBits;
    s32 v2 = v;
    s32 v3 = 1;
    s32 v4 = v;
    s32 i = 2;
    do {
        if ((s32)(bits & lsl(v3, v4)) != 0) {
            v2++;
            if (v4 == 1) v = 1;
        }
        i--;
        v4++;
    } while (i != 0);
    if (v == 0) v2 = 0;
    if (v2 != 0) {
        x0 = field<f32>(this, v2 * 4);
    } else {
        v3 = 0;
    }
    if (v3 == 0) x0 = 1.0f;
    return x0;
}

bool nw::snd::internal::WaveSoundFileReader::readWaveSoundParam(nw::snd::internal::WaveSoundParam* outParam, s32 index)
{
    nw::snd::internal::WaveSoundFileInfo* info = (((nw::snd::internal::WaveSoundInfoBlock*)mInfoBlockBody)->getWaveSoundData(index))->getInfo();
    outParam->mPitch = info->getPitch();
    outParam->mPan = info->getPan();
    outParam->mSurroundPan = info->getSurroundPan();
    info->getSendValue(&outParam->mMainSend, &outParam->mFxSends[0], 2);
    outParam->mAdshr.copy(*info->getAdshrCurve());
    return true;
}
