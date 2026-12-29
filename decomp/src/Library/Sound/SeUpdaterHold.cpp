#include "Library/Sound/SeUpdaterHold.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SoundHandle.hpp"
#include "Types.hpp"

void al::SeUpdaterHold::updateBySound(al::Se* se)
{
    if (se->isHold()) {
        bool isOwnerStopped = se->mIsOwnerStopped;
        se->mIsOwnerStopped = true;
        se->mIsPauseByOwner = isOwnerStopped;
    }
}

void al::SeUpdaterHold::vf00()
{

}

void al::SeUpdaterHold::update(al::Se* se)
{
    s32 newHoldFrames;
    s32 holdFrames = se->mHoldFrames;
    if (holdFrames != cSeHoldForever) {
        if (holdFrames > 0) {
            newHoldFrames = holdFrames - 1;
        } else {
            if (holdFrames != 0) goto L12;
            sead::SoundHandle* soundHandle = se->mSoundHandle;
            soundHandle->stop(0);
            newHoldFrames = -1;
        }
        se->mHoldFrames = newHoldFrames;
    }
L12:;
    se->mIsOwnerStopped = false;
}
