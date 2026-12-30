#include "Library/Nw/SequenceTrackParts.hpp"

#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/LfoTarget.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SequenceTrack::updateChannelParam()
{
    s32 fxSends[2];
    s32 volumeTarget;
    s32 pitchBendTarget;
    s32 panTarget;
    s32 surroundPanTarget;
    if (mIsOpened && mChannelList) {
        s16 volumeCounter = mVolumeCounter;
        s16 volumeFrame = mVolumeFrame;
        if (volumeCounter >= volumeFrame) {
            volumeTarget = mVolumeTarget;
        } else {
            u8 volumeOrigin = mVolumeOrigin;
            volumeTarget = (u8)((mVolumeTarget - volumeOrigin) * volumeCounter / volumeFrame + volumeOrigin);
        }
        nw::snd::internal::driver::SequenceSoundPlayer* player = mPlayer;
        s16 pitchBendFrame = mPitchBendFrame;
        s16 pitchBendCounter = mPitchBendCounter;
        f32 trackVolume = (f32)(u32)(volumeTarget * ((s16)player->mMainVolume * (s16)mVolume2)) * 4.881899e-7f;
        f32 volume = player->mVolume * trackVolume * (mExtVolume * trackVolume);
        if (pitchBendCounter >= pitchBendFrame) {
            pitchBendTarget = mPitchBendTarget;
        } else {
            s8 pitchBendOrigin = mPitchBendOrigin;
            pitchBendTarget = (s8)((mPitchBendTarget - pitchBendOrigin) * pitchBendCounter / pitchBendFrame + pitchBendOrigin);
        }
        s16 panFrame = mPanFrame;
        f32 pan = player->mPan;
        s16 panCounter = mPanCounter;
        f32 pitch = (f32)pitchBendTarget * 0.0078125f * (f32)(u32)mBendRange;
        f32 pitchRatio = player->mPitch * mExtPitch;
        if (panCounter >= panFrame) {
            panTarget = mPanTarget;
        } else {
            s8 panOrigin = mPanOrigin;
            panTarget = (s8)((mPanTarget - panOrigin) * panCounter / panFrame + panOrigin);
        }
        f32 panValue = (f32)panTarget * 0.015873017f;
        if (panValue > 1.0f) {
            panValue = 1.0f;
        } else if (panValue < -1.0f) {
            panValue = -1.0f;
        }
        s16 surroundPanCounter = mSurroundPanCounter;
        s16 surroundPanFrame = mSurroundPanFrame;
        f32 channelPan = pan + mPanRange * (panValue * player->mPanRange) + mExtPan;
        if (surroundPanCounter >= surroundPanFrame) {
            surroundPanTarget = mSurroundPanTarget;
        } else {
            s8 surroundPanOrigin = mSurroundPanOrigin;
            surroundPanTarget = (s8)((mSurroundPanTarget - surroundPanOrigin) * surroundPanCounter / surroundPanFrame + surroundPanOrigin);
        }
        f32 surroundPanValue = (f32)surroundPanTarget * 0.015873017f;
        if (surroundPanValue > 2.0f) {
            surroundPanValue = 2.0f;
        } else if (surroundPanValue < 0.0f) {
            surroundPanValue = 0.0f;
        }
        u8 biquadFilterType = player->mBiquadFilterType;
        s32 filterType = mBiquadFilterType;
        f32 channelSurroundPan = surroundPanValue + player->mSurroundPan;
        f32 extSurroundPan = mExtSurroundPan;
        if (biquadFilterType != 0) filterType = biquadFilterType;
        f32 filterValue = biquadFilterType != 0 ? player->mBiquadFilterValue : mBiquadFilterValue;
        f32 lpfFreq = player->mLpfFreq + mLpfFreq;
        s32 i = 0;
        f32 mainSend = player->mMainSend + ((f32)(u32)mMainSend * 0.007874016f - 1.0f);
        do {
            f32 fxSend2 = mPlayer->getFxSend((u8)i);
            u8 fxSend_ = mFxSends[i];
            s32 channelFxSend = (s32)fxSends + (i << 2);
            i++;
            field<f32>(channelFxSend, 0x0) = fxSend2 + (f32)(u32)fxSend_ * 0.007874016f;
        } while (i < 2);
        nw::snd::internal::driver::Channel* channel = mChannelList;
        while (channel) {
            channel->mUserVolume = volume;
            channel->mUserPitch = pitch;
            channel->mUserPitchRatio = pitchRatio;
            channel->mUserPan = channelPan;
            channel->mUserSurroundPan = channelSurroundPan + extSurroundPan;
            channel->mUserLowPassFreq = lpfFreq;
            channel->setBiquadFilter(filterType, filterValue);
            channel->mUserMainSend = mainSend;
            channel->mUserFxSends[0] = field<f32>(fxSends, 0x0);
            channel->mUserFxSends[1] = field<f32>(fxSends, 0x4);
            channel->mLfo.mParam = mLfoParam;
            channel->mLfoTarget = mLfoTarget;
            channel = channel->mNext;
        }
    }
}

