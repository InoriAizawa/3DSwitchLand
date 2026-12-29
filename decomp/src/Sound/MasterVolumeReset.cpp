#include "Sound/MasterVolumeReset.hpp"

#include "Library/Scene/Scene.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Sound/SoundSystem.hpp"

void resetMasterVolume()
{
    SoundSystem* soundSystem = getSoundSystem();
    soundSystem->mMasterVolume->reset();
}
