#include "Library/Sound/SeUpdaterHoldNoPause.hpp"

#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SoundHandle.hpp"
#include "Types.hpp"

void al::SeUpdaterHoldNoPause::updateBySound(al::Se* se)
{
    s32 newHoldFrames;
    s32 holdFrames = se->mHoldFrames;
    if (holdFrames != cSeHoldForever) {
        if (holdFrames > 0) {
            newHoldFrames = holdFrames - 1;
        } else {
            if (holdFrames != 0) return;
            sead::SoundHandle* soundHandle = se->mSoundHandle;
            soundHandle->stop(0);
            newHoldFrames = -1;
        }
        se->mHoldFrames = newHoldFrames;
    }
}

void al::SeUpdaterHoldNoPause::vf00()
{

}

void al::SeUpdaterHoldNoPause::update(al::Se* se)
{

}

bool al::BgmLinePlayer::isPrepared()
{
    s32 isReady;
    nw::snd::internal::BasicSound* sound = mSoundHandle->mSound;
    if (sound && sound->isPrepared()) {
        isReady = 1;
    } else {
        isReady = 0;
    }
    return isReady;
}
