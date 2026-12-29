#include "Library/Audio/BgmStagePause.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPlay.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void al::pauseStageBgm(s32 fadeFrames)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->pauseStageLine(fadeFrames);
}

void al::resumeBeatStageBgm()
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    al::BgmDirector* bgmDirector = sceneAudio->mBgmDirector;
    if (!bgmDirector->mIsBeatStage) return;
    al::setNerve((al::LiveActor*)bgmDirector, &sBgmDirectorNrvPlay);
    bgmDirector->mLineDirector->resume(0xA);
    bgmDirector->mIsPaused = false;
}
