#include "Library/Audio/BgmDirectorPause.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Audio/BgmStagePause.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPause.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPlay.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void al::pauseBeatStageBgm()
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    al::BgmDirector* bgmDirector = sceneAudio->mBgmDirector;
    if (!bgmDirector->mIsBeatStage) return;
    al::setNerve((al::LiveActor*)bgmDirector, &sBgmDirectorNrvPause);
    bgmDirector->mLineDirector->pause(0);
    bgmDirector->mIsPaused = true;
}

void al::BgmDirector::resume(s32 fadeFrames)
{
    al::setNerve((al::LiveActor*)this, &sBgmDirectorNrvPlay);
    mLineDirector->resume(fadeFrames);
    mIsPaused = false;
}

void al::SceneAudio::update_001D58E0()
{
    mBgmDirector->mLineDirector->updateBeat();
}
