#include "Library/Nw/ChannelStart.hpp"

#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nw/EnvGeneratorUpdate.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::Channel::setBiquadFilter(s32 type, f32 value)
{
    mBiquadFilterType = type;
    mBiquadFilterValue = value;
}

void nw::snd::internal::driver::Channel::appendWaveBuffers(const nw::snd::internal::WaveInfo& waveInfo, u32 startOffset)
{
    s32 coefsBefore[13];
    u32 startSample = startOffset;
    mIsLoop = waveInfo.mIsLoop;
    s32 loopStartFrame = waveInfo.mLoopStartFrame;
    mLoopStartFrame = loopStartFrame;
    if ((s32)startSample != 0 && waveInfo.mSampleFormat == 3) startSample = ((u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)startSample * (u32)0x49249249)) >> 32) >> 2) * 7 << 1;
    field<s32>(coefsBefore, 0x2A) = nw::snd::internal::getByteBySample(loopStartFrame, waveInfo.mSampleFormat);
    nw::snd::internal::getByteBySample(waveInfo.mLoopEndFrame, waveInfo.mSampleFormat);
    s32 i = 0;
    s32 voiceNum = mVoice->mVoiceNum;
    field<s32>(coefsBefore, 0x26) = voiceNum;
    if (voiceNum > 0) {
        do {
            s32 channelOffset = i * 3;
            field<s32>(coefsBefore, 0x2E) = channelOffset;
            s32 channelInfo = (s32)((u8*)&waveInfo + channelOffset * 16);
            u8* data = (u8*)field<s32>(channelInfo, 0x14);
            u32 startSampleCopy = startSample;
            field<s32>(coefsBefore, 0x22) = (s32)data;
            if ((s32)startSampleCopy != 0) field<s32>(coefsBefore, 0x22) = (s32)&data[nw::snd::internal::getByteBySample(startSampleCopy, waveInfo.mSampleFormat)];
            s32 contextBase = (s32)((u8*)this + field<s32>(coefsBefore, 0x2E) * 2);
            if (waveInfo.mSampleFormat == 3) {
                u16 coef = field<u16>(channelInfo, 0x18);
                s32 srcCoefs = channelInfo + 0x16;
                s32 dstCoefs = (s32)coefsBefore;
                s32 j = 8;
                do {
                    u16 nextCoef = field<u16>(srcCoefs, 0x4);
                    srcCoefs += 4;
                    field<u16>(dstCoefs, 0x2) = coef;
                    coef = field<u16>(srcCoefs, 0x2);
                    j--;
                    field<u16>(dstCoefs, 0x4) = nextCoef;
                    dstCoefs += 4;
                } while (j != 0);
                if ((s32)startSample != 0) {
                    field<u16>(contextBase, 0x60) = field<u16>(field<s32>(coefsBefore, 0x22), 0x0);
                    field<u16>(contextBase, 0x62) = field<u16>(channelInfo, 0x3A);
                    field<u16>(contextBase, 0x64) = field<u16>(channelInfo, 0x3C);
                    nw::snd::internal::driver::MultiVoice::calcAdpcmContext((nn::snd::AdpcmContext*)(contextBase + 0x60), (s16*)((s32)coefsBefore + 2), startSample, data);
                } else {
                    field<u16>(contextBase, 0x60) = field<u16>(channelInfo, 0x38);
                    field<u16>(contextBase, 0x62) = field<u16>(channelInfo, 0x3A);
                    field<u16>(contextBase, 0x64) = field<u16>(channelInfo, 0x3C);
                }
                if (waveInfo.mIsLoop) {
                    field<u16>(contextBase, 0x6C) = field<u16>(channelInfo, 0x3E);
                    field<u16>(contextBase, 0x6E) = field<u16>(channelInfo, 0x40);
                    field<u16>(contextBase, 0x70) = field<u16>(channelInfo, 0x42);
                }
                mVoice->setAdpcmCoefs(i, (s16*)((s32)coefsBefore + 2));
            }
            nn::snd::WaveBuffer* waveBuffer = (nn::snd::WaveBuffer*)((u8*)this + field<s32>(coefsBefore, 0x2E) * 16);
            nn::snd::initializeWaveBuffer(waveBuffer);
            waveBuffer->mData = field<s32>(coefsBefore, 0x22);
            waveBuffer->mSampleNum = waveInfo.mLoopEndFrame - startSample;
            waveBuffer->mIsLoop = false;
            s32 waveChannel = i;
            if (waveInfo.mSampleFormat == 3) waveBuffer->mAdpcmContext = (nn::snd::AdpcmContext*)(contextBase + 0x60);
            bool isLoop = waveInfo.mIsLoop;
            s32 isLastBuffer = 1 - isLoop;
            nw::snd::internal::driver::MultiVoice* voice = mVoice;
            if (1 < isLoop) isLastBuffer = 0;
            voice->appendWaveBuffer(waveChannel, waveBuffer, isLastBuffer);
            if (waveInfo.mIsLoop) {
                nn::snd::initializeWaveBuffer((nn::snd::WaveBuffer*)((u8*)waveBuffer + 0x18));
                field<s32>(waveBuffer, 0x18) = (s32)&data[field<s32>(coefsBefore, 0x2A)];
                field<s32>(waveBuffer, 0x1C) = waveInfo.mLoopEndFrame - mLoopStartFrame;
                field<u8>(waveBuffer, 0x28) = 1;
                s32 loopChannel = i;
                if (waveInfo.mSampleFormat == 3) field<s32>(waveBuffer, 0x20) = contextBase + 0x6C;
                mVoice->appendWaveBuffer(loopChannel, (nn::snd::WaveBuffer*)((u8*)waveBuffer + 0x18), true);
            }
            i++;
        } while (i < field<s32>(coefsBefore, 0x26));
    }
}

void nw::snd::internal::driver::Channel::start(const nw::snd::internal::WaveInfo& waveInfo, s32 length, u32 startOffset)
{
    mLength = length;
    mLfo.reset();
    mEnvelope.reset(sMinEnvelopeDecibels);
    mSweepCounter = 0;
    mVoice->setup(waveInfo);
    appendWaveBuffers(waveInfo, startOffset);
    mVoice->setPanMode(mPanMode);
    mVoice->setPanCurve(mPanCurve);
    mVoice->setInterpolationType(mInterpolationType);
    mVoice->start();
    mIsActive = true;
}
