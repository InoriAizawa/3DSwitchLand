#include "Library/Audio/BgmSituationStart.hpp"

#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void al::startSituationBgm(const char* name, s32 step)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    al::BgmDirector* bgmDirector = sceneAudio->mBgmDirector;
    if (!bgmDirector->isEnableStart()) return;
    bgmDirector->mLineDirector->startMiniGameLine(name, step);
}
