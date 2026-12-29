#include "Library/Sound/SeVolumeControlAdd.hpp"

#include "Library/Sound/Se.hpp"
#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Types.hpp"

void al::Se::addVolumeControl(al::SoundVolumeControl* control)
{
    getVolumeControl()->addParent(control);
}

// Muffles the sound: 0 leaves it as it is, below 0 cuts more and more of the high notes.
void al::SoundVolumeControl::setLpfFreq(f32 freq)
{
    al::SoundControlParam* param = getParam();
    if (param->mLpfFreq == freq) return;
    param->mLpfFreq = freq;
    setChanged();
}
