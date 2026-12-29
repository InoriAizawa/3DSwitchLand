#include "Sound/BgmResume.hpp"

#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Scene/Scene.hpp"
#include "Sound/SoundSystem.hpp"

void resumeBgm()
{
    SoundSystem* soundSystem = getSoundSystem();
    soundSystem->mBgmPlayer->resume(0);
}
