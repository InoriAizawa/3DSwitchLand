#include "Library/Nn/SndOutputMode.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nn/SndVoiceMix.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern f32 data_003B0910;
extern f32 data_003B0914;
extern f32 data_003B0918;

void nw::snd::internal::driver::MultiVoice::setup(const nw::snd::internal::WaveInfo& waveInfo)
{
    mSampleFormat = waveInfo.mSampleFormat;
    for (s32 i = 0; mVoiceNum > i; i++) {
        nn::snd::Voice* voice = mVoices[i];
        if (voice) {
            voice->setChannelNum(1);
            s32 sampleFormat = 1;
            switch (mSampleFormat) {
            case 0:
                sampleFormat = 0;
                break;
            case 3:
                sampleFormat = 2;
                break;
            case 1: case 2: default:
                break;
            }
            voice->setSampleFormat(sampleFormat);
            voice->setSampleRate(waveInfo.mSampleRate);
            if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
            s32 voiceInterpolationType = 0;
            u8 interpolationType = sHardwareManager.mInterpolationType;
            if (interpolationType == 0) {
                voiceInterpolationType = 2;
            } else if (interpolationType == 1) {
                voiceInterpolationType = 1;
            }
            voice->setInterpolationType(voiceInterpolationType);
        }
    }
    mIsPaused = false;
    mIsPausing = false;
    mIsStarting = false;
    mIsStarted = false;
}

void nw::snd::internal::driver::MultiVoice::setLowPassFreq(f32 freq)
{
    if (mLowPassFreq != freq) {
        mLowPassFreq = freq;
        mSyncFlags |= 16;
    }
}

void nw::snd::internal::driver::MultiVoice::setPanMode(u8 panMode)
{
    if (mPanMode != panMode) {
        mPanMode = panMode;
        mSyncFlags |= 8;
    }
}

void nw::snd::internal::driver::MultiVoice::setMainSend(f32 send)
{
    f32 mainSend = send + 1.0f;
    if (mainSend < 0.0f) mainSend = 0.0f;
    if (mMainSend != mainSend) {
        mMainSend = mainSend;
        mSyncFlags |= 8;
    }
}

void nw::snd::internal::driver::MultiVoice::setPanCurve(u8 panCurve)
{
    if (mPanCurve != panCurve) {
        mPanCurve = panCurve;
        mSyncFlags |= 8;
    }
}

void nw::snd::internal::driver::MultiVoice::setPriority(s32 priority)
{
    mPriority = priority;
    nw::snd::internal::driver::MultiVoiceManager::getInstance()->changePriority(this);
    if (mPriority == 1) {
        for (s32 i = 0; mVoiceNum > i; i++) {
            nn::snd::Voice* voices = mVoices[i];
            if (voices) voices->setPriority(1);
        }
    }
}

