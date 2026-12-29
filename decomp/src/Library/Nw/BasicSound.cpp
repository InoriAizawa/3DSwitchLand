#include "Library/Nw/SoundPlayer.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/PlayerHeap.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SoundActorStop.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundPauseState.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::ExternalSoundPlayer::removeSound(nw::snd::internal::BasicSound* sound)
{
    ((nw::ut::internal::LinkListImpl*)this)->erase(&sound->mExternalPlayerLink);
    sound->detachExternalSoundPlayer();
}

nw::snd::internal::BasicSound::BasicSound()
{
    mAmbientVolume = 1.0f;
    mAmbientPitch = 1.0f;
    mAmbientPan = 0.0f;
    mAmbientSurroundPan = 0.0f;
    mAmbientFxSend = 0.0f;
    mAmbientLpfFreq = 0.0f;
    mAmbientBiquadFilterValue = 0.0f;
    mAmbientBiquadFilterType = 0;
    mAmbientPriority = 0;
    mAmbientUserData = 0;
    mActorVolume = 1.0f;
    mActorPitch = 1.0f;
    mActorPan = 0.0f;
    mFadeVolumeOrigin = 0.0f;
    mFadeVolumeTarget = 0.0f;
    mFadeVolumeFrame = 0;
    mFadeVolumeCounter = 0;
    mPauseFadeOrigin = 0.0f;
    mPauseFadeTarget = 0.0f;
    mPauseFadeFrame = 0;
    mPauseFadeCounter = 0;
    mIsInitialized = false;
    mVolumeOrigin = 0.0f;
    mVolumeTarget = 0.0f;
    mVolumeFrame = 0;
    mVolumeCounter = 0;
    mInstanceLink.mNext = NULL;
    mInstanceLink.mPrev = NULL;
    mPlayerLink.mNext = NULL;
    mPlayerLink.mPrev = NULL;
    mPriorityLink.mNext = NULL;
    mPriorityLink.mPrev = NULL;
    mExternalPlayerLink.mNext = NULL;
    mExternalPlayerLink.mPrev = NULL;
}

void nw::snd::internal::BasicSound::finalize()
{
    if (mIsInitialized) {
        if (mIsStarted) {
            nw::snd::internal::DriverCommandManager* stopCommandManager = nw::snd::internal::DriverCommandManager::getInstance();
            void* stopCommand = stopCommandManager->allocCommand(6);
            field<s32>(stopCommand, 0xC) = stopCommandManager->mWriteIndex;
            field<u8>(stopCommand, 0x4) = 6;
            field<s32>(stopCommand, 0x10) = (s32)getBasicSoundPlayer();
            field<u8>(stopCommand, 0x14) = mIsFadeOut;
            stopCommandManager->pushCommand(stopCommand);
        }
        mIsPlayerAvailable = false;
        mPlayerState = 2;
        mSoundId = -1;
        nw::snd::SoundHandle* generalHandle = mGeneralHandle;
        if (generalHandle) generalHandle->detachSound();
        nw::snd::SoundHandle* tempGeneralHandle = mTempGeneralHandle;
        if (tempGeneralHandle) tempGeneralHandle->detachSound();
        if (isAttachedTempSpecialHandle()) detachTempSpecialHandle();
        if (mPlayerHeap) mSoundPlayer->freePlayerHeap(this);
        nw::snd::SoundPlayer* soundPlayer = mSoundPlayer;
        if (soundPlayer) soundPlayer->removeSound(this);
        nw::snd::internal::ExternalSoundPlayer* externalSoundPlayer = mExternalSoundPlayer;
        if (externalSoundPlayer) externalSoundPlayer->removeSound(this);
        S_0022ABB8__8* argAllocator = mAmbientInfo.mArgAllocator;
        if (argAllocator) {
            vcall<void>(argAllocator, 0xC, (s32)mAmbientInfo.mArg, (s32)this);
            mAmbientInfo.mArg = NULL;
        }
        mIsStarted = false;
        mIsFadeOut = false;
        nw::snd::internal::DriverCommandManager* commandManager = nw::snd::internal::DriverCommandManager::getInstance();
        void* finalizeCommand = commandManager->allocCommand(6);
        field<s32>(finalizeCommand, 0xC) = commandManager->mWriteIndex;
        field<u8>(finalizeCommand, 0x4) = 4;
        field<s32>(finalizeCommand, 0x10) = (s32)getBasicSoundPlayer();
        commandManager->pushCommand(finalizeCommand);
        mIsInitialized = false;
    }
}

