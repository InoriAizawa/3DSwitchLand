#include "Enemy/EnemyStateJumpOut.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/EnemyStateJumpOutNrvEnd.hpp"
#include "Library/Nerve/EnemyStateJumpOutNrvLoop.hpp"
#include "Library/Nerve/EnemyStateJumpOutNrvStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/NoteObj.hpp"
#include "Types.hpp"

void EnemyStateJumpOut::appear()
{
    al::setNerve((al::LiveActor*)this, &sEnemyStateJumpOutNrvStart);
    mIsDead = false;
}

EnemyStateJumpOut::EnemyStateJumpOut(al::LiveActor* actor, f32 gravityAccel)
{
    mActor = actor;
    mGravityAccel = gravityAccel;
    initNerve(&sEnemyStateJumpOutNrvStart, 0);
}

void EnemyStateJumpOutNrvEnd::execute(al::NerveKeeper* a1)
{
    EnemyStateJumpOut* host = (EnemyStateJumpOut*)a1->mHost;
    if (!rp::killByDeathAreaOrFloorCode(host->mActor)) {
        al::addVelocityToGravity(host->mActor, host->mGravityAccel);
        if (al::isActionEnd(host->mActor)) {
            al::validateClipping(host->mActor);
            host->kill();
        }
    }
}

void EnemyStateJumpOutNrvLoop::execute(al::NerveKeeper* a1)
{
    EnemyStateJumpOut* host = (EnemyStateJumpOut*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "AppearLoop");
    if (!rp::killByDeathAreaOrFloorCode(host->mActor)) {
        al::addVelocityToGravity(host->mActor, host->mGravityAccel);
        if (al::isOnGround(host->mActor, 0) || al::isGreaterStep((al::IUseNerve*)host, 0x96)) {
            al::tryStartAction(host->mActor, "AppearEnd");
            al::scaleVelocity(host->mActor, 0.3f);
            al::setNerve((al::LiveActor*)host, &sEnemyStateJumpOutNrvEnd);
        }
    }
}

void EnemyStateJumpOutNrvStart::execute(al::NerveKeeper* a1)
{
    EnemyStateJumpOut* host = (EnemyStateJumpOut*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "AppearStart");
    if (!rp::killByDeathAreaOrFloorCode(host->mActor)) {
        al::addVelocityToGravity(host->mActor, host->mGravityAccel);
        if (al::isActionEnd(host->mActor)) al::setNerve((al::LiveActor*)host, &sEnemyStateJumpOutNrvLoop);
    }
}
