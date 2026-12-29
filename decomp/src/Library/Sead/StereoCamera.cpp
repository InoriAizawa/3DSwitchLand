#include "Enemy/StereoCamera.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/AudioDataMgr.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

sead::StereoCamera::StereoCamera()
{
    nn::math::MTX34Copy(&mLeftCamera.mMatrix, &sIdentityMatrix34);
    nn::math::MTX34Copy(&mLeftCamera.mDirectMatrix, &sIdentityMatrix34);
    nn::math::MTX34Copy(&mRightCamera.mMatrix, &sIdentityMatrix34);
    nn::math::MTX34Copy(&mRightCamera.mDirectMatrix, &sIdentityMatrix34);
}

void sead::AudioPlayer::createSoundHeap(u32 size, sead::Heap* heap)
{
    void* soundHeap = newFromHeap(0x2C, heap, 32);
    if (soundHeap) new (soundHeap) sead::SoundHeap(size, heap);
    mSoundHeap = (sead::SoundHeap*)soundHeap;
    mAudioDataMgr->setSoundHeap((sead::SoundHeap*)soundHeap);
}