void nw::snd::internal::BasicSound::initialize()
{
    nw::snd::internal::driver::BasicSoundPlayer* basicSoundPlayer6 = getBasicSoundPlayer();
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    mPlayerHeap = NULL;
    mGeneralHandle = NULL;
    mTempGeneralHandle = NULL;
    mSoundPlayer = NULL;
    mSoundActor = NULL;
    mSoundId = -1;
    mExternalSoundPlayer = NULL;
    mAmbientInfo.mParamUpdateCallback = NULL;
    mAmbientInfo.mArgUpdateCallback = 0;
    mAmbientInfo.mArgAllocator = NULL;
    mAmbientInfo.mArg = NULL;
    mAmbientInfo.mArgSize = 0;
    mPlayerState = 0;
    mPauseState = cSoundPauseState_Normal;
    mIsUnpause = false;
    mIsStart = false;
    mIsStarted = false;
    mIsAutoStop = false;
    mIsFadeOut = false;
    mIsPlayerAvailable = false;
    mAutoStopCounter = 0;
    mUpdateCounter = 0;
    mFadeVolumeOrigin = 1.0f;
    mFadeVolumeTarget = 1.0f;
    mFadeVolumeFrame = 0;
    mFadeVolumeCounter = 0;
    mPauseFadeOrigin = 1.0f;
    mPauseFadeTarget = 1.0f;
    mPauseFadeFrame = 0;
    mPauseFadeCounter = 0;
    mInitialVolume = 1.0f;
    mPitch = 1.0f;
    mPanOffset = 0.0f;
    mVolumeOrigin = 1.0f;
    mVolumeTarget = 1.0f;
    mVolumeFrame = 0;
    mVolumeCounter = 0;
    mLpfFreq = 0.0f;
    mBiquadFilterType = 0;
    mBiquadFilterValue = 0.0f;
    mSurroundPan = 0.0f;
    mMainSend = 0.0f;
    mFxSends[0] = 0.0f;
    mFxSends[1] = 0.0f;
    mAmbientVolume = 1.0f;
    mAmbientPitch = 1.0f;
    mAmbientPan = 0.0f;
    mAmbientSurroundPan = 0.0f;
    mAmbientFxSend = 0.0f;
    mAmbientLpfFreq = 0.0f;
    mAmbientBiquadFilterValue = 0.0f;
    mAmbientBiquadFilterType = 0;
    mAmbientPriority = 0;
    mActorPitch = 1.0f;
    mActorVolume = 1.0f;
    mActorPan = 0.0f;
    void* p = instance->allocCommand(6);
    field<s32>(p, 0xC) = instance->mWriteIndex;
    field<u8>(p, 0x4) = 3;
    field<s32>(p, 0x14) = (s32)&mIsPlayerAvailable;
    field<s32>(p, 0x10) = (s32)basicSoundPlayer6;
    instance->pushCommand(p);
    mIsInitialized = true;
}

void nw::snd::SoundPlayer::freePlayerHeap(nw::snd::internal::BasicSound* sound)
{
    nw::snd::internal::PlayerHeap* playerHeap = sound->mPlayerHeap;
    if (!playerHeap) return;
    playerHeap->detachSound();
    sound->detachPlayerHeap();
    mHeapList.insert(&mHeapList.mNode, &playerHeap->mPlayerLink);
}

