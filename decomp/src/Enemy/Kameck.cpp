#include "Enemy/Kameck.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/MagicBall.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KameckNrvAppear.hpp"
#include "Library/Nerve/KameckNrvAttack.hpp"
#include "Library/Nerve/KameckNrvAttackStart.hpp"
#include "Library/Nerve/KameckNrvBlowDown.hpp"
#include "Library/Nerve/KameckNrvHide.hpp"
#include "Library/Nerve/KameckNrvHipDropDown.hpp"
#include "Library/Nerve/KameckNrvHit.hpp"
#include "Library/Nerve/KameckNrvMove.hpp"
#include "Library/Nerve/KameckNrvPressDown.hpp"
#include "Library/Nerve/KameckNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Rail/RailPoint.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::RailRider* al::reverseRail(al::LiveActor* actor)
{
    al::RailRider* railRider = actor->mRailKeeper->mRailRider;
    railRider->reverse();
    return railRider;
}

// Tells whether the actor goes toward the rail's end, not whether the rail is a loop.
bool al::isLoopRail(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRailRider->mIsGoingToEnd;
}

bool Kameck::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    KameckNrvPressDown* trampleNerve;
    s32 isReceived;
    if (!mFlags.mIsDead && !al::isNerve(this, &sKameckNrvPressDown) && !al::isNerve(this, &sKameckNrvHipDropDown) && !al::isNerve(this, &sKameckNrvBlowDown) && !al::isNerve(this, &sKameckNrvMove) && (!al::isNerve(this, &sKameckNrvAppear) || !al::isLessStep(this, 5)) && al::isSensorName(self, "Body")) {
        if (!rp::isMsgPlayerHipDropAll(msg)) {
            trampleNerve = &sKameckNrvPressDown;
        } else {
            trampleNerve = (KameckNrvPressDown*)&sKameckNrvHipDropDown;
        }
        if (rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, trampleNerve)) {
            isReceived = 1;
        } else {
            if (!rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sKameckNrvBlowDown)) return false;
            al::onCollide(this);
            isReceived = 1;
        }
        return isReceived;
    }
    return false;
}

void Kameck::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sKameckNrvPressDown) && !al::isNerve(this, &sKameckNrvHipDropDown) && !al::isNerve(this, &sKameckNrvBlowDown) && !al::isNerve(this, &sKameckNrvMove) && al::isSensorName(self, "Attack") && (!al::isNerve(this, &sKameckNrvAppear) || !al::isLessEqualStep(this, 5))) {
        al::sendMsg41(other, self);
        if (al::isSensorPlayer(other) && rp::sendMsgEnemyAttackUnlessTrampled(other, self) && !al::isNerve(this, &sKameckNrvHit)) al::setNerve(this, &sKameckNrvHit);
    }
}

void Kameck::nextRailPoint(sead::Vector3f* pos)
{
    sead::Vector3f offset;
    bool isClosed = al::isClosedRail(this);
    if (!isClosed) {
        bool isGoingToEnd = al::isLoopRail(this);
        s32 railPointIndex = mRailPointIndex;
        s32 nextIndex = isGoingToEnd ? railPointIndex + 1 : railPointIndex - 1;
        mRailPointIndex = nextIndex;
        if (nextIndex > 0) {
            s32 pointNum = al::getRailPointNum(this);
            if (pointNum - 1 > mRailPointIndex) goto L21;
        }
        al::reverseRail(this);
    } else {
        s32 closedPointNum = al::getRailPointNum(this);
        mRailPointIndex = (mRailPointIndex + 1) % closedPointNum;
    }
L21:;
    al::calcRailPointPos(pos, this, mRailPointIndex);
    offset.setSub(al::getTrans(this), *pos);
    mMoveOffset = offset;
}

void Kameck::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    for (s32 i = 0; mMagicBalls.mPtrNumMax > i; i++) {
        void* magicBall_ = operator new(0x60);
        void* newMagicBall = magicBall_;
        if (newMagicBall) {
            new (newMagicBall) MagicBall("MagicBall");
            magicBall_ = newMagicBall;
        }
        void* addedMagicBall = magicBall_;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)magicBall_, info);
        mMagicBalls.pushBack((MagicBall*)addedMagicBall);
    }
    al::initNerve(this, &sKameckNrvAppear, 2);
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, &sKameckBlowDownParam, NULL, false);
    mStateBlowDown = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sKameckNrvBlowDown, "state:BlowDown");
    EnemyStatePressDown* hipDropDownState = new EnemyStatePressDown(this, &sKameckHipDropDownParam, NULL);
    mStateHipDropDown = hipDropDownState;
    al::initNerveState(this, (al::NerveStateBase*)hipDropDownState, &sKameckNrvHipDropDown, "state:HipDropDown");
    al::setSyncRailToStart(this);
    nextRailPoint(&mRailPointPos);
    rp::initItemCoin(this, info, 1);
    al::offCollide(this);
    al::initRailClippingInfo(&mClippingTrans, this, 100.0f, 100.0f);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    if (!al::trySyncStageSwitchAppear(this)) return;
    makeActorDead();
}

