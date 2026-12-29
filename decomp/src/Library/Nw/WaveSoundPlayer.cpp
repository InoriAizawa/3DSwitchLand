#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/DisposeCallback.hpp"
#include "Library/Nw/EnvStatus.hpp"
#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/SoundArchiveLoaderItem.hpp"
#include "Library/Nw/SoundThreadPlayerCallback.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/WaveSoundCallback.hpp"
#include "Library/Nw/WaveSoundPlayer.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

f32 nw::snd::internal::driver::BasicSoundPlayer::getFxSend(s32 auxBus)
{
    return mFxSend[auxBus];
}

void nw::snd::internal::driver::Channel::noteOff()
{
    if (mEnvelope.mStatus != cEnvStatus_Release) {
        nw::snd::internal::driver::MultiVoice* voice = mVoice;
        if (voice && !mIsReleasePriorityFix) voice->setPriority(1);
        mEnvelope.mStatus = cEnvStatus_Release;
    }
    mIsPaused = false;
}

void nw::snd::internal::driver::WaveSoundPlayer::initialize()
{
    nw::snd::internal::driver::BasicSoundPlayer::initialize();
    mIsReleasePriorityFix = false;
    mPanRange = 1.0f;
    mChannelPriority = 64;
    mCallback = NULL;
    mCallbackArg = 0;
    mIndex = -1;
    mWaveSoundFile = NULL;
    mParam.mPitch = 1.0f;
    mParam.mPan = 64;
    mParam.mSurroundPan = 0;
    mParam.mFxSends[0] = 0;
    mParam.mFxSends[1] = 0;
    mParam.mMainSend = 0x7F;
    mLfoParam.initialize();
    mIsChannelStarted = false;
    mChannel = NULL;
    mIsPrepared = false;
}

void nw::snd::internal::driver::WaveSoundPlayer::updateChannelParam()
{
    s32 noteFxSends[1];
    s32 fxSends[2];
    f32 x5;
    if (mChannel) {
        u8 pan = mParam.mPan;
        f32 volume = mVolume * 1.0f;
        f32 panScale = 0.015873017f;
        f32 pitch = mParam.mPitch * (mPitch * 1.0f);
        u8 surroundPan = mParam.mSurroundPan;
        f32 pan2 = mPan;
        f32 x4 = pan2 + mPanRange * (pan > 1 ? 0.0f + (f32)(pan - 64) * panScale : 0.0f + (f32)(pan - 0x3F) * panScale);
        if (surroundPan <= 0x3F) pan2 = flt(surroundPan);
        if (surroundPan <= 0x3F) {
            x5 = (f32)(u32)bits(pan2);
        } else {
            panScale = 0.015625f;
            x5 = (f32)(u32)(surroundPan + 1);
        }
        u8 biquadFilterType = mBiquadFilterType;
        f32 biquadFilterValue = mBiquadFilterValue;
        s32 i = 0;
        f32 channelSurroundPan = mSurroundPan + (0.0f + x5 * panScale);
        f32 lpfFreq = mLpfFreq + 0.0f;
        f32 noteMainSend = (f32)(u32)mParam.mMainSend * 0.007874016f - 1.0f;
        f32 mainSend = mMainSend;
        field<u8>(noteFxSends, 0x0) = mParam.mFxSends[0];
        field<u8>(noteFxSends, 0x1) = mParam.mFxSends[1];
        do {
            s32 channelFxSend = (s32)fxSends + (i << 2);
            field<f32>(channelFxSend, 0x0) = 0.0f + (f32)(u32)field<u8>(noteFxSends, i) * 0.007874016f;
            f32 fxSend2 = getFxSend((u8)i);
            i++;
            field<f32>(channelFxSend, 0x0) = fxSend2 + field<f32>(channelFxSend, 0x0);
        } while (i < 2);
        mChannel->mPanMode = mPanMode;
        mChannel->mPanCurve = mPanCurve;
        mChannel->mUserVolume = volume;
        mChannel->mUserPitchRatio = pitch;
        mChannel->mUserPan = x4;
        mChannel->mUserLowPassFreq = lpfFreq;
        mChannel->setBiquadFilter(biquadFilterType, biquadFilterValue);
        mChannel->mUserMainSend = mainSend + (noteMainSend + 0.0f);
        mChannel->mUserFxSends[0] = field<f32>(fxSends, 0x0);
        mChannel->mUserFxSends[1] = field<f32>(fxSends, 0x4);
        mChannel->mUserSurroundPan = channelSurroundPan;
        mChannel->mLfo.mParam = mLfoParam;
    }
}

