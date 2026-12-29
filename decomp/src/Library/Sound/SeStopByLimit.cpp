#include "Library/Sound/SeStopByLimit.hpp"

#include "Library/Sound/Se.hpp"
#include "Library/Sound/SoundHandle.hpp"

// For the limiters: too many of its kind play already.
void al::Se::stopByLimit()
{
    if (!isHold()) {
        reset();
        return;
    }
    sead::SoundHandle* soundHandle = mSoundHandle;
    soundHandle->stop(0);
    mIsStoppedByLimit = true;
}
