#include "Sound/BgmStartByName.hpp"

#include "Library/Audio/BgmDirector.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"

void rp::startBgm(const char* name)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->startBgm(name);
}
