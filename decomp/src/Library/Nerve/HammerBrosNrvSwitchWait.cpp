#include "Library/Nerve/HammerBrosNrvSwitchWait.hpp"

#include "Enemy/HammerBros.hpp"
#include "Enemy/HammerBrosParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/HammerBrosNrvAttack.hpp"
#include "Library/Nerve/HammerBrosNrvMove.hpp"
#include "Library/Nerve/HammerBrosNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void HammerBrosNrvSwitchWait::execute(al::NerveKeeper* a1)
{
    HammerBros* host = (HammerBros*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    al::turnToTarget(host, rp::getPlayerTrans(), 14.0f);
    if (al::isNerve(host, &sHammerBrosNrvSwitchWait) && al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) {
        al::setNerve(host, &sHammerBrosNrvMove);
        return;
    }
    if (!al::isNerve(host, &sHammerBrosNrvWait) || rp::isPlayerStatueOnGround()) return;
    al::setNerve(host, &sHammerBrosNrvAttack);
}
