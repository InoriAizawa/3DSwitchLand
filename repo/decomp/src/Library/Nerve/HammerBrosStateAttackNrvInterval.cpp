#include "Library/Nerve/HammerBrosStateAttackNrvInterval.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/HammerBrosStateAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvAfterAttack.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvAttack2nd.hpp"
#include "Library/Nerve/HammerBrosStateAttackParam.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"

void HammerBrosStateAttack::exeWait()
{
    if (al::isFirstStep((al::IUseNerve*)this)) al::tryStartAction(mActor, "Wait");
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    al::turnToTarget(mActor, *playerPos, *mParam->mTurnSpeed);
    if (!al::isNerve((al::LiveActor*)this, &sHammerBrosStateAttackNrvInterval)) {
        if (al::isNerve((al::LiveActor*)this, &sHammerBrosStateAttackNrvAfterAttack) && al::isGreaterEqualStep((al::IUseNerve*)this, *mParam->mAttackEndStep)) kill();
    } else if (al::isGreaterEqualStep((al::IUseNerve*)this, *mParam->mAttackInterval)) {
        al::setNerve((al::LiveActor*)this, &sHammerBrosStateAttackNrvAttack2nd);
    }
}

void HammerBrosStateAttackNrvInterval::execute(al::NerveKeeper* a1)
{
    ((HammerBrosStateAttack*)a1->mHost)->exeWait();
}
