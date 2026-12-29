#include "Enemy/WalkerStateAttack.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateAttackNrvEnd.hpp"
#include "Library/Nerve/WalkerStateAttackNrvLoop.hpp"
#include "Library/Nerve/WalkerStateAttackNrvStart.hpp"
#include "Library/Nerve/WalkerStateAttackNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "System/StaticInitializersCounterMii.hpp"

void WalkerStateAttack::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sWalkerStateAttackNrvStart);
}

WalkerStateAttack::WalkerStateAttack(al::LiveActor* actor, sead::Vector3f* front, WalkerStateParam* param, WalkerStateAttackParam* attackParam)
{
    mActor = actor;
    mFront = front;
    mParam = param;
    mAttackParam = attackParam;
    initNerve(&sWalkerStateAttackNrvStart, 0);
    if (!mAttackParam) mAttackParam = &sWalkerStateAttackParamDefault;
}

void WalkerStateAttackNrvEnd::execute(al::NerveKeeper* a1)
{
    WalkerStateAttack* host = (WalkerStateAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "AttackEnd");
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isActionEnd(host->mActor)) return;
    al::setNerve((al::LiveActor*)host, &sWalkerStateAttackNrvWait);
}

void WalkerStateAttackNrvLoop::execute(al::NerveKeeper* a1)
{
    WalkerStateAttack* host = (WalkerStateAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "AttackLoop");
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isOnGround(host->mActor, 0)) return;
    al::setNerve((al::LiveActor*)host, &sWalkerStateAttackNrvEnd);
}

void WalkerStateAttackNrvWait::execute(al::NerveKeeper* a1)
{
    WalkerStateAttack* host = (WalkerStateAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        const char* p = host->mAttackParam->mEndActionName.cstr();
        al::tryStartAction(host->mActor, p);
    }
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, host->mAttackParam->mEndStep)) return;
    host->kill();
}

void WalkerStateAttackNrvStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    WalkerStateAttack* host = (WalkerStateAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mActor, "AttackStart");
        sead::Vector3f* front = host->mFront;
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        vector.setSub(*vector3f, al::getTrans(host->mActor));
        *front = vector;
        sead::Vector3f* front2 = host->mFront;
        al::verticalizeVec(front2, al::getGravity(host->mActor), *front2);
        host->mFront->normalize();
    }
    if (al::isStep((al::IUseNerve*)host, 4)) al::setVelocityJump(host->mActor, host->mAttackParam->mJumpPower);
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isActionEnd(host->mActor)) return;
    al::setNerve((al::LiveActor*)host, &sWalkerStateAttackNrvLoop);
}
