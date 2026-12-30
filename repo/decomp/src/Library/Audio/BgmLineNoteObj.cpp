#include "Library/Audio/BgmLineNoteObj.hpp"

#include "Library/Audio/BgmBeatCounterUpdate.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineInfo.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/SequenceSound.hpp"
#include "Library/Nw/SequenceSoundHandle.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/StreamSound.hpp"
#include "Library/Nw/StreamSoundHandle.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::BgmLineNoteObj::update()
{
    s32 v3;
    al::BgmLine::update();
    if (mIsActive) {
        if (mRestNoteNum <= 0) {
            v3 = 0;
        } else {
            if (readTrackVariable(0, 0) == 1) goto L17;
            writeVariable(0, 1);
            v3 = mRestNoteNum - 1;
        }
        mRestNoteNum = v3;
    L17:;
        s32 v8 = readTrackVariable(0, 2);
        s32 tick = getTick();
        if (v8 == 1) {
            s32 v9 = mNoteIndex - 1;
            if (tick >= v9 * 0x60) writeVariable(2, 0);
        }
    }
}

al::BgmLineNoteObj::BgmLineNoteObj(al::BgmLineInfo* info, al::BgmPlayParamList* playParamList)
    : al::BgmLine(info, playParamList)
{
    mRestNoteNum = 0;
    mNoteIndex = 0;
}

// Writes the variable of the sequence and of all its 16 tracks.
bool al::BgmLine::writeVariable(s32 varNo, s32 value)
{
    s32 b18[1];
    new (b18) nw::snd::SequenceSoundHandle(mPlayer->mSoundHandle);
    nw::snd::internal::SequenceSound* sequenceSound = (nw::snd::internal::SequenceSound*)field<s32>(b18, 0x0);
    if (!sequenceSound) {
        ((nw::snd::SequenceSoundHandle*)b18)->detachSound();
        return false;
    }
    sequenceSound->writeVariable(varNo, (s16)value);
    for (s32 i = 0; i < 16; i++) {
        nw::snd::internal::SequenceSound* sequenceSound2 = (nw::snd::internal::SequenceSound*)field<s32>(b18, 0x0);
        if (sequenceSound2) sequenceSound2->writeTrackVariable(i, varNo, (s16)value);
    }
    ((nw::snd::SequenceSoundHandle*)b18)->detachSound();
    return true;
}

bool al::BgmLinePlayer::setTempoRate(f32 rate)
{
    s32 b10[1];
    new (b10) nw::snd::SequenceSoundHandle(mSoundHandle);
    nw::snd::internal::SequenceSound* sequenceSound = (nw::snd::internal::SequenceSound*)field<s32>(b10, 0x0);
    if (!sequenceSound) {
        ((nw::snd::SequenceSoundHandle*)b10)->detachSound();
        return false;
    }
    sequenceSound->setTempoRatio(rate);
    ((nw::snd::SequenceSoundHandle*)b10)->detachSound();
    return true;
}

// Starts the music again in its other tempo, at the same place of the tune.
void al::BgmLinePlayer::restartInTempo()
{
    s32 streamHandle[1];
    s32 samplePos = 0;
    s32 newSamplePos = samplePos;
    s32 startMsec = samplePos;
    if (mSoundHandle->isAttachedSound()) {
        new (streamHandle) nw::snd::StreamSoundHandle(mSoundHandle);
        nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(streamHandle, 0x0);
        if (streamSound) samplePos = streamSound->getPlaySamplePosition();
        al::BgmPlayParam* playParam = mPlayParam;
        s32 tempoMode = mTempoMode;
        s32 oneMeasureSampleHurry = playParam->mOneMeasureSampleHurry;
        s32 oneMeasureSample = playParam->mOneMeasureSample;
        if (tempoMode == 0) {
            newSamplePos = playParam->mStartSample + toInt((f32)(samplePos - playParam->mStartSampleHurry) * (f32)oneMeasureSample / (f32)oneMeasureSampleHurry);
        } else if (tempoMode == 2) {
            newSamplePos = playParam->mStartSampleHurry + toInt((f32)(samplePos - playParam->mStartSample) * (f32)oneMeasureSampleHurry / (f32)oneMeasureSample);
        }
        startMsec = toInt((f32)newSamplePos * 0.000031250001f * 1000.0f);
        ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
    }
    mSoundHandle->stop(0);
    mIsStopped = true;
    startCurrent(startMsec, 0);
}

