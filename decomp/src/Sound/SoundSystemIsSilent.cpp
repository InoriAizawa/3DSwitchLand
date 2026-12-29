#include "Sound/SoundSystemIsSilent.hpp"

#include "Library/Scene/Scene.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Sound/SoundSystem.hpp"

bool rp::isSilentMasterVolume()
{
    if (rp::isExistSoundSystem()) {
        SoundSystem* soundSystem = getSoundSystem();
        if (soundSystem->mIsInitialized && soundSystem) return soundSystem->mMasterVolume->isSilent(1);
    }
    return true;
}
