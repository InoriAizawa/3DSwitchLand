#include "Library/Nerve/BoomerangBrosStateAttackNrvAttackWait.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BoomerangBrosStateAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BoomerangBrosStateAttackNrvAttack2nd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void BoomerangBrosStateAttackNrvAttackWait::execute(al::NerveKeeper* a1)
{
    BoomerangBrosStateAttack* host = (BoomerangBrosStateAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "AttackEnd");
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    al::turnToTarget(host->mActor, *playerPos, *host->mParam->mTurnSpeed);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, *host->mParam->mAttackInterval)) return;
    al::setNerve((al::LiveActor*)host, &sBoomerangBrosStateAttackNrvAttack2nd);
}
