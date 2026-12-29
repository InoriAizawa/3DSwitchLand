#include "Library/Audio/BgmPlayer.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPause.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/SeDirectorGet.hpp"
#include "Library/Sound/SoundDirector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern f32 data_003E2AEC;

al::BgmPlayer::BgmPlayer()
{

}

void al::BgmPlayer::update()
{
    al::BgmPlayerBase::update();
}

void al::BgmPlayerBase::update()
{
    mLinePlayer->update();
    if (mLinePlayer->isPlaying()) mLinePlayer->setVolumeRate(0, mVolumeRate * data_003E2AEC);
    s32 v5 = func_001DE0AC(0);
    if (v5 != 0) v5 = 1;
    unk10 = v5;
    mVolumeRate = getBgmVolumeRate(v5);
}

void pauseBgm(s32 fadeFrames)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->pause(fadeFrames);
    SoundSystem* soundSystem = getSoundSystem();
    soundSystem->mBgmPlayer->pause(fadeFrames);
}

void al::BgmPlayerBase::pause(s32 fadeFrames)
{
    mLinePlayer->pause(fadeFrames);
    mIsPaused = true;
}

al::BgmPlayerBase::BgmPlayerBase()
{
    mIsPaused = false;
    mLinePlayer = NULL;
    mVolumeRate = 1.0f;
    unk10 = 0;
    mPlayParamList = NULL;
    mIsMute = false;
    al::BgmPlayParamList* p = new al::BgmPlayParamList();
    mPlayParamList = p;
    (p)->init();
    al::BgmLinePlayer* p2 = new al::BgmLinePlayer();
    mLinePlayer = p2;
    field<s32>(p2, 0x30) = (s32)mPlayParamList;
}

void al::BgmDirector::pause(s32 fadeFrames)
{
    al::setNerve((al::LiveActor*)this, &sBgmDirectorNrvPause);
    mLineDirector->pause(fadeFrames);
    mIsPaused = true;
}

s32 func_001DE0AC(s32 a0)
{
    al::SoundDirector* soundDirector = al::getSoundDirector();
    s32 v2 = soundDirector->mPlayingBitFlag & lsl(1, a0);
    if (v2 != 0) v2 = 1;
    return v2;
}
