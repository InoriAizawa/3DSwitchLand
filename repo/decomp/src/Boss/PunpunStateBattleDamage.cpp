#include "Boss/PunpunStateBattleDamage.hpp"

#include "Boss/PunpunStateBattle.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::setPatapataWingWarpBgm(const char* bgmName)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_PatapataWingWarper);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x8);
    field<s32>(iSceneObj, 0x2C) = (s32)bgmName;
}

void PunpunStateBattle::updateDamage(al::Nerve* nextNerve)
{
    if (al::isFirstStep((al::IUseNerve*)this)) mFireBallHitCount = 0;
    al::updateNerveStateAndNextNerve((al::IUseNerve*)this, nextNerve);
}

bool al::updateNerveStateAndNextNerve(al::IUseNerve* user, al::Nerve* nextNerve)
{
    if (!user->getNerveKeeper()->mStateCtrl->updateCurrentState()) return false;
    al::setNerve((al::LiveActor*)user, nextNerve);
    return true;
}
