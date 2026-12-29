#include "Library/Nw/StreamSoundPlayerCallback.hpp"

#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nn/SndVoiceState.hpp"
#include "Library/Nn/SndWaveBufferStatus.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::StreamSoundPlayer::onUpdateAudioFrame()
{
    if (mIsStarted && mTracks[0].mIsActive) {
        nw::snd::internal::driver::MultiVoice* voice = mChannels[0].mVoice;
        if (voice && voice->isPlaying()) {
            if (data_003EF04C != 0) {
                mIsLoadWaiting = true;
                updatePauseStatus();
            }
            if (!mIsPlayingLastBlock && unk8A == 0 && !mIsLoadWaiting) {
                s32 playBufferBlockIndex = mPlayBufferBlockIndex;
                if (mChannels[0].mWaveBuffers[playBufferBlockIndex].mStatus == cSndWaveBufferStatus_Done) {
                L2B:;
                    while ((s32)mLoadTasks.mCount == 0 || mLoadTaskCount < mLoadAheadBlockCount - 2) {
                        for (;;) {
                            s32 endedBufferBlockIndex = mPlayBufferBlockIndex;
                            s32 nextBlockIndex = mPlayBlockIndex + 1;
                            mPlayBlockIndex = nextBlockIndex;
                            s32 lastBlock = mLastBlock;
                            if (nextBlockIndex > lastBlock && mDataInfo.mIsLoop) {
                                mPlayBlockIndex = mLoopStartBlock;
                                s32 loopCount = mLoopCount;
                                if (loopCount != 0x7FFFFFFF) mLoopCount = loopCount + 1;
                            }
                            mPlayBufferBlockIndex = endedBufferBlockIndex + 1;
                            if (endedBufferBlockIndex + 1 >= mPlayBufferBlockCount) {
                                mPlayBufferBlockIndex = 0;
                                mPlayBufferBlockCount = mLoadBufferBlockCount;
                            }
                            if (mPlayBufferBlockIndex == mPlayBufferBlockCount - 1) {
                                unk8C = 0;
                                unk8B = 0;
                            }
                            s32 v4 = mPlayBlockIndex;
                            s32 v5 = lastBlock - 1;
                            if (v4 >= v5) {
                                v4 = mDataInfo.mIsLoop;
                                v5 = 0;
                            }
                            if (v4 == v5) mIsPlayingLastBlock = true;
                            requestLoadBlock();
                            s32 nextBufferBlockIndex = mPlayBufferBlockIndex;
                            if (mChannels[0].mWaveBuffers[nextBufferBlockIndex].mStatus != cSndWaveBufferStatus_Done) break;
                            if (mIsPlayingLastBlock) return;
                            if (!mIsLoadWaiting) goto L2B;
                        }
                        return;
                    }
                    mIsLoadDelayed = true;
                    mIsLoadWaiting = true;
                    s32 isPause = 0;
                    bool isVoicePaused = mIsVoicePaused;
                    if (mIsPaused) isPause = 1;
                    if (1 != 0) isPause = 1;
                    if (isVoicePaused != isPause) {
                        for (s32 i = 0; mChannelCount > i; i++) {
                            nw::snd::internal::driver::MultiVoice* channelVoice = mChannels[i].mVoice;
                            if (channelVoice) channelVoice->pause(isPause);
                        }
                        mIsVoicePaused = isPause;
                    }
                }
            }
        }
    }
}

void nw::snd::internal::driver::StreamSoundPlayer::updateTrackVoices(nw::snd::internal::driver::StreamTrack* track)
{
    f32 fxSends[2];
    if (track->mIsActive) {
        u8 pan = track->mInfo.mPan;
        f32 volume = track->mUserVolume * ((f32)(u32)track->mInfo.mVolume * 0.007874016f * (mVolume * 1.0f));
        f32 pitch = mPitch * 1.0f;
        f32 x3 = mPan + 0.0f;
        u8 biquadFilterType = mBiquadFilterType;
        f32 biquadFilterValue = mBiquadFilterValue;
        s32 i = 0;
        f32 trackPan = track->mUserPan + (pan > 1 ? x3 + (f32)(pan - 64) * 0.015873017f : x3 + (f32)(pan - 0x3F) * 0.015873017f);
        f32 surroundPan = mSurroundPan + (track->mUserSurroundPan + 0.0f);
        f32 lowPassFreq = mLpfFreq + 1.0f;
        f32 mainSend = mMainSend + 0.0f;
        do {
            s32 busFxSend = (s32)&fxSends[i];
            field<f32>(busFxSend, 0x0) = 0.0f;
            f32 playerFxSend = getFxSend((u8)i);
            i++;
            field<f32>(busFxSend, 0x0) = playerFxSend + field<f32>(busFxSend, 0x0);
        } while (i < 2);
        for (s32 j = 0; track->mInfo.mChannelCount > j; j++) {
            nw::snd::internal::driver::MultiVoice* voice = track->mChannels[j]->mVoice;
            if (voice) {
                voice->setVolume(volume);
                voice->setPitch(pitch);
                voice->setLowPassFreq(lowPassFreq);
                voice->setBiquadFilter(biquadFilterType, biquadFilterValue);
                voice->setMainSend(mainSend);
                for (s32 k = 0; k < 2; k++) {
                    voice->setFxSend((u8)k, fxSends[k]);
                }
                u8 channelCount = track->mInfo.mChannelCount;
                if (channelCount != 1) {
                    if (channelCount == 2) {
                        f32 channelPan = trackPan;
                        if (j == 0) {
                            channelPan = trackPan - 1.0f;
                        } else if (j == 1) {
                            channelPan += 1.0f;
                        }
                        voice->setPan(channelPan);
                    }
                } else {
                    voice->setPan(trackPan);
                }
                voice->setSurroundPan(surroundPan);
            }
        }
    }
}

void nw::snd::internal::driver::StreamSoundPlayer::onUpdateFrame()
{
    s32 isEnd;
    if (mIsLoadFailed) {
        stop();
        return;
    }
    nw::ut::internal::LinkListNode* next = mLoadTasks.mNode.mNext;
    s32 isEmpty = next != &mLoadTasks.mNode ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            u8 taskStatus = field<u8>(next, -0x50);
            void* task = (u8*)next + -0x60;
            next = next->mNext;
            if (taskStatus != 3) break;
            mLoadTasks.erase((nw::ut::internal::LinkListNode*)((u8*)task + 0x60));
            if (task) {
                vcall<void>(task, 0x0);
                mLoadTaskPool.free(task);
            }
            isEnd = next != &mLoadTasks.mNode ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
    if (mIsStarted) {
        s32 channelCount = mChannelCount;
        s32 i = 0;
        if (channelCount > 0) {
            while (mChannels[i].mVoice) {
                i++;
                if (channelCount <= i) goto L42;
            }
            stop();
            mIsFinished = true;
            return;
        }
    L42:;
        for (s32 j = 0; mTrackCount > j; j++) {
            updateTrackVoices(&mTracks[j]);
        }
    }
    if (mIsLoadWaiting && (s32)mLoadTasks.mCount == 0 && data_003EF04C == 0) {
        mIsLoadWaiting = false;
        updatePauseStatus();
    }
    if (mIsLoadDelayed) mIsLoadDelayed = false;
}

bool nw::snd::internal::driver::MultiVoice::isPlaying()
{
    nn::snd::Voice* voices = mVoices[0];
    if (!voices || voices->mState != cSndVoiceState_Play) return false;
    return true;
}

void nw::snd::internal::driver::StreamSoundPlayer::onShutdown()
{
    stop();
}