void nw::snd::internal::driver::MultiVoice::pause(bool isPaused)
{
    if (mIsPaused != isPaused) {
        mIsPaused = isPaused;
        mSyncFlags |= 2;
    }
}

void nw::snd::internal::driver::Channel::clearCallback()
{
    if (this) {
        mCallback = 0;
        mCallbackArg = 0;
    }
}

void nw::snd::internal::driver::SequenceTrack::initParam()
{
    mExtVolume = 1.0f;
    mExtPitch = 1.0f;
    mExtPan = 0.0f;
    mExtSurroundPan = 0.0f;
    mPanRange = 1.0f;
    mBaseAddress = NULL;
    mCurrentAddress = NULL;
    mIsConditionTrue = true;
    mIsNoteWait = true;
    mIsTie = false;
    mIsMonophonic = false;
    mCallStackDepth = 0;
    mWait = 0;
    mIsMute = false;
    mIsSilence = false;
    mIsNoteFinishWait = false;
    mIsPortamento = false;
    mIsDamper = false;
    mBankIndex = 0;
    mProgramNo = 0;
    mLfoParam.initialize();
    mLfoTarget = cLfoTarget_Pitch;
    mSweepPitch = 0.0f;
    mVolumeOrigin = 0x7F;
    mVolumeTarget = 0x7F;
    mVolumeFrame = 0;
    mVolumeCounter = 0;
    mPanOrigin = 0;
    mPanTarget = 0;
    mPanFrame = 0;
    mPanCounter = 0;
    mSurroundPanOrigin = 0;
    mSurroundPanTarget = 0;
    mSurroundPanFrame = 0;
    mSurroundPanCounter = 0;
    mVolume2 = 0x7F;
    mVelocityRange = 0x7F;
    mPitchBendOrigin = 0;
    mPitchBendTarget = 0;
    mPitchBendFrame = 0;
    mPitchBendCounter = 0;
    mBendRange = 2;
    mInitPan = 0;
    mTranspose = 0;
    mPriority = 64;
    mPortamentoKey = 0x3C;
    mPortamentoTime = 0;
    mAttack = 0xFF;
    mDecay = 0xFF;
    mSustain = 0xFF;
    mRelease = 0xFF;
    mEnvelopeHold = 0xFF;
    mMainSend = 0x7F;
    mFxSends[0] = 0;
    mFxSends[1] = 0;
    mLpfFreq = 0.0f;
    mBiquadFilterType = 0;
    mBiquadFilterValue = 0.0f;
    s32 variablePointer = (s32)((u8*)this + 0x9E);
    s32 pairNum = 8;
    do {
        field<u16>(variablePointer, 0x2) = -1;
        pairNum--;
        field<u16>(variablePointer, 0x4) = -1;
        variablePointer += 4;
    } while (pairNum != 0);
}

void nw::snd::internal::driver::SequenceTrack::setVolume(f32 volume)
{
    mExtVolume = volume;
}

nw::snd::internal::driver::SequenceTrack::SequenceTrack()
{
    mIsOpened = false;
    mLfoParam.initialize();
    mVolumeOrigin = 0;
    mVolumeTarget = 0;
    mVolumeFrame = 0;
    mVolumeCounter = 0;
    mPanOrigin = 0;
    mPanTarget = 0;
    mPanFrame = 0;
    mPanCounter = 0;
    mSurroundPanOrigin = 0;
    mSurroundPanTarget = 0;
    mSurroundPanFrame = 0;
    mSurroundPanCounter = 0;
    mPitchBendOrigin = 0;
    mPitchBendTarget = 0;
    mPitchBendFrame = 0;
    mPitchBendCounter = 0;
    mPlayer = NULL;
    mChannelList = NULL;
    initParam();
}

nw::snd::internal::driver::SequenceTrack::~SequenceTrack()
{
    updateChannelParam();
    nw::snd::internal::driver::Channel* channelList = mChannelList;
    while (channelList) {
        bool isActive = channelList->mIsActive;
        if (isActive) isActive = true;
        if (isActive) channelList->noteOff();
        channelList = channelList->mNext;
    }
    nw::snd::internal::driver::Channel* channelList2 = mChannelList;
    while (channelList2) {
        channelList2->clearCallback();
        channelList2 = channelList2->mNext;
    }
    mChannelList = NULL;
    mIsOpened = false;
}
