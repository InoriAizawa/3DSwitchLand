#include "Enemy/WooGan.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnFrontToDirH.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WooGanNrvAppear.hpp"
#include "Library/Nerve/WooGanNrvDie.hpp"
#include "Library/Nerve/WooGanNrvDive.hpp"
#include "Library/Nerve/WooGanNrvMove.hpp"
#include "Library/Nerve/WooGanNrvMoveSign.hpp"
#include "Library/Nerve/WooGanNrvSurfaced.hpp"
#include "Library/Nerve/WooGanNrvWait.hpp"
#include "Library/Nerve/WooGanSandNrvBlowDown.hpp"
#include "Library/Nerve/WooGanSandNrvDeath.hpp"
#include "Library/Nerve/WooGanSandNrvHide.hpp"
#include "Library/Nerve/WooGanSandNrvPressDown.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Rail/RailRiderIsReachedGoal.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

void WooGanSand::onSwitchOn()
{
    mIsSwitchOff = false;
    if (al::isNerve(this, &sWooGanSandNrvPressDown) || al::isNerve(this, &sWooGanSandNrvBlowDown) || al::isNerve(this, &sWooGanSandNrvDeath) || !mFlags.mIsDead) return;
    makeActorAppeared();
    al::setNerve(this, &sWooGanSandNrvHide);
    al::hideModelIfShow(this);
}

void WooGanSand::onSwitchOff()
{
    mIsSwitchOff = true;
}

bool WooGan::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v2;
    if (al::isNerve(this, &sWooGanNrvDie)) {
        v2 = false;
    } else {
        v2 = al::isSensorEnemyBody(self);
        if (v2) {
            if (!al::isMsgKickKouraBreak(msg)) {
                v2 = al::isMsgPlayerFireBallAttack(msg);
                if (!v2) return v2;
            }
            rp::startHitReactionAttackerByMsg(msg, self, other);
            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
            v2 = true;
        }
    }
    return v2;
}

void WooGan::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sWooGanNrvDie) || !al::isSensorEnemyAttack(self)) return;
    if (!rp::isPlayerInvincible()) al::sendMsg41(other, self);
    if (!al::isSensorPlayer(other)) al::sendMsg50(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void WooGan::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::tryGetArg0(&mMoveSpeed, info);
    al::tryGetArg1(&mWaitTime, info);
    if (al::tryGetArg2(&mIsDiveAtRailGoal, info)) mIsDiveAtRailGoal = false;
    al::initNerve(this, &sWooGanNrvMove, 0);
    al::setSyncRailToNearestPos(this);
    al::initRailClippingInfo(&mClippingCenter, this, 100.0f, 100.0f);
    makeActorAppeared();
    mRailSection = al::getRailSectionIndex(this);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    if (!al::trySyncStageSwitchAppear(this)) return;
    makeActorDead();
}

void WooGan::appear()
{
    makeActorAppeared();
    al::setNerve(this, &sWooGanNrvAppear);
}

void WooGanNrvMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f moveDir;
    f32 x9;
    f32 z;
    s32 currentSection;
    WooGan* host = (WooGan*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Move");
    if (!al::isLoopRail(host)) {
        sead::Vector3f* vector3f = &al::getRailDir(host);
        x9 = -vector3f->x;
        z = -vector3f->z;
    } else {
        sead::Vector3f* vector3f2 = &al::getRailDir(host);
        x9 = vector3f2->x;
        z = vector3f2->z;
    }
    moveDir.x = x9;
    moveDir.y = 0.0f;
    moveDir.z = z;
    al::normalizeOrZero(&moveDir);
    sead::Vector3f* vector3f3 = &al::getFront(host);
    f32 frontDot = vector3f3->x * moveDir.x + vector3f3->y * moveDir.y + vector3f3->z * moveDir.z;
    if (frontDot > cosF(0.2617994f)) {
        f32 moveSpeed = host->mMoveSpeed;
        if (!host->mIsDiveAtRailGoal) {
            al::moveSyncRailTurn(host, moveSpeed);
        } else {
            al::moveSyncRail(host, moveSpeed);
            if (host->mIsDiveAtRailGoal && al::isRailReachedGoal(host)) {
                al::setNerve(host, &sWooGanNrvDive);
                return;
            }
        }
    }
    al::turnFrontToDirDegreeH(host, al::getFrontPtr(host), moveDir, 4.0f);
    if (al::isRailReachedGoal(host)) {
        currentSection = -1;
    } else {
        currentSection = al::getRailSectionIndex(host);
    }
    s32 railSection = host->mRailSection;
    if (railSection != currentSection) {
        if (!host->mIsDiveAtRailGoal) {
            if (railSection < 0) goto L67;
        } else if (railSection < 0 || currentSection < 0) {
            goto L67;
        }
        al::setNerve(host, &sWooGanNrvWait);
    L67:;
        host->mRailSection = currentSection;
    }
}

WooGan::WooGan(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mMoveSpeed = 10.0f;
    mWaitTime = 0x1E;
    mIsDiveAtRailGoal = true;
    mRailSection = 0;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    unk7C = 0;
    mClippingCenter.x = x5;
    mClippingCenter.y = y;
    mClippingCenter.z = z;
}

void WooGanNrvDie::execute(al::NerveKeeper* a1)
{
    WooGan* host = (WooGan*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Die");
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void WooGanNrvDive::execute(al::NerveKeeper* a1)
{
    WooGan* host = (WooGan*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Dive");
    if (!al::isActionEnd(host)) return;
    al::setSyncRailToStart(host);
    al::setNerve(host, &sWooGanNrvSurfaced);
}

void WooGanNrvWait::execute(al::NerveKeeper* a1)
{
    WooGan* host = (WooGan*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, host->mWaitTime)) return;
    al::setNerve(host, &sWooGanNrvMove);
}

void WooGanNrvAppear::execute(al::NerveKeeper* a1)
{
    WooGan* host = (WooGan*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Appear");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sWooGanNrvMoveSign);
}

void WooGanNrvMoveSign::execute(al::NerveKeeper* a1)
{
    WooGan* host = (WooGan*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "MoveSign");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sWooGanNrvMove);
}

void WooGanNrvSurfaced::execute(al::NerveKeeper* a1)
{
    sead::Vector3f moveDir;
    f32 x5;
    f32 z;
    WooGan* host = (WooGan*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!al::isLoopRail(host)) {
            sead::Vector3f* vector3f = &al::getRailDir(host);
            x5 = -vector3f->x;
            z = -vector3f->z;
        } else {
            sead::Vector3f* vector3f2 = &al::getRailDir(host);
            x5 = vector3f2->x;
            z = vector3f2->z;
        }
        moveDir.x = x5;
        moveDir.y = 0.0f;
        moveDir.z = z;
        al::normalizeOrZero(&moveDir);
        al::turnFrontToDirDegreeH(host, al::getFrontPtr(host), moveDir, 4.0f);
        al::tryStartAction(host, "Surfaced");
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sWooGanNrvMove);
}
