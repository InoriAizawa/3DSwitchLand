#include "Library/Nw/WaveSoundPlayerUpdate.hpp"

#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/SoundThreadPlayerCallback.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/WaveSoundCallback.hpp"
#include "Library/Nw/WaveSoundCallbackInfo.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Library/Nw/WaveSoundPlayer.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SoundThreadPlayerCallback::onBeginFrame()
{

}

bool nw::snd::internal::driver::WaveSoundPlayer::startChannel(nw::snd::internal::WaveSoundCallback* callback, s32 callbackArg)
{
    nw::snd::internal::WaveSoundCallbackInfo callbackInfo;
    nw::snd::internal::WaveSoundNoteInfo waveSoundNoteInfo;
    nw::snd::internal::WaveInfo waveInfo;
    s32 priority = mChannelPriority + 64;
    waveSoundNoteInfo.mAdshr.mAttack = 0;
    waveSoundNoteInfo.mAdshr.mDecay = 0;
    waveSoundNoteInfo.mAdshr.mSustain = 0;
    waveSoundNoteInfo.mAdshr.mHold = 0;
    waveSoundNoteInfo.mAdshr.mRelease = 0;
    callbackInfo.mWaveSoundFile = NULL;
    callbackInfo.mIndex = 0;
    callbackInfo.mNoteIndex = 0;
    callbackInfo.mCallbackArg = 0;
    callbackInfo.mPlayerHeapDataManager = NULL;
    callbackInfo.mWaveSoundFile = mWaveSoundFile;
    s32 index = mIndex;
    callbackInfo.mCallbackArg = callbackArg;
    callbackInfo.mIndex = index;
    callbackInfo.mPlayerHeapDataManager = mPlayerHeapDataManager;
    if (callback->getWaveSoundData(&mParam, &waveSoundNoteInfo, &waveInfo, &callbackInfo)) {
        u8 startOffsetType = mStartOffsetType;
        s32 startOffset = 0;
        if (startOffsetType == 0) {
            startOffset = mStartOffset;
        } else if (startOffsetType == 1) {
            s32 startOffset2 = mStartOffset;
            s32 sampleRate = waveInfo.mSampleRate;
            startOffset = (s32)(join((s32)((s64)startOffset2 * sampleRate), (s32)(((s64)startOffset2 * sampleRate) >> 32)) / join(0x3E8, 0));
        }
        if ((u32)waveInfo.mLoopEndFrame >= (u32)startOffset) {
            s32 channelCount = waveInfo.mChannelCount;
            if (channelCount > 2) channelCount = 2;
            nw::snd::internal::driver::Channel* channel = nw::snd::internal::driver::Channel::alloc(channelCount, priority, (s32)&nw::snd::internal::driver::WaveSoundPlayer::channelCallback, (s32)this);
            if (channel) {
                channel->mEnvelope.setAttack(mParam.mAdshr.mAttack);
                channel->mEnvelope.setHold(mParam.mAdshr.mHold);
                channel->mEnvelope.setDecay(mParam.mAdshr.mDecay);
                channel->mEnvelope.mSustain = mParam.mAdshr.mSustain;
                channel->mEnvelope.setRelease(mParam.mAdshr.mRelease);
                channel->mIsReleasePriorityFix = mIsReleasePriorityFix;
                channel->mVoice->setFrontBypass(mIsFrontBypass);
                channel->start(waveInfo, -1, startOffset);
                mChannel = channel;
                mIsChannelStarted = true;
                return true;
            }
        }
    }
    return false;
}

void nw::snd::internal::driver::WaveSoundPlayer::onUpdateFrame()
{
    if (mIsActive && mIsStarted) {
        if (!mIsPaused) {
            if (!mIsChannelStarted) {
                if (startChannel(mCallback, mCallbackArg)) goto L25;
                if (!mIsStarted) return;
            } else {
                if (mChannel) goto L25;
                mIsFinished = true;
            }
            nw::snd::internal::driver::SoundThread::getInstance()->unregisterPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::SoundThreadPlayerCallback&)*this));
            mIsStarted = false;
            return;
        }
    L25:;
        updateChannelParam();
    }
}

void nw::snd::internal::driver::WaveSoundPlayer::onShutdown()
{
    stop();
}
