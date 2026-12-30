#include "Library/Nw/SoundHandle.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/Sound3DActor.hpp"
#include "Library/Nw/Sound3DManager.hpp"
#include "Library/Nw/SoundActor.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::SoundActor::finalize()
{
    if (!mIsFinalized) {
        for (s32 i = 0; i < 4; i++) {
            mExternalSoundPlayers[i].finalize(this);
        }
        mIsFinalized = true;
        mIsInitialized = false;
        mSoundArchivePlayer = NULL;
        mPitch = 1.0f;
        mVolume = 1.0f;
        mPan = 0.0f;
    }
}

void nw::snd::SoundHandle::attachSoundAsTempHandle(nw::snd::internal::BasicSound* sound)
{
    mSound = sound;
    if (sound->isAttachedTempGeneralHandle()) mSound->detachTempGeneralHandle();
    mSound->mTempGeneralHandle = this;
}

void nw::snd::Sound3DActor::finalize()
{
    nw::snd::SoundHandle soundHandle;
    s32 isEnd;
    if (!mIsSound3DFinalized) {
        s32 i = 0;
        s32 v = i;
        do {
            s32 v2 = (s32)((u8*)this + i * 16);
            s32 next = field<s32>(v2, 0xC);
            s32 isEmpty = next != v2 + 0xC ? 0 : 1;
            if ((isEmpty ^ 1) != 0) {
                do {
                    s32 node = next;
                    next = field<s32>(next, 0x0);
                    soundHandle.mSound = (nw::snd::internal::BasicSound*)v;
                    soundHandle.attachSoundAsTempHandle((nw::snd::internal::BasicSound*)(node - 0xEC));
                    soundHandle.clearAmbientArgUpdateCallback();
                    soundHandle.detachSound();
                    isEnd = next != v2 + 0xC ? 0 : 1;
                } while ((isEnd ^ 1) != 0);
            }
            i++;
        } while (i < 4);
        nw::snd::SoundActor::finalize();
        mIsSound3DFinalized = true;
        mIsSound3DInitialized = v;
        mManager = (nw::snd::Sound3DManager*)v;
        mArchivePlayer = (nw::snd::SoundArchivePlayer*)v;
    }
}

nw::snd::Sound3DActor::Sound3DActor()
{
    mManager = NULL;
    mArchivePlayer = NULL;
    mUserParam = 0;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsReset = true;
    mIsSound3DInitialized = false;
    mIsSound3DFinalized = true;
}

nw::snd::Sound3DActor::~Sound3DActor()
{
    finalize();
}

void nw::snd::internal::BasicSound::detachTempGeneralHandle()
{
    mTempGeneralHandle->detachSound();
}

bool nw::snd::internal::BasicSound::isAttachedTempGeneralHandle()
{
    s32 tempGeneralHandle = (s32)mTempGeneralHandle;
    if (tempGeneralHandle != 0) tempGeneralHandle = 1;
    return tempGeneralHandle;
}
