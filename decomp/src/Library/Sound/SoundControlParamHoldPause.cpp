#include "Library/Sound/SoundControlParamHoldPause.hpp"

#include "Types.hpp"

bool al::SoundControlParam::holdPause()
{
    s32 v;
    mPauseHoldFrames = 2;
    if (mIsPause == 1) {
        v = 0;
    } else {
        v = 1;
        mIsPause = true;
    }
    return v;
}
