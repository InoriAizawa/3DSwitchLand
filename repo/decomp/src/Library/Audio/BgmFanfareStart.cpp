#include "Library/Audio/BgmFanfareStart.hpp"

#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"

void al::startFanfareBgm(const char* name)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->startFanfare(name);
}

void al::BgmDirector::startFanfare(const char* name)
{
    if (!isEnableStart()) return;
    mLineDirector->startFanfareLine(name);
}