void nw::snd::internal::driver::MultiVoice::calcMix(s32 channel, nn::snd::MixParam* mix)
{
    nw::snd::internal::PanInfo panInfo;
    f32 mainSend = mMainSend;
    if (mainSend > 1.0f) {
        mainSend = 1.0f;
    } else if (mainSend < 0.0f) {
        mainSend = 0.0f;
    }
    f32 fxSendA = mFxSends[0];
    if (fxSendA > 1.0f) {
        fxSendA = 1.0f;
    } else if (!(fxSendA > 0.0f)) {
        fxSendA = 0.0f;
    }
    f32 fxSendB = mFxSends[1];
    if (fxSendB > 1.0f) {
        fxSendB = 1.0f;
    } else if (!(fxSendB > 0.0f)) {
        fxSendB = 0.0f;
    }
    f32 rightRatio = 0.0f;
    panInfo.mCurve = 0;
    panInfo.mIsCenterZeroDecibel = false;
    panInfo.mIsZeroDecibelClamp = false;
    f32 rearRatio = rightRatio;
    f32 frontRatio = rightRatio;
    f32 x4 = rightRatio;
    switch (mPanCurve) {
    case 1:
        break;
    case 2:
        panInfo.mIsCenterZeroDecibel = true;
        panInfo.mIsZeroDecibelClamp = true;
        goto L4E;
    case 3:
        panInfo.mCurve = 1;
        goto L4E;
    case 4:
        panInfo.mCurve = 1;
        break;
    case 5:
        panInfo.mCurve = 1;
        panInfo.mIsCenterZeroDecibel = true;
        panInfo.mIsZeroDecibelClamp = true;
        goto L4E;
    case 6:
        panInfo.mCurve = 2;
        goto L4E;
    case 7:
        panInfo.mCurve = 2;
        break;
    case 8:
        panInfo.mCurve = 2;
        panInfo.mIsCenterZeroDecibel = true;
        panInfo.mIsZeroDecibelClamp = true;
        goto L4E;
    case 0: default:
        goto L4E;
    }
    panInfo.mIsCenterZeroDecibel = true;
L4E:;
    if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
    SndOutputMode outputMode = sHardwareManager.mOutputMode;
    if (outputMode == cSndOutputMode_Mono) {
        f32 monoRatio = nw::snd::internal::calcPanRatio(panInfo, data_003B0910);
        rightRatio = monoRatio;
        x4 = monoRatio;
    } else if (outputMode == cSndOutputMode_Stereo || outputMode == cSndOutputMode_Surround) {
        s32 voiceNum = mVoiceNum;
        if (voiceNum <= 1 || mPanMode != 1) {
            f32 pan = mPan;
            if (voiceNum == 2) {
                if (channel == 0) {
                    pan -= 1.0f;
                } else if (channel == 1) {
                    pan += 1.0f;
                }
            }
            x4 = nw::snd::internal::calcPanRatio(panInfo, pan);
            rightRatio = nw::snd::internal::calcPanRatio(panInfo, data_003B0910 - pan);
        } else if (channel != 0) {
            if (channel == 1) {
                x4 = 0.0f;
                rightRatio = nw::snd::internal::calcPanRatio(panInfo, data_003B0910 - mPan);
            }
        } else {
            x4 = nw::snd::internal::calcPanRatio(panInfo, mPan);
            rightRatio = 0.0f;
        }
    }
    if (outputMode == cSndOutputMode_Mono || outputMode == cSndOutputMode_Stereo) {
        frontRatio = nw::snd::internal::calcSurroundPanRatio(panInfo, data_003B0914);
        rearRatio = nw::snd::internal::calcSurroundPanRatio(panInfo, data_003B0918);
    } else if (outputMode == cSndOutputMode_Surround) {
        frontRatio = nw::snd::internal::calcSurroundPanRatio(panInfo, mSurroundPan);
        rearRatio = nw::snd::internal::calcSurroundPanRatio(panInfo, data_003B0918 - mSurroundPan);
    }
    mix->mMainBus[0] = frontRatio * x4 * mainSend;
    mix->mAuxBusA[0] = fxSendA * (frontRatio * x4);
    mix->mAuxBusB[0] = fxSendB * (frontRatio * x4);
    mix->mMainBus[1] = frontRatio * rightRatio * mainSend;
    mix->mAuxBusA[1] = fxSendA * (frontRatio * rightRatio);
    mix->mAuxBusB[1] = fxSendB * (frontRatio * rightRatio);
    mix->mMainBus[2] = rearRatio * x4 * mainSend;
    mix->mAuxBusA[2] = fxSendA * (rearRatio * x4);
    mix->mAuxBusB[2] = fxSendB * (rearRatio * x4);
    mix->mMainBus[3] = rearRatio * rightRatio * mainSend;
    mix->mAuxBusA[3] = fxSendA * (rearRatio * rightRatio);
    mix->mAuxBusB[3] = fxSendB * (rearRatio * rightRatio);
}