void Kameck::appear()
{
    makeActorAppeared();
    al::setNerve(this, &sKameckNrvAppear);
}

void Kameck::control()
{
    if (mFlags.mIsDead || al::isNerve(this, &sKameckNrvPressDown) || al::isNerve(this, &sKameckNrvHipDropDown) || al::isNerve(this, &sKameckNrvBlowDown)) return;
    rp::killByDeathAreaOrFloorCode(this);
}

void KameckNrvAttack::execute(al::NerveKeeper* a1)
{
    ((Kameck*)a1->mHost)->exeAttack();
}

Kameck::Kameck(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMagicBalls.mPtrNum = 0;
    mMagicBalls.mPtrNumMax = 0;
    mMagicBalls.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mMagicBalls)->setBuffer(5, (u8*)this + 0x6C);
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mRailPointPos.x = sead::Vector3f::zero.x;
    mRailPointPos.y = y;
    mRailPointIndex = 0;
    mRailPointPos.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mMoveOffset.x = sead::Vector3f::zero.x;
    mMoveOffset.y = y2;
    mStateBlowDown = NULL;
    mMoveOffset.z = z2;
    mStateHipDropDown = NULL;
    mClippingTrans = *&sead::Vector3f::zero;
    f32 z3 = sead::Vector3f::zero.z;
    copy<2>(&mAttackTarget, (void*)&sead::Vector3f::zero);
    mAttackTarget.z = z3;
}

void KameckNrvHit::execute(al::NerveKeeper* a1)
{
    Kameck* host = (Kameck*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Hit");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKameckNrvHide);
}

void KameckNrvHide::execute(al::NerveKeeper* a1)
{
    Kameck* host = (Kameck*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Hide");
    if (!al::isActionEnd(host)) return;
    if (!host->mFlags.mIsHideModel) al::hideModel(host);
    al::setNerve(host, &sKameckNrvMove);
}

void KameckNrvMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f newTrans;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f offset;
    Kameck* host = (Kameck*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Move");
    if (al::isGreaterStep(host, 0x1E)) {
        host->nextRailPoint(&host->mRailPointPos);
        al::setNerve(host, &sKameckNrvAppear);
        return;
    }
    f32 restRate = 1.0f - al::calcNerveRate(host, 0x1E);
    al::rotateVectorDegreeY(&host->mMoveOffset, 2.0f);
    offset.setMul(host->mMoveOffset, restRate);
    vector2 = offset;
    newTrans.setAdd(host->mRailPointPos, vector2);
    vector = newTrans;
    al::setTrans(host, vector);
}

void KameckNrvWait::execute(al::NerveKeeper* a1)
{
    Kameck* host = (Kameck*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, 0xA) || rp::isPlayerInvincible() || !al::isNear(host, al::getPlayerActor(), 1000.0f)) return;
    al::setNerve(host, &sKameckNrvHide);
}

void KameckNrvAppear::execute(al::NerveKeeper* a1)
{
    Kameck* host = (Kameck*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (host->mFlags.mIsHideModel) al::showModel(host);
        al::setVelocityZero(host);
        al::tryStartAction(host, "Appear");
    }
    if (al::isNear(host, al::getPlayerActor(), 1000.0f)) rp::turnToTargetDegree(host, rp::getPlayerPos(), 10.0f);
    if (!al::isActionEnd(host)) return;
    if (rp::isPlayerInvincible() || !al::isNear(host, al::getPlayerActor(), 1000.0f)) {
        al::setNerve(host, &sKameckNrvWait);
        return;
    }
    al::setNerve(host, &sKameckNrvAttackStart);
}

void KameckNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Kameck* host = (Kameck*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    if (!al::isMsgPlayerInvincibleAttack(host->mStateBlowDown->mMsg)) {
        rp::appearPopCoinAbove(host);
    } else {
        rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    }
    host->kill();
}

void KameckNrvPressDown::execute(al::NerveKeeper* a1)
{
    Kameck* host = (Kameck*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "PressDown");
    }
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    host->kill();
}

void KameckNrvAttackStart::execute(al::NerveKeeper* a1)
{
    Kameck* host = (Kameck*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackStart");
    rp::turnToTargetDegree(host, rp::getPlayerPos(), 10.0f);
    if (!al::isGreaterStep(host, 0x1E)) return;
    al::setNerve(host, &sKameckNrvAttack);
}

void KameckNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    Kameck* host = (Kameck*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCountUpCoinAbove(host);
    host->kill();
}
