#include "Library/Nerve/BoomerangBrosNrvSwitchWait.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BoomerangBrosNrvAttack.hpp"
#include "Library/Nerve/BoomerangBrosNrvStatueWait.hpp"
#include "Library/Nerve/BoomerangBrosNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"

void BoomerangBrosNrvSwitchWait::execute(al::NerveKeeper* a1)
{
    BoomerangBros* host = (BoomerangBros*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    al::turnToTarget(host, rp::getPlayerTrans(), 14.0f);
    if (al::isNerve(host, &sBoomerangBrosNrvSwitchWait) && al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) {
        al::setNerve(host, &sBoomerangBrosNrvWait);
        return;
    }
    if (!al::isNerve(host, &sBoomerangBrosNrvStatueWait) || rp::isPlayerStatueOnGround()) return;
    al::setNerve(host, &sBoomerangBrosNrvAttack);
}