s32 al::BgmLine::readTrackVariable(s32 trackNo, s32 varNo)
{
    s32 b18[1];
    s32 b14[2];
    new (b18) nw::snd::SequenceSoundHandle(mPlayer->mSoundHandle);
    nw::snd::internal::SequenceSound* sequenceSound = (nw::snd::internal::SequenceSound*)field<s32>(b18, 0x0);
    if (!sequenceSound) {
        ((nw::snd::SequenceSoundHandle*)b18)->detachSound();
        return -1;
    }
    field<u16>(b14, 0x0) = -1;
    sequenceSound->readTrackVariable(trackNo, varNo, (s16*)b14);
    s16 v5 = field<s16>(b14, 0x0);
    ((nw::snd::SequenceSoundHandle*)b18)->detachSound();
    return v5;
}

nw::snd::internal::driver::SoundThreadLock::~SoundThreadLock()
{
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    nw::snd::internal::driver::SoundThread* instance = nw::snd::internal::driver::SoundThread::getInstance();
    s32 v = instance->mLock.mLockCount - 1;
    instance->mLock.mLockCount = v;
    if (v == 0) {
        instance->mLock.mOwner = 0;
        do {
            v2 = ldrex((s32)&instance->mLock);
            v3 = strex(-v2, (s32)&instance->mLock);
        } while (v3 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (-v2 > 1) v4 = svc<0x22, 0x3f>(v5, sAddressArbiter, (s32)&instance->mLock, 0, 1, (s32)this, 0);
    }
}

s32 al::BgmLineNoteObj::getTick()
{
    return mPlayer->getTick();
}

bool nw::snd::internal::SequenceSound::readTrackVariable(s32 trackNo, s32 varNo, s16* value)
{
    if (mIsPlayerAvailable) {
        nw::snd::internal::driver::SequenceTrack* playerTrack = mPlayer.getPlayerTrack(trackNo);
        if (playerTrack) {
            *value = playerTrack->getVariable(varNo);
            return true;
        }
    }
    *value = -1;
    return true;
}

s16 nw::snd::internal::driver::SequenceTrack::getVariable(s32 varNo)
{
    return mVariables[varNo];
}

f32 nw::snd::internal::driver::HardwareManager::getOutputVolume()
{
    s32 counter = mMasterVolume.mCounter;
    s32 frame = mMasterVolume.mFrame;
    f32 target = mMasterVolume.mTarget;
    if (counter < frame) {
        f32 origin = mMasterVolume.mOrigin;
        target = (target - origin) * (f32)counter / (f32)frame + origin;
    }
    s32 counter2 = mResetVolume.mCounter;
    s32 frame2 = mResetVolume.mFrame;
    f32 target2 = mResetVolume.mTarget;
    if (counter2 < frame2) {
        f32 origin2 = mResetVolume.mOrigin;
        target2 = (target2 - origin2) * (f32)counter2 / (f32)frame2 + origin2;
    }
    return target2 * target;
}

s32 nw::snd::internal::StreamSound::getPlaySamplePosition()
{
    s32 soundThreadLock3[1];
    s32 soundThreadLock2[1];
    s32 soundThreadLock[1];
    s32 v3;
    if (!mIsPlayerAvailable) return 0;
    nn::os::CriticalSection* criticalSection = &nw::snd::internal::driver::SoundThread::getInstance()->mLock;
    if (tls() != criticalSection->mOwner) {
        s32 v = 1;
        do {
            s32 v2 = ldrex((s32)criticalSection);
            if (v2 <= 0) {
                clrex();
                v = 0;
                break;
            }
            v3 = strex(-v2, (s32)criticalSection);
        } while (v3 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (v != 0) {
            criticalSection->mOwner = tls();
        } else {
            criticalSection->enterImpl();
        }
    }
    criticalSection->mLockCount++;
    if (!mPlayer.mIsActive || !mPlayer.mTracks[0].mIsActive) {
        ((nw::snd::internal::driver::SoundThreadLock*)soundThreadLock3)->~SoundThreadLock();
        return -1;
    }
    if (!mPlayer.mIsPrepared) {
        ((nw::snd::internal::driver::SoundThreadLock*)soundThreadLock2)->~SoundThreadLock();
        return 0;
    }
    nw::snd::internal::driver::MultiVoice* voice = mPlayer.mChannels[0].mVoice;
    s32 currentPlayingSample = 0;
    if (voice) currentPlayingSample = voice->getCurrentPlayingSample();
    s32 v6 = mPlayer.mPlayBlockIndex * mPlayer.mDataInfo.mBlockSampleCount + currentPlayingSample;
    ((nw::snd::internal::driver::SoundThreadLock*)soundThreadLock)->~SoundThreadLock();
    return v6;
}

nw::snd::internal::driver::SequenceTrack* nw::snd::internal::driver::SequenceSoundPlayer::getPlayerTrack(s32 trackNo)
{
    return trackNo <= 0xF ? mTracks[trackNo] : NULL;
}

s32 nw::snd::internal::driver::MultiVoice::getCurrentPlayingSample()
{
    nn::snd::Voice* voices = mVoices[0];
    if (!voices) return (s32)voices;
    return voices->getPlayPosition();
}
