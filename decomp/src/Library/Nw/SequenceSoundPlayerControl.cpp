#include "Library/Nw/NoteOnInfo.hpp"

#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/DisposeCallback.hpp"
#include "Library/Nw/MmlSequenceTrackAllocator.hpp"
#include "Library/Nw/SequenceMute.hpp"
#include "Library/Nw/SequenceNoteOnCallback.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Library/Nw/SoundArchiveLoaderItem.hpp"
#include "Library/Nw/SoundThreadPlayerCallback.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sSetMuteFunc;
extern s32 sSetMuteAdjust;
extern s32 sSetVolumeFunc;
extern s32 sSetVolumeAdjust;
extern s32 sSetPitchFunc;
extern s32 sSetPitchAdjust;
extern s32 sSetPanFunc;
extern s32 sSetPanAdjust;

void nw::snd::internal::driver::SequenceTrack::setLpfFreq(f32 freq)
{
    mLpfFreq = freq;
}

void nw::snd::internal::driver::SequenceTrack::setSequenceData(void* sequenceData, s32 offset)
{
    mBaseAddress = (u8*)sequenceData;
    mCurrentAddress = (u8*)((u8*)sequenceData + offset);
}

void nw::snd::internal::driver::SequenceTrack::setSilence(bool isSilence, s32 fadeTime)
{
    s32 currentVolume;
    mIsSilence = isSilence;
    nw::snd::internal::driver::Channel* channelList = mChannelList;
    while (channelList) {
        u8* silenceVolume = &channelList->mSilenceVolumeFrom;
        u16 frame = field<u16>(silenceVolume, 0x2);
        u16 counter = field<u16>(silenceVolume, 0x4);
        s32 isFinished = counter < frame ? 0 : 1;
        if (isFinished != 0) {
            currentVolume = silenceVolume[1];
        } else {
            u8 originVolume = *silenceVolume;
            currentVolume = (u8)((silenceVolume[1] - originVolume) * counter / frame + originVolume);
        }
        *silenceVolume = currentVolume;
        silenceVolume[1] = !isSilence ? 0xFF : 0;
        field<u16>(silenceVolume, 0x2) = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)(fadeTime + 4))) >> 32) >> 2;
        field<u16>(silenceVolume, 0x4) = 0;
        channelList = channelList->mNext;
    }
}

void nw::snd::internal::driver::SequenceTrack::setModDepth(f32 depth)
{
    mLfoParam.mDepth = depth;
}

void nw::snd::internal::driver::SequenceTrack::setModSpeed(f32 speed)
{
    mLfoParam.mSpeed = speed;
}

void nw::snd::internal::driver::SequenceTrack::setPanRange(f32 range)
{
    mPanRange = range;
}

void nw::snd::internal::driver::SequenceTrack::setBankIndex(s32 bankIndex)
{
    mBankIndex = bankIndex;
}

void nw::snd::internal::driver::SequenceTrack::setTranspose(s8 transpose)
{
    mTranspose = transpose;
}

void nw::snd::internal::driver::SequenceTrack::setSurroundPan(f32 pan)
{
    mExtSurroundPan = pan;
}

void nw::snd::internal::driver::SequenceTrack::pauseAllChannels(bool isPaused)
{
    nw::snd::internal::driver::Channel* channelList = mChannelList;
    while (channelList) {
        if (channelList->mIsActive) {
            bool isChannelPaused = channelList->mIsPaused;
            if (isChannelPaused) isChannelPaused = true;
            if (isChannelPaused != isPaused) {
                channelList->mIsPaused = isPaused;
                channelList->mVoice->pause(isPaused);
            }
        }
        channelList = channelList->mNext;
    }
}

void nw::snd::internal::driver::SequenceTrack::setBiquadFilter(s32 type, f32 value)
{
    mBiquadFilterType = type;
    mBiquadFilterValue = value;
}

void nw::snd::internal::driver::SequenceTrack::setVariable(s32 varNo, s32 value)
{
    mVariables[varNo] = value;
}

void nw::snd::internal::driver::SequenceTrack::setVelocityRange(f32 range)
{
    mVelocityRange = toUInt(range);
}

