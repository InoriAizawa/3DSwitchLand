#include "Sound/TimerSe.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/TimerSePlayer.hpp"
#include "Sound/TimerSeState.hpp"
#include "Types.hpp"

void rp::holdTimerSe(bool isFast)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_TimerSePlayer);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x4);
    if (field<s32>(iSceneObj, 0xC) != 2) {
        field<s32>(iSceneObj, 0xC) = isFast ? 2 : 1;
        if (!isFast) {
            al::holdSeByName((al::IUseAudioKeeper*)iSceneObj, "SeSyLvTimerNormal", 2);
            return;
        }
    }
    al::holdSeByName((al::IUseAudioKeeper*)iSceneObj, "SeSyLvTimerFast", 2);
}

void rp::startTimeUpSe()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_TimerSePlayer);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x4);
    ((TimerSePlayer*)(void*)iSceneObj)->startTimeUp();
}

void TimerSePlayer::startTimeUp()
{
    mState = cTimerSeState_None;
    al::startSeByName(this, "SeSyTimerTimeUp");
}
