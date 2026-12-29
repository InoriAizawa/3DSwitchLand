#include "Library/Sound/SePauseHold.hpp"

#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Types.hpp"

void al::SoundVolumeControl::setResumeFadeFrames(s32 fadeFrames)
{
    al::SoundControlParam* param = getParam();
    if (param->mResumeFadeFrames == fadeFrames) return;
    param->mResumeFadeFrames = fadeFrames;
    setChanged();
}

void al::SeDirector::holdPause(s32 pauseFadeFrames, s32 resumeFadeFrames)
{
    mPauseVolumeControl->setPauseFadeFrames(pauseFadeFrames);
    mPauseVolumeControl->setResumeFadeFrames(resumeFadeFrames);
    mPauseVolumeControl->holdPause();
}

// The sounds stay paused for two frames, so it has to be called in every frame.
void al::SoundVolumeControl::holdPause()
{
    if (!getParam()->holdPause()) return;
    setChanged();
}

al::SoundVolumeControlLink::SoundVolumeControlLink()
{
    mControl = NULL;
    mChangeCount = 0;
}
