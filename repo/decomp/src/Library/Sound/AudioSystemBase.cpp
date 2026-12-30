#include "Library/Sound/AudioSystemBase.hpp"

#include "Library/Sead/Audio3DMgr.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SeadAudioPlayerHeapCtrl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern f32 sSoundInteriorSize;
extern f32 sSoundMaxVolumeDistance;
extern f32 sSoundUnitDistance;
extern s32 sSoundClippingMode;
extern f32 sSoundSurroundDepth;
extern s32 sSoundSpeakerPosition;

void al::AudioSystemBase::initPlayer(s32 a1)
{
    al::SeadAudioPlayer* audioPlayer = mAudioPlayer;
    audioPlayer->initialize(a1);
}

al::AudioSystemBase::AudioSystemBase()
{
    mAudioPlayer = NULL;
    s32 v = 0;
    do {
        void** p = &mModules[safeIndex(v, 3)];
        v++;
        *p = NULL;
    } while (v < 3);
    mAudioPlayer = new al::SeadAudioPlayer();
}

void al::AudioSystemBase::init()
{
    sead::Audio3DListenerParam audio3DListenerParam;
    al::SeadAudioPlayer* seadAudioPlayer = mAudioPlayer;
    void* p = operator new(4);
    if (p) func_001E611C((S_001E611C*)p);
    seadAudioPlayer->mHeapCtrl = (sead::SoundHeapCtrl*)p;
    field<s32>(p, 0x0) = (s32)seadAudioPlayer->mAudioPlayer->mSoundHeap;
    nn::snd::setClippingMode((u8)sSoundClippingMode);
    nn::snd::setSpeakerPosition((u8)sSoundSpeakerPosition);
    nn::snd::setSurroundDepth(sSoundSurroundDepth);
    audio3DListenerParam.unkC = 0;
    audio3DListenerParam.mUnitBiquadFilterValue = 0.5f;
    audio3DListenerParam.mMaxBiquadFilterValue = 1.0f;
    audio3DListenerParam.mInteriorSize = sSoundInteriorSize;
    audio3DListenerParam.mMaxVolumeDistance = sSoundMaxVolumeDistance;
    audio3DListenerParam.mUnitDistance = sSoundUnitDistance;
    seadAudioPlayer->mAudio3DMgr->setListenerParam(audio3DListenerParam);
}

void func_001E611C(S_001E611C* a0)
{
    a0->unk0 = 0;
}

void nn::snd::setClippingMode(s32 mode)
{
    sMasterSettings.setClippingMode(mode);
}

void nn::snd::setSurroundDepth(f32 depth)
{
    sMasterSettings.setSurroundDepth(depth);
}

void nn::snd::setSpeakerPosition(s32 position)
{
    sMasterSettings.setSpeakerPosition(position);
}

void sead::Audio3DMgr::setListenerParam(const sead::Audio3DListenerParam& param)
{
    mListener->mInteriorSize = param.mInteriorSize;
    mListener->mMaxVolumeDistance = param.mMaxVolumeDistance;
    mListener->mUnitDistance = param.mUnitDistance;
    mListener->unk54 = param.unkC;
    mListener->mUnitBiquadFilterValue = param.mUnitBiquadFilterValue;
    mListener->mMaxBiquadFilterValue = param.mMaxBiquadFilterValue;
}

void al::AudioSystemBase::stopAll(s32 fadeFrames)
{
    mAudioPlayer->stopAll(fadeFrames);
}

void al::AudioSystemBase::finalize()
{
    al::SeadAudioPlayer* audioPlayer = mAudioPlayer;
    if (!audioPlayer) return;
    audioPlayer->finalize();
}
