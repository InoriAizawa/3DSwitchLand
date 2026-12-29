#include "Library/Nw/SequenceNoteOnCallback.hpp"

#include "Library/Nn/Dsp.hpp"
#include "Library/Nw/AdshrCurve.hpp"
#include "Library/Nw/BankFile/BankRegionType.hpp"
#include "Library/Nw/BankFileReader.hpp"
#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/InternalWaveFileReader.hpp"
#include "Library/Nw/NoteOnInfo.hpp"
#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/ResAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundUtilCalc.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveChannelInfo.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

nw::snd::internal::driver::Channel* nw::snd::internal::SequenceNoteOnCallback::noteOn(nw::snd::internal::driver::SequenceSoundPlayer* player, s32 bankIndex, nw::snd::internal::driver::NoteOnInfo* info)
{
    s32 b1c[1];
    nw::snd::SoundArchive* soundArchive = mSoundArchivePlayer->mSoundArchive;
    if (!soundArchive || !soundArchive->isAvailable()) return NULL;
    nw::snd::internal::driver::Channel* channel = nw::snd::internal::startBankChannel(b1c, player->mBankFiles[bankIndex], info, mSoundArchivePlayer->mSoundArchive, mSoundArchivePlayer, player->mPlayerHeapDataManager);
    nw::snd::internal::driver::SoundThread* instance = nw::snd::internal::driver::SoundThread::getInstance();
    instance->mLoadRecordMark++;
    return channel;
}

