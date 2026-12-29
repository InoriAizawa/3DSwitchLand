#include "Library/Nw/SoundActor.hpp"
#include "Types.hpp"

nw::snd::SoundActor::SoundActor()
{
    mSoundArchivePlayer = NULL;
    mVolume = 1.0f;
    mPitch = 1.0f;
    mPan = 0.0f;
    mIsInitialized = false;
    mIsFinalized = true;
}

nw::snd::SoundActor::~SoundActor()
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
