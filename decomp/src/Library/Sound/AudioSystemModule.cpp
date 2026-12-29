#include "Library/Sound/AudioSystemModule.hpp"

#include "Library/Sound/AudioSystem.hpp"
#include "Raw.hpp"
#include "Sound/AudioModule.hpp"

void* al::AudioSystem::getModule(AudioModule* kind)
{
    AudioModule module = *kind;
    return mModules[safeIndex(module, 3)];
}
