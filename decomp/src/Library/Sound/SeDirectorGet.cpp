#include "Library/Sound/SeDirectorGet.hpp"

#include "Library/Scene/Scene.hpp"
#include "Library/Sound/AudioSystemUtil.hpp"
#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SoundDirector.hpp"
#include "Sound/AudioModule.hpp"
#include "Sound/SoundSystem.hpp"

al::SeDirector* al::getSeDirector()
{
    SoundSystem* soundSystem = getSoundSystem();
    return soundSystem->mSeDirector;
}

al::SoundDirector* al::getSoundDirector()
{
    AudioModule b8;
    SoundSystem* soundSystem = al::getModuleAudioSystem();
    b8 = cAudioModule_SoundDirector;
    return (al::SoundDirector*)soundSystem->getModule(&b8);
}
