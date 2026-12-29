#include "Library/Sound/SePauseFade.hpp"

#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Types.hpp"

void al::SoundVolumeControl::setPauseFadeFrames(s32 fadeFrames)
{
    al::SoundControlParam* param = getParam();
    if (param->mPauseFadeFrames == fadeFrames) return;
    param->mPauseFadeFrames = fadeFrames;
    setChanged();
}
