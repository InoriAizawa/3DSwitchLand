#include "Library/Audio/BgmHurryUpEnd.hpp"

#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Scene/SceneUpdate.hpp"

void al::endHurryUpBgm()
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->endHurryUp();
}
