#include "Library/Sound/AudioSystemUtil.hpp"

#include "Library/Scene/Scene.hpp"
#include "Sound/SoundSystem.hpp"

SoundSystem* al::getModuleAudioSystem()
{
    return al::getAudioSystem();
}

SoundSystem* al::getAudioSystem()
{
    return getSoundSystem();
}