void nw::snd::internal::BasicSound::updateParam()
{
    nw::snd::SoundPlayer* soundPlayer = mSoundPlayer;
    s32 volumeCounter = mVolumeCounter;
    s32 volumeFrame = mVolumeFrame;
    f32 baseVolume = soundPlayer->mVolume * (mInitialVolume * 1.0f);
    f32 volumeTarget = mVolumeTarget;
    if (volumeCounter < volumeFrame) {
        f32 volumeOrigin = mVolumeOrigin;
        volumeTarget = (volumeTarget - volumeOrigin) * (f32)volumeCounter / (f32)volumeFrame + volumeOrigin;
    }
    s32 fadeVolumeCounter = mFadeVolumeCounter;
    s32 fadeVolumeFrame = mFadeVolumeFrame;
    f32 movedVolume = volumeTarget * baseVolume;
    f32 fadeVolumeTarget = mFadeVolumeTarget;
    if (fadeVolumeCounter < fadeVolumeFrame) {
        f32 fadeVolumeOrigin = mFadeVolumeOrigin;
        fadeVolumeTarget = (fadeVolumeTarget - fadeVolumeOrigin) * (f32)fadeVolumeCounter / (f32)fadeVolumeFrame + fadeVolumeOrigin;
    }
    s32 pauseFadeCounter = mPauseFadeCounter;
    s32 pauseFadeFrame = mPauseFadeFrame;
    f32 fadedVolume = fadeVolumeTarget * movedVolume;
    f32 pauseFadeTarget = mPauseFadeTarget;
    if (pauseFadeCounter < pauseFadeFrame) {
        f32 pauseFadeOrigin = mPauseFadeOrigin;
        pauseFadeTarget = (pauseFadeTarget - pauseFadeOrigin) * (f32)pauseFadeCounter / (f32)pauseFadeFrame + pauseFadeOrigin;
    }
    f32 ambientVolume = mAmbientVolume;
    s32 biquadFilterType = mBiquadFilterType;
    f32 biquadFilterValue = mBiquadFilterValue;
    s32 filterType = biquadFilterType;
    s32 noFilter = 0;
    f32 pausedVolume = pauseFadeTarget * fadedVolume;
    if (filterType == noFilter) {
        biquadFilterType = soundPlayer->mBiquadFilterType;
        biquadFilterValue = soundPlayer->mBiquadFilterValue;
        filterType = biquadFilterType;
        noFilter = 0;
    }
    f32 volume = mActorVolume * (ambientVolume * pausedVolume);
    f32 pan = mActorPan + (mAmbientPan + (mPanOffset + 0.0f));
    f32 surroundPan = mAmbientSurroundPan + (mSurroundPan + 0.0f);
    f32 pitch = mActorPitch * (mAmbientPitch * (mPitch * 1.0f));
    f32 lpfFreq = soundPlayer->mLpfFreq + (mAmbientLpfFreq + mLpfFreq);
    if (filterType == noFilter) {
        biquadFilterType = mAmbientBiquadFilterType;
        biquadFilterValue = mAmbientBiquadFilterValue;
    }
    f32 mainSend = soundPlayer->mMainSend + (mMainSend + 0.0f);
    f32 fxSendB = 0.0f + mFxSends[1] + soundPlayer->mFxSends[1];
    f32 fxSendA = 0.0f + mFxSends[0] + soundPlayer->mFxSends[0] + mAmbientFxSend;
    nw::snd::internal::DriverCommandManager* commandManager = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = commandManager->allocCommand(0xF);
    field<s32>(command, 0xC) = commandManager->mWriteIndex;
    field<u8>(command, 0x4) = 8;
    field<s32>(command, 0x10) = (s32)getBasicSoundPlayer();
    field<f32>(command, 0x14) = volume;
    field<f32>(command, 0x18) = pitch;
    field<f32>(command, 0x1C) = pan;
    field<f32>(command, 0x20) = surroundPan;
    field<f32>(command, 0x24) = lpfFreq;
    field<s32>(command, 0x28) = biquadFilterType;
    field<f32>(command, 0x2C) = biquadFilterValue;
    field<f32>(command, 0x30) = mainSend;
    field<f32>(command, 0x34) = fxSendA;
    field<f32>(command, 0x38) = fxSendB;
    commandManager->pushCommand(command);
}

void nw::snd::internal::BasicSound::updateMoveValue()
{
    s32 fadeVolumeCounter = mFadeVolumeCounter;
    if (fadeVolumeCounter < mFadeVolumeFrame) mFadeVolumeCounter = fadeVolumeCounter + 1;
    s32 volumeCounter = mVolumeCounter;
    if (volumeCounter < mVolumeFrame) mVolumeCounter = volumeCounter + 1;
}

void nw::snd::internal::BasicSound::detachPlayerHeap()
{
    mPlayerHeap = NULL;
}

void nw::snd::internal::BasicSound::detachSoundActor()
{
    mSoundActor = NULL;
}

void nw::snd::SoundPlayer::removeSound(nw::snd::internal::BasicSound* sound)
{
    mPriorityList.erase(&sound->mPriorityLink);
    ((nw::ut::internal::LinkListImpl*)this)->erase(&sound->mPlayerLink);
    sound->mSoundPlayer = NULL;
}

void nw::snd::internal::BasicSound::onUpdatePlayerPriority()
{

}

void nw::snd::internal::PlayerHeap::detachSound()
{
    mSound = NULL;
}

nw::ut::internal::RuntimeTypeInfo* nw::snd::internal::BasicSound::getRuntimeTypeInfo()
{
    return &sBasicSoundTypeInfo;
}