bool nw::snd::internal::BankFileReader::readVelocityRegionInfo(nw::snd::internal::VelocityRegionInfo* outInfo, s32 programNo, s32 key, s32 velocity)
{
    if (programNo >= 0) {
        void* instrumentTable = ((nw::snd::internal::BankFileInfo*)mInfoBlockBody)->getInstrumentTable();
        if (field<s32>(instrumentTable, 0x0) > programNo) {
            nw::snd::internal::BankInstrument* instrument = ((nw::snd::internal::BankFileInfo*)mInfoBlockBody)->getInstrument(programNo);
            if (instrument) {
                nw::snd::internal::BankKeyRegion* keyRegion = instrument->getKeyRegion(key);
                if (keyRegion) {
                    nw::snd::internal::BankVelocityRegion* bankVelocityRegion = keyRegion->getVelocityRegion(velocity);
                    if (bankVelocityRegion) {
                        s32 waveIdIndex = bankVelocityRegion->mWaveIdIndex;
                        void* waveIdTable = ((nw::snd::internal::BankFileInfo*)mInfoBlockBody)->getWaveIdTable();
                        s32 waveId = (s32)((u32)field<s32>(waveIdTable, 0x0) > (u32)waveIdIndex ? (u8*)waveIdTable + waveIdIndex * 8 + 0x4 : NULL);
                        if (waveId != 0 && field<s32>(waveId, 0x4) != -1) {
                            outInfo->mWaveArchiveId = field<s32>(waveId, 0x0);
                            outInfo->mWaveIndex = field<s32>(waveId, 0x4);
                            void* allParameters = bankVelocityRegion->getAllParameters();
                            if (allParameters) {
                                outInfo->mOriginalKey = field<u8>(allParameters, 0x0);
                                outInfo->mVolume = field<u8>(allParameters, 0x4);
                                outInfo->mPan = field<u8>(allParameters, 0x8);
                                outInfo->mPitch = field<f32>(allParameters, 0xC);
                                outInfo->mIsIgnoreNoteOff = field<u8>(allParameters, 0x10);
                                outInfo->mKeyGroup = field<u8>(allParameters, 0x11);
                                outInfo->mInterpolationType = field<u8>(allParameters, 0x12);
                                ((nw::gfx::ResolveReferenceResult*)&outInfo->mAdshr)->assign((nw::gfx::ResolveReferenceResult*)((u8*)allParameters + 0x20));
                            } else {
                                outInfo->mOriginalKey = bankVelocityRegion->getOriginalKey();
                                outInfo->mVolume = bankVelocityRegion->getVolume();
                                outInfo->mPan = bankVelocityRegion->getPan();
                                outInfo->mPitch = bankVelocityRegion->getPitch();
                                outInfo->mIsIgnoreNoteOff = bankVelocityRegion->isIgnoreNoteOff();
                                outInfo->mKeyGroup = bankVelocityRegion->getKeyGroup();
                                outInfo->mInterpolationType = bankVelocityRegion->getInterpolationType();
                                outInfo->mAdshr.copy(*bankVelocityRegion->getAdshrCurve());
                            }
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool nw::snd::internal::WaveFileReader::readWaveInfo(nw::snd::internal::WaveInfo* outInfo)
{
    s32 i = 0;
    s32 encoding = mInfo->mEncoding;
    if (encoding != 0 && encoding != 1) encoding = 3;
    outInfo->mSampleFormat = encoding;
    outInfo->mChannelCount = mInfo->mChannelCount;
    outInfo->mSampleRate = mInfo->mSampleRate;
    bool isLoop = mInfo->mIsLoop;
    if (isLoop != 1) isLoop = false;
    outInfo->mIsLoop = isLoop;
    outInfo->mLoopStartFrame = mInfo->mLoopStartFrame;
    outInfo->mLoopEndFrame = mInfo->mLoopEndFrame;
    if (mInfo->mChannelCount > 0) {
        do {
            if (i < 2) {
                nw::snd::internal::WaveChannelInfo* waveChannelInfo = &outInfo->mChannels[i];
                nw::snd::internal::WaveFileChannelInfo* channelInfo = mInfo->getChannelInfo(i);
                if (channelInfo->mAdpcmInfoOffset != 0) {
                    void* adpcmInfo = channelInfo->getAdpcmInfo();
                    memcpy((void*)waveChannelInfo->mAdpcmCoefficients, adpcmInfo, 0x26);
                    waveChannelInfo->mAdpcmLoopContext.copy(*(nn::snd::AdpcmContext*)((u8*)adpcmInfo + 0x26));
                }
                waveChannelInfo->mData = channelInfo->getSampleData(mData);
            }
            i++;
        } while (mInfo->mChannelCount > i);
    }
    return true;
}

// Finds the wave of a program, key and velocity in a bank, allocates a channel and plays it.
nw::snd::internal::driver::Channel* nw::snd::internal::startBankChannel(void* unused, void* bankFile, nw::snd::internal::driver::NoteOnInfo* info, nw::snd::SoundArchive* archive, nw::snd::SoundArchivePlayer* player, nw::snd::internal::PlayerHeapDataManager* playerHeapDataManager)
{
    s32 waveFileReader[2];
    s32 bankFileReader[2];
    nw::snd::internal::WaveInfo waveInfo;
    nw::snd::internal::VelocityRegionInfo velocityRegionInfo;
    if (bankFile) {
        velocityRegionInfo.mAdshr.mAttack = 0;
        velocityRegionInfo.mAdshr.mDecay = 0;
        velocityRegionInfo.mAdshr.mSustain = 0;
        velocityRegionInfo.mAdshr.mHold = 0;
        velocityRegionInfo.mAdshr.mRelease = 0;
        new (bankFileReader) nw::snd::internal::BankFileReader(bankFile);
        if (((nw::snd::internal::BankFileReader*)bankFileReader)->readVelocityRegionInfo(&velocityRegionInfo, info->mProgramNo, info->mKey, info->mVelocity)) {
            void* waveFile = nw::snd::internal::Util::getWaveFile(velocityRegionInfo.mWaveArchiveId, velocityRegionInfo.mWaveIndex, archive, player);
            if (!waveFile) {
                if (!playerHeapDataManager) return NULL;
                waveFile = nw::snd::internal::Util::getWaveFileOfPlayerHeap(velocityRegionInfo.mWaveArchiveId, velocityRegionInfo.mWaveIndex, archive, playerHeapDataManager);
                if (!waveFile) return NULL;
            }
            new (waveFileReader) nw::snd::internal::WaveFileReader((nw::ut::BinaryFileHeader*)waveFile);
            if (((nw::snd::internal::WaveFileReader*)waveFileReader)->readWaveInfo(&waveInfo)) {
                s32 channelCount = waveInfo.mChannelCount;
                s32 priority = info->mPriority;
                s32 channelCallback = info->mChannelCallback;
                nw::snd::internal::driver::SequenceTrack* channelCallbackArg = info->mChannelCallbackArg;
                if (channelCount > 2) channelCount = 2;
                nw::snd::internal::driver::Channel* channel = nw::snd::internal::driver::Channel::alloc(channelCount, priority, channelCallback, (s32)channelCallbackArg);
                if (channel) {
                    u8 originalKey = velocityRegionInfo.mOriginalKey;
                    channel->mKey = info->mKey;
                    channel->mOriginalKey = originalKey;
                    s32 velocity = info->mVelocity;
                    channel->mInitVolume = (f32)(velocityRegionInfo.mVolume * (velocity * velocity)) * 4.881899e-7f;
                    channel->mTune = velocityRegionInfo.mPitch;
                    channel->mEnvelope.setAttack(velocityRegionInfo.mAdshr.mAttack);
                    channel->mEnvelope.setHold(velocityRegionInfo.mAdshr.mHold);
                    channel->mEnvelope.setDecay(velocityRegionInfo.mAdshr.mDecay);
                    channel->mEnvelope.mSustain = velocityRegionInfo.mAdshr.mSustain;
                    channel->mEnvelope.setRelease(velocityRegionInfo.mAdshr.mRelease);
                    channel->mInitPan = (f32)(info->mInitPan + velocityRegionInfo.mPan - 64) * 0.015873017f;
                    channel->mKeyGroup = velocityRegionInfo.mKeyGroup;
                    channel->mIsIgnoreNoteOff = velocityRegionInfo.mIsIgnoreNoteOff;
                    channel->mInterpolationType = velocityRegionInfo.mInterpolationType;
                    channel->start(waveInfo, info->mLength, 0);
                    return channel;
                }
            }
        }
    }
    return NULL;
}

nw::snd::internal::BankKeyRegion* nw::snd::internal::BankInstrument::getKeyRegion(s32 key)
{
    s32 regionOffset;
    BankRegionType regionType = mRegionType;
    s32 regions = (s32)((u8*)this + mRegionsOffset);
    s32 v2 = 0;
    if (regionType != cBankRegionType_Direct) {
        if (regionType - 0x6000 == 1) {
            s32 regionCount = field<s32>(regions, 0x0);
            s32 regionIndex = 0;
            s32 index = 0;
            if (regionCount != 0) {
                for (;;) {
                    if (field<u8>(regions, index + 0x4) < (u32)key) {
                        index++;
                        if ((u32)regionCount > (u32)index) continue;
                        break;
                    }
                    regionIndex = index;
                L27:;
                    regionOffset = field<s32>(regionCount + 3 & ~3, regionIndex * 8 + regions + 0x8);
                    return (nw::snd::internal::BankKeyRegion*)(regionOffset + regions);
                }
                if (0 != 0) goto L27;
            }
        } else {
            if (regionType - 0x6001 != 1) return (nw::snd::internal::BankKeyRegion*)v2;
            u8 minKey = field<u8>(regions, 0x0);
            if (minKey <= (u32)key && field<u8>(regions, 0x1) >= (u32)key) return (nw::snd::internal::BankKeyRegion*)(field<s32>(regions, key * 8 - minKey * 8 + 0x8) + regions);
        }
        v2 = 0;
        return (nw::snd::internal::BankKeyRegion*)v2;
    }
    regionOffset = field<s32>(regions, 0x4);
    return (nw::snd::internal::BankKeyRegion*)(regionOffset + regions);
}

nw::snd::internal::BankInstrument* nw::snd::internal::BankFileInfo::getInstrument(s32 programNo)
{
    s32 instrument;
    s32 table = (s32)((u8*)this + mInstrumentTableOffset);
    s32 reference = table + (programNo << 3);
    if (field<u16>(reference, 0x4) != 0x5900) {
    } else if ((u32)field<s32>(table, 0x0) > (u32)programNo) {
        instrument = table + field<s32>(reference, 0x8);
        return (nw::snd::internal::BankInstrument*)instrument;
    }
    instrument = 0;
    return (nw::snd::internal::BankInstrument*)instrument;
}

void* nw::snd::internal::BankFileReader::getWaveIdTable()
{
    return ((nw::snd::internal::BankFileInfo*)mInfoBlockBody)->getWaveIdTable();
}

void* nw::snd::internal::BankFileInfo::getWaveIdTable()
{
    return (u8*)this + mWaveIdTableOffset;
}

void* nw::snd::internal::BankFileInfo::getInstrumentTable()
{
    return (u8*)this + mInstrumentTableOffset;
}

s32 nw::snd::internal::BankVelocityRegion::getKeyGroup()
{
    u32 parameter;
    s32 value = mOptions.getValue(&parameter, 4);
    if (value != 0) value = parameter << 16 >> 0x18;
    return value;
}

nw::snd::internal::AdshrCurve* nw::snd::internal::BankVelocityRegion::getAdshrCurve()
{
    u32 offset;
    if (!mOptions.getValue(&offset, 9)) return &sDefaultAdshrCurve;
    s32 reference = (s32)((u8*)this + offset);
    return (nw::snd::internal::AdshrCurve*)(reference + field<s32>(reference, 0x4));
}

s32 nw::snd::internal::BankVelocityRegion::getOriginalKey()
{
    u32 parameter;
    s32 originalKey;
    if (mOptions.getValue(&parameter, 0)) {
        originalKey = (u8)parameter;
    } else {
        originalKey = 0x3C;
    }
    return originalKey;
}

bool nw::snd::internal::BankVelocityRegion::isIgnoreNoteOff()
{
    u32 parameter;
    s32 value = mOptions.getValue(&parameter, 4);
    s32 v = value;
    if (v != 0) {
        value = (u8)parameter;
        if (value != 0) value = 1;
    }
    return value;
}

// Gives the fixed block of parameters that a region has when all of them are set.
void* nw::snd::internal::BankVelocityRegion::getAllParameters()
{
    return (s32)((s32)mOptions.mBits - 0x200) == 0x1F ? (u8*)this + 0x8 : NULL;
}

s32 nw::snd::internal::BankVelocityRegion::getInterpolationType()
{
    u32 parameter;
    s32 value = mOptions.getValue(&parameter, 4);
    if (value != 0) value = parameter << 8 >> 0x18;
    return value;
}

s32 nw::snd::internal::BankVelocityRegion::getPan()
{
    u32 parameter;
    s32 pan;
    if (mOptions.getValue(&parameter, 2)) {
        pan = (u8)parameter;
    } else {
        pan = 64;
    }
    return pan;
}

f32 nw::snd::internal::BankVelocityRegion::getPitch()
{
    f32 pitch;
    s32 isFound = 0;
    u32 bits = mOptions.mBits;
    s32 parameterIndex = isFound;
    s32 bitIndex = isFound;
    s32 i = 4;
    s32 v4 = 1;
    do {
        if ((s32)(bits & lsl(v4, bitIndex)) != 0) {
            parameterIndex++;
            if (bitIndex == 3) isFound = 1;
        }
        i--;
        bitIndex++;
    } while (i != 0);
    if (isFound == 0) parameterIndex = 0;
    if (parameterIndex != 0) {
        pitch = field<f32>(this, parameterIndex * 4 + 0x4);
    } else {
        v4 = 0;
    }
    if (v4 == 0) pitch = 1.0f;
    return pitch;
}

s32 nw::snd::internal::BankVelocityRegion::getVolume()
{
    u32 parameter;
    s32 volume;
    if (mOptions.getValue(&parameter, 1)) {
        volume = (u8)parameter;
    } else {
        volume = 0x7F;
    }
    return volume;
}

nw::snd::internal::BankVelocityRegion* nw::snd::internal::BankKeyRegion::getVelocityRegion(s32 velocity)
{
    s32 regionOffset;
    BankRegionType regionType = mRegionType;
    s32 regions = (s32)((u8*)this + mRegionsOffset);
    s32 v2 = 0;
    if (regionType != cBankRegionType_Direct) {
        if (regionType - 0x6000 == 1) {
            s32 regionCount = field<s32>(regions, 0x0);
            s32 regionIndex = 0;
            s32 index = 0;
            if (regionCount != 0) {
                for (;;) {
                    if (field<u8>(regions, index + 0x4) < (u32)velocity) {
                        index++;
                        if ((u32)regionCount > (u32)index) continue;
                        break;
                    }
                    regionIndex = index;
                L27:;
                    regionOffset = field<s32>(regionCount + 3 & ~3, regionIndex * 8 + regions + 0x8);
                    return (nw::snd::internal::BankVelocityRegion*)(regionOffset + regions);
                }
                if (0 != 0) goto L27;
            }
        } else {
            if (regionType - 0x6001 != 1) return (nw::snd::internal::BankVelocityRegion*)v2;
            u8 minVelocity = field<u8>(regions, 0x0);
            if (minVelocity <= (u32)velocity && field<u8>(regions, 0x1) >= (u32)velocity) return (nw::snd::internal::BankVelocityRegion*)(field<s32>(regions, velocity * 8 - minVelocity * 8 + 0x8) + regions);
        }
        v2 = 0;
        return (nw::snd::internal::BankVelocityRegion*)v2;
    }
    regionOffset = field<s32>(regions, 0x4);
    return (nw::snd::internal::BankVelocityRegion*)(regionOffset + regions);
}

void* nw::snd::internal::WaveFileChannelInfo::getAdpcmInfo()
{
    return (u8*)this + mAdpcmInfoOffset;
}

void* nw::snd::internal::WaveFileChannelInfo::getSampleData(void* data)
{
    return (u8*)data + mDataOffset;
}

nw::snd::internal::WaveFileChannelInfo* nw::snd::internal::WaveFileInfo::getChannelInfo(s32 index)
{
    return (u32)mChannelCount > (u32)index ? (nw::snd::internal::WaveFileChannelInfo*)((u8*)this + field<s32>(this, index * 8 + 0x1C) + 0x14) : NULL;
}
