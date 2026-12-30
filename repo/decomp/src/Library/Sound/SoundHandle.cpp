#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Sound/SoundHandle.hpp"
#include "Types.hpp"

extern u8 data_003D63F8[];

sead::SoundHandle::SoundHandle()
{
    mHandle.mSound = NULL;
    unk8 = (s32)data_003D63F8;
}

sead::SoundHandle* sead::SoundHandle::reset()
{
    mHandle.detachSound();
    return this;
}

void sead::SoundHandle::stop(s32 fadeFrames)
{
    mHandle.stop(fadeFrames);
}

void nw::snd::SoundHandle::stop(s32 fadeFrames)
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (!sound) return;
    sound->stop(fadeFrames);
}

nw::snd::SoundHandle* sead::SoundHandle::detach()
{
    mHandle.detachSound();
    return &mHandle;
}

void nw::snd::SoundHandle::detachSound()
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (sound) {
        if (sound->mGeneralHandle == this) sound->mGeneralHandle = NULL;
        nw::snd::internal::BasicSound* sound2 = mSound;
        if (sound2->mTempGeneralHandle == this) sound2->mTempGeneralHandle = NULL;
        if (mSound) mSound = NULL;
    }
}

bool sead::SoundHandle::isAttached()
{
    return mHandle.isAttachedSound();
}
