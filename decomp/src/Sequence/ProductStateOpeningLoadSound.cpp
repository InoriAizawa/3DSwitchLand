#include "Sequence/ProductStateOpeningLoadSound.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SoundResourceLoader.hpp"
#include "Sequence/ProductStateOpening.hpp"
#include "Sound/SoundSystem.hpp"

void ProductStateOpening::loadSound()
{
    al::SoundResourceLoader* soundResourceLoader = getSoundResourceLoader();
    soundResourceLoader->loadItem(0x100005C, -1);
}

al::SoundResourceLoader* getSoundResourceLoader()
{
    SoundSystem* soundSystem = getSoundSystem();
    return soundSystem->mResourceLoader;
}

void C_003AE5AC::execute(al::NerveKeeper* a1)
{

}
