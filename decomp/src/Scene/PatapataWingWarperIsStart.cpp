#include "Scene/PatapataWingWarperIsStart.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Player/PatapataWingWarperWarp.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

bool rp::isPatapataWingWarpStart()
{
    s32 v4;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_PatapataWingWarper);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x8);
    al::ISceneObj* iSceneObj2 = iSceneObj;
    if (al::isNerve((al::LiveActor*)iSceneObj, &sPatapataWingWarperNrvWarp) && al::isFirstStep((al::IUseNerve*)iSceneObj2)) {
        v4 = 1;
    } else {
        v4 = 0;
    }
    return v4;
}