void nw::snd::internal::driver::WaveSoundPlayer::channelCallback(nw::snd::internal::driver::Channel* channel, s32 status, nw::snd::internal::driver::WaveSoundPlayer* player)
{
    if (status == 2) channel->clearCallback();
    player->mChannel = NULL;
}

void nw::snd::internal::driver::WaveSoundPlayer::setPlayerHeapDataManager(nw::snd::internal::PlayerHeapDataManager* playerHeapDataManager)
{
    mPlayerHeapDataManager = playerHeapDataManager;
    mIsPrepared = true;
}

void nw::snd::internal::driver::WaveSoundPlayer::stop()
{
    if (mIsStarted) {
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::SoundThreadPlayerCallback&)*this));
        mIsStarted = false;
    }
}

void nw::snd::internal::driver::WaveSoundPlayer::pause(bool isPaused)
{
    mIsPaused = isPaused;
    nw::snd::internal::driver::Channel* channel = mChannel;
    if (channel && channel->mIsActive) {
        bool isPaused2 = channel->mIsPaused;
        if (isPaused2) isPaused2 = true;
        if (isPaused2 != isPaused) {
            channel->mIsPaused = isPaused;
            channel->mVoice->pause(isPaused);
        }
    }
}

void nw::snd::internal::driver::WaveSoundPlayer::start()
{
    nw::snd::internal::driver::SoundThread::getInstance()->registerPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::SoundThreadPlayerCallback&)*this));
    mIsStarted = true;
}

bool nw::snd::internal::driver::WaveSoundPlayer::prepare(void* waveSoundFile, s32 index, s32 startOffsetType, s32 startOffset, nw::snd::internal::WaveSoundCallback* callback, s32 callbackArg, bool isPrepared)
{
    bool flag = mIsActive;
    s32 zero_ = 0;
    if (flag != zero_) {
        flag = mIsStarted;
        zero_ = 0;
    }
    if (flag != zero_) {
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::SoundThreadPlayerCallback&)*this));
        mIsStarted = false;
    }
    mCallback = callback;
    mCallbackArg = callbackArg;
    mWaveSoundFile = waveSoundFile;
    mIndex = index;
    mStartOffsetType = startOffsetType;
    mStartOffset = startOffset;
    nw::snd::internal::driver::DisposeCallbackManager::getInstance()->registerDisposeCallback(&((nw::snd::internal::driver::DisposeCallback&)*this));
    mIsActive = true;
    if (isPrepared) mIsPrepared = true;
    return true;
}

void nw::snd::internal::driver::WaveSoundPlayer::finalize()
{
    if (mIsActive) {
        nw::snd::internal::driver::DisposeCallbackManager::getInstance()->unregisterDisposeCallback(&((nw::snd::internal::driver::DisposeCallback&)*this));
        mIsActive = false;
    }
    nw::snd::internal::driver::Channel* channel = mChannel;
    if (channel && channel->mIsActive) {
        updateChannelParam();
        mChannel->noteOff();
    }
    nw::snd::internal::driver::Channel* channel2 = mChannel;
    if (channel2) channel2->clearCallback();
    mChannel = NULL;
    nw::snd::internal::driver::BasicSoundPlayer::finalize();
}

nw::snd::internal::driver::WaveSoundPlayer::WaveSoundPlayer()
{
    nw::snd::internal::driver::DisposeCallback::mDisposeLink.mNext = NULL;
    nw::snd::internal::driver::DisposeCallback::mDisposeLink.mPrev = NULL;
    mCallbackLink.mNext = NULL;
    mCallbackLink.mPrev = NULL;
    mLfoParam.initialize();
    mParam.mAdshr.mAttack = 0;
    mParam.mAdshr.mDecay = 0;
    mParam.mAdshr.mSustain = 0;
    mParam.mAdshr.mHold = 0;
    mParam.mAdshr.mRelease = 0;
}
