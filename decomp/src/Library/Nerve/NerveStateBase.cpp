#include "Library/Nerve/NerveStateBase.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Enemy/EnemyStateAirDamage.hpp"
#include "Enemy/EnemyStateAirDamageParam.hpp"
#include "Enemy/EnemyStateAirDie.hpp"
#include "Enemy/EnemyStateDownAction.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PukupukuLoopRail.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/ReboundVelocity.hpp"
#include "Library/Nerve/EnemyStateAirDamageNrvFall.hpp"
#include "Library/Nerve/EnemyStateAirDamageNrvFallOnActor.hpp"
#include "Library/Nerve/EnemyStateAirDamageNrvStart.hpp"
#include "Library/Nerve/EnemyStateDownActionNrvDown.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__NrvRailMoveMovement__RailMoveMovementNrvMove.hpp"
#include "MapObj/NoteObj.hpp"
#include "Player/PlayerBoomerangGravity.hpp"
#include "Raw.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void EnemyStateDownAction::appear()
{
    mIsDead = false;
    al::setVelocityZero(mActor);
    const char* actionName = getActionName();
    al::tryStartAction(mActor, actionName);
    al::setNerve((al::LiveActor*)this, &sEnemyStateDownActionNrvDown);
}

void EnemyStateAirDamage::appear()
{
    mIsDead = false;
    al::setVelocityZero(mActor);
    if (isTrampled()) al::addVelocityToGravity(mActor, *mParam->mTrampleStrength);
    const char* startActionName = getStartActionName();
    al::tryStartAction(mActor, startActionName);
    al::setNerve((al::LiveActor*)this, &sEnemyStateAirDamageNrvStart);
}

void EnemyStateAirDamageNrvFall::execute(al::NerveKeeper* a1)
{
    EnemyStateAirDamage* host = (EnemyStateAirDamage*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) {
        const char* fallActionName = host->getFallActionName();
        if (fallActionName) {
            const char* fallActionName7 = host->getFallActionName();
            al::tryStartAction(host->mActor, fallActionName7);
        }
        bool v5 = host->isTrampled();
        if (!v5) al::addVelocityToGravity(host->mActor, *host->mParam->mGravityHit);
    }
    bool v9 = host->isTrampled();
    EnemyStateAirDamageParam* param = host->mParam;
    al::addVelocityToGravity(host->mActor, *(v9 ? param->mGravityTrampled : param->mGravityHit));
    al::scaleVelocity(host->mActor, *host->mParam->mAirResistanceAbyss);
    host->tryLand();
}

// With another nerve if the floor takes message 0x34, by dying if the state is one of dying.
bool EnemyStateAirDamage::tryLand()
{
    EnemyStateAirDamageNrvFallOnActor* enemyStateAirDamageNrvFallOnActor;
    bool v = isFallEnd();
    if (v) {
        al::HitSensor* hitSensor = al::tryGetCollidedGroundSensor(mActor);
        if (hitSensor && al::sendMsg52(hitSensor, al::getHitSensor(mActor, "Body"))) {
            enemyStateAirDamageNrvFallOnActor = &sEnemyStateAirDamageNrvFallOnActor;
        } else {
            EnemyStateAirDamageParam* param = mParam;
            al::reboundVelocityFromCollision(mActor, *param->mReboundRateFloor, *param->mReboundRateWall, 0.0f, *param->mReboundMinSpeed);
            if (isDie()) {
                enemyStateAirDamageNrvFallOnActor = (EnemyStateAirDamageNrvFallOnActor*)&sEnemyStateAirDamageNrvLandDie;
            } else {
                enemyStateAirDamageNrvFallOnActor = (EnemyStateAirDamageNrvFallOnActor*)&sEnemyStateAirDamageNrvLand;
            }
        }
        al::setNerve((al::LiveActor*)this, enemyStateAirDamageNrvFallOnActor);
        v = true;
    }
    return v;
}

void al::NerveStateBase::init()
{

}

void al::NerveStateBase::kill()
{
    mIsDead = true;
}

void al::NerveStateBase::appear()
{
    mIsDead = false;
}

// True once the state has ended.
bool al::NerveStateBase::update()
{
    s32 v3;
    updateNerve();
    if (mIsDead) {
        v3 = 1;
    } else {
        control();
        v3 = 0;
    }
    return v3;
}

void al::NerveStateBase::control()
{

}

bool al::sendMsg52(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x34, sender, receiver);
}

al::NerveStateBase::NerveStateBase()
{
    mIsDead = true;
}

bool EnemyStateAirDamage::isTrampled()
{
    return false;
}

bool EnemyStateAirDamage::isDie()
{
    return false;
}

bool EnemyStateAirDamage::isFallEnd()
{
    bool v;
    if (!al::isCollidedGroundOrWallEdge(mActor)) {
        v = al::isGreaterStep((al::IUseNerve*)this, 0x78);
        if (!v) return v;
    }
    v = true;
    return v;
}

void EnemyStateDownActionNrvDown::execute(al::NerveKeeper* a1)
{
    EnemyStateDownAction* host = (EnemyStateDownAction*)a1->mHost;
    if (!al::isActionEnd(host->mActor)) return;
    host->kill();
}

void al::NrvRailMoveMovement::RailMoveMovementNrvMove::execute(al::NerveKeeper* a1)
{
    al::NerveStateBase* host = (al::NerveStateBase*)a1->mHost;
    if (al::isExistRail((al::LiveActor*)field<s32>(host, 0xC))) {
        s32 v = field<s32>(host, 0x14);
        if (v == 0) {
            al::moveSyncRailLoop((al::LiveActor*)field<s32>(host, 0xC), field<f32>(host, 0x10));
            return;
        }
        if (v == 1) {
            al::moveSyncRailTurn((al::LiveActor*)field<s32>(host, 0xC), field<f32>(host, 0x10));
            return;
        }
        if (v == 2) al::moveSyncRail((al::LiveActor*)field<s32>(host, 0xC), field<f32>(host, 0x10));
    }
}

void EnemyStateAirDamageNrvStart::execute(al::NerveKeeper* a1)
{
    EnemyStateAirDamage* host = (EnemyStateAirDamage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host) && host->isDie() && field<u8>(host->mActor, 0x80) == 0) rp::stopBgm(5);
    if (al::isActionEnd(host->mActor)) al::setNerve((al::LiveActor*)host, &sEnemyStateAirDamageNrvFall);
    if (!host->isTrampled()) return;
    al::addVelocityToGravity(host->mActor, *host->mParam->mGravityTrampled);
    al::scaleVelocity(host->mActor, *host->mParam->mAirResistanceTrampled);
    host->tryLand();
}
