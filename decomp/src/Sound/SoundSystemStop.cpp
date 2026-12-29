#include "Sound/SoundSystemStop.hpp"

#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Sound/SoundSystem.hpp"

void rp::finalizeSoundSystem()
{
    if (rp::isExistSoundSystem()) {
        SoundSystem* soundSystem = getSoundSystem();
        if (soundSystem->mIsInitialized && soundSystem) soundSystem->finalize();
    }
}

void rp::stopAllSound()
{
    if (rp::isExistSoundSystem()) {
        SoundSystem* soundSystem = getSoundSystem();
        if (soundSystem->mIsInitialized && soundSystem) soundSystem->stopAll(0);
    }
}