void nw::snd::internal::driver::SequenceSoundPlayer::initialize()
{
    nw::snd::internal::driver::BasicSoundPlayer::initialize();
    mIsStarted = false;
    mIsPaused = false;
    mIsReleasePriorityFix = false;
    mTempoRatio = 1.0f;
    mTickFraction = 0.0f;
    mSkipTickCounter = 0;
    mSkipTimeCounter = 0.0f;
    mPanRange = 1.0f;
    mTickCounter = 0;
    mUserProcCallback = NULL;
    mUserProcArg = 0;
    mTempo = 0x78;
    mTimebase = 0x30;
    mMainVolume = 0x7F;
    mChannelPriority = 64;
    mNoteOnCallback = NULL;
    s32 v3 = (s32)((u8*)this + 0xC6);
    s32 i = 8;
    mIsPrepared = false;
    do {
        field<u16>(v3, 0x2) = -1;
        i--;
        field<u16>(v3, 0x4) = -1;
        v3 += 4;
    } while (i != 0);
    s32 trackIndex = 0;
    s32 v5 = trackIndex;
    do {
        mTracks[trackIndex] = NULL;
        s32 v6 = (s32)((u8*)this + trackIndex * 4 + 0x4);
        v5 += 2;
        trackIndex += 2;
        field<s32>(v6, 0x88) = 0;
    } while (v5 < 16);
    mBankFiles[0] = NULL;
    mBankFiles[1] = NULL;
    mBankFiles[2] = NULL;
    mBankFiles[3] = NULL;
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackPan(u32 trackFlags, f32 pan)
{
    setTrackParam(trackFlags, sSetPanFunc, sSetPanAdjust, pan);
}

void nw::snd::internal::driver::SequenceSoundPlayer::stop()
{
    finishPlayer();
}

void nw::snd::internal::driver::SequenceSoundPlayer::finishPlayer()
{
    if (mIsStarted) {
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::SoundThreadPlayerCallback&)*this));
        mIsStarted = false;
    }
    for (s32 i = 0; i < 16; i++) {
        nw::snd::internal::driver::SequenceTrack* track = i <= 0xF ? mTracks[i] : NULL;
        if (track) {
            track->close();
            nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator = mTrackAllocator;
            s32 v5 = (s32)((u8*)this + i * 4);
            trackAllocator->freeTrack((nw::snd::internal::driver::SequenceTrack*)field<s32>(v5, 0x88));
            field<s32>(v5, 0x88) = 0;
        }
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackMute(u32 trackFlags, SequenceMute mute)
{
    u32 restFlags = trackFlags;
    s32 i = 0;
    s32 sSetMuteFunc2 = sSetMuteFunc;
    s32 sSetMuteAdjust2 = sSetMuteAdjust;
    while ((s32)restFlags != 0) {
        if ((s32)(restFlags & 1) != 0) {
            nw::snd::internal::driver::SequenceTrack* track = i <= 0xF ? mTracks[i] : NULL;
            if (track) {
                s32 object = (s32)((u8*)track + (sSetMuteAdjust2 >> 1));
                ((void (*)(s32, s32))((sSetMuteAdjust2 & 1) != 0 ? field<s32>(field<s32>(object, 0x0), sSetMuteFunc2) : sSetMuteFunc2))(object, mute);
            }
        }
        i++;
        restFlags >>= 1;
        if (i >= 16) break;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackPitch(u32 trackFlags, f32 pitch)
{
    setTrackParam(trackFlags, sSetPitchFunc, sSetPitchAdjust, pitch);
}

nw::snd::internal::driver::SequenceTrack* nw::snd::internal::driver::SequenceSoundPlayer::getTrack(s32 trackNo)
{
    return trackNo <= 0xF ? mTracks[trackNo] : NULL;
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackVolume(u32 trackFlags, f32 volume)
{
    setTrackParam(trackFlags, sSetVolumeFunc, sSetVolumeAdjust, volume);
}

void nw::snd::internal::driver::SequenceSoundPlayer::vf20()
{

}

void nw::snd::internal::driver::SequenceSoundPlayer::pause(bool isPaused)
{
    s32 i = 0;
    mIsPaused = isPaused;
L9:;
    for (;;) {
        nw::snd::internal::driver::SequenceTrack* track = mTracks[i];
        for (;;) {
            if (track) track->pauseAllChannels(isPaused);
            i++;
            if (i >= 16) break;
            if (i <= 0xF) goto L9;
            track = NULL;
        }
        break;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setup(nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator, u32 allocTrackFlags, nw::snd::internal::SequenceNoteOnCallback* noteOnCallback)
{
    s32 v3;
    s32 trackNo;
    nw::snd::internal::driver::SequenceTrack* track;
    s32 v5;
L0_0:;
    mNoteOnCallback = noteOnCallback;
    u32 countFlags = allocTrackFlags;
    u32 restFlags = allocTrackFlags;
    s32 trackCount = 0;
    if ((s32)countFlags == 0) goto LC;
L8:;
    if ((s32)(countFlags & 1) != 0) goto L9_1;
    goto LA;
L9_1:;
    trackCount++;
LA:;
    v3 = countFlags & 1;
    countFlags >>= 1;
    if ((s32)countFlags != 0) goto L8;
LC:;
    if (trackAllocator->getAllocatableTrackCount() >= trackCount) goto L17;
    goto L12;
L17:;
    trackNo = 0;
    if ((s32)restFlags == 0) goto L2E;
L1A:;
    if ((s32)(restFlags & 1) == 0) goto L2B;
L1C:;
    track = trackAllocator->allocTrack(this);
    if (trackNo > 0xF) goto L2B;
L24:;
    mTracks[trackNo] = track;
    track->mTrackNo = trackNo;
    track->mIsFrontBypass = mIsFrontBypass;
L2B:;
    v5 = restFlags & 1;
    restFlags >>= 1;
    trackNo++;
    if ((s32)restFlags != 0) goto L1A_2B0;
    goto L2E;
L1A_2B0:;
    if ((s32)(restFlags & 1) == 0) goto L2B;
    goto L1C;
L2E:;
    nw::snd::internal::driver::DisposeCallbackManager::getInstance()->registerDisposeCallback(&((nw::snd::internal::driver::DisposeCallback&)*this));
    mTrackAllocator = trackAllocator;
    mIsActive = true;
    return;
L12:;
    finalize();
}

void nw::snd::internal::driver::SequenceSoundPlayer::start()
{
    nw::snd::internal::driver::SoundThread::getInstance()->registerPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::SoundThreadPlayerCallback&)*this));
    mIsStarted = true;
}

nw::snd::internal::driver::Channel* nw::snd::internal::driver::SequenceSoundPlayer::noteOn(s32 bankIndex, nw::snd::internal::driver::NoteOnInfo* info)
{
    nw::snd::internal::SequenceNoteOnCallback* noteOnCallback = mNoteOnCallback;
    return noteOnCallback->noteOn(this, bankIndex, info);
}

void nw::snd::internal::driver::SequenceSoundPlayer::prepare(void* sequenceData, s32 offset, void** bankFiles, s32 bankCount, bool isPrepared)
{
    nw::snd::internal::driver::SequenceTrack* firstTrack = mTracks[0];
    s32 restCount = bankCount;
    if (firstTrack) {
        if (sequenceData) {
            firstTrack->setSequenceData(sequenceData, offset);
            firstTrack->open();
        }
        if (bankFiles && restCount != 0) {
            s32 i = 0;
            do {
                restCount--;
                void* bankFile = bankFiles[i];
                s32 v4 = (s32)((u8*)this + i * 4);
                i++;
                field<s32>(v4, 0xEC) = (s32)bankFile;
            } while (restCount != 0);
        }
        if (isPrepared) mIsPrepared = true;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::finalize()
{
    mIsFinished = true;
    finishPlayer();
    if (mIsActive) {
        nw::snd::internal::driver::DisposeCallbackManager::getInstance()->unregisterDisposeCallback(&((nw::snd::internal::driver::DisposeCallback&)*this));
        mIsActive = false;
    }
    nw::snd::internal::driver::BasicSoundPlayer::finalize();
}

nw::snd::internal::driver::SequenceSoundPlayer::SequenceSoundPlayer()
{
    nw::snd::internal::driver::DisposeCallback::mDisposeLink.mNext = NULL;
    nw::snd::internal::driver::DisposeCallback::mDisposeLink.mPrev = NULL;
    mCallbackLink.mNext = NULL;
    mCallbackLink.mPrev = NULL;
    s32 trackIndex = 0;
    s32 v3 = 0;
    do {
        mTracks[trackIndex] = NULL;
        s32 v4 = (s32)((u8*)this + trackIndex * 4 + 0x4);
        v3 += 2;
        trackIndex += 2;
        field<s32>(v4, 0x88) = 0;
    } while (v3 < 16);
}
