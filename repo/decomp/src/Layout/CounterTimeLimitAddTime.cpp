#include "Layout/CounterTimeLimitAddTime.hpp"

#include "Layout/CounterTimeLimit.hpp"
#include "Library/Audio/BgmHurryUpEnd.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterTimeLimitNrvTimeUp.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionAddTime.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void rp::addStageTime(s32 time)
{
    bool v = al::isExistSceneObj(cSceneObjId_CounterTimeLimit);
    if (!v) return;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterTimeLimit);
    al::LiveActor* counter = iSceneObj ? (al::LiveActor*)((u8*)iSceneObj + -0x30) : (al::LiveActor*)iSceneObj;
    bool v4 = al::isNerve(counter, &sCounterTimeLimitNrvTimeUp);
    if (!v4) {
        rp::addStageTimeLeft(time);
        al::startPaneGroupAnim((al::LayoutActor*)counter, "TimeLimit", "Signal", 0);
        s32 timeLeft = rp::getStageTimeLeft();
        if (timeLeft > 0x898) {
            al::startPaneGroupAnim((al::LayoutActor*)counter, "Color", "ColorWhite", 0);
            al::endHurryUpBgm();
        }
    }
    ((CounterTimeLimit*)counter)->updateTimeText();
}
