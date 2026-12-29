#include "Enemy/Meragon.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/FireBallTypes.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/MeragonNrvAttackHit.hpp"
#include "Library/Nerve/MeragonNrvBlowDown.hpp"
#include "Library/Nerve/MeragonNrvFire.hpp"
#include "Library/Nerve/MeragonNrvFireStart.hpp"
#include "Library/Nerve/MeragonNrvHipDropDown.hpp"
#include "Library/Nerve/MeragonNrvPressDown.hpp"
#include "Library/Nerve/MeragonNrvSearch.hpp"
#include "Library/Nerve/MeragonNrvWalk.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Rail/RailRiderIsReachedGoal.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

f32 al::calcDistanceToPreviousRailPoint(al::LiveActor* actor)
{
    f32 partDistance;
    f32 restDistance;
    al::RailKeeper* railKeeper = actor->mRailKeeper;
    railKeeper->mRail->getIncludedSectionLength(&partDistance, &restDistance, railKeeper->mRailRider->mCoord);
    return actor->mRailKeeper->mRailRider->mIsGoingToEnd ? partDistance : restDistance;
}

f32 al::calcDistanceToNextRailPoint(al::LiveActor* actor)
{
    f32 partDistance;
    f32 restDistance;
    al::RailKeeper* railKeeper = actor->mRailKeeper;
    railKeeper->mRail->getIncludedSectionLength(&partDistance, &restDistance, railKeeper->mRailRider->mCoord);
    return actor->mRailKeeper->mRailRider->mIsGoingToEnd ? restDistance : partDistance;
}

bool Meragon::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isDown;
    MeragonNrvPressDown* trampledNerve;
    if (!mFlags.mIsDead && !al::isNerve(this, &sMeragonNrvPressDown) && !al::isNerve(this, &sMeragonNrvHipDropDown)) {
        isDown = al::isNerve(this, &sMeragonNrvBlowDown);
        if (!isDown) goto L18;
    }
    isDown = true;
L18:;
    if ((isDown ^ 1) != 0 && al::isSensorName(self, "Body")) {
        if (!rp::isMsgPlayerHipDropAll(msg)) {
            trampledNerve = &sMeragonNrvPressDown;
        } else {
            trampledNerve = (MeragonNrvPressDown*)&sMeragonNrvHipDropDown;
        }
        if (rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, trampledNerve) || ((!al::isMsg50(msg) || !al::isNerve(this, &sMeragonNrvFire) || !al::isLessEqualStep(this, 0x14)) && rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sMeragonNrvBlowDown))) return true;
    }
    return false;
}

void Meragon::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sMeragonNrvPressDown) && !al::isNerve(this, &sMeragonNrvHipDropDown) && !al::isNerve(this, &sMeragonNrvBlowDown) && al::isSensorName(self, "Attack")) {
        al::sendMsg41(other, self);
        if (al::isSensorPlayer(other) && rp::sendMsgEnemyAttackUnlessTrampled(other, self) && !al::isNerve(this, &sMeragonNrvAttackHit)) al::setNerve(this, &sMeragonNrvAttackHit);
    }
}

// Keeps the front within the given angle of the plane across the up direction.
void Meragon::limitFrontElevation(sead::Vector3f* front, f32 upX, f32 upY, f32 upZ, f32 degree)
{
    sead::Vector3f frontOnPlane;
    sead::Vector3f limitDir;
    s32 up[4];
    field<f32>(up, 0x0) = upX;
    field<f32>(up, 0x4) = upY;
    field<f32>(up, 0x8) = upZ;
    field<f32>(up, 0xC) = degree;
    al::verticalizeVec(&frontOnPlane, *(sead::Vector3f*)up, *front);
    if (!al::normalizeOrZero(&frontOnPlane)) {
        f32 cosElevation = frontOnPlane.x * front->x + frontOnPlane.y * front->y + frontOnPlane.z * front->z;
        if (cosElevation <= cosF(degree * 0.017453292f)) {
            f32 limitX = field<f32>(up, 0x0);
            f32 limitY = field<f32>(up, 0x4);
            f32 limitZ = field<f32>(up, 0x8);
            if (!(front->x * limitX + front->y * limitY + front->z * limitZ > 0.0f)) {
                limitDir.x = -limitX;
                limitDir.y = -limitY;
                limitDir.z = -limitZ;
            } else {
                limitDir.x = limitX;
                limitDir.y = limitY;
                limitDir.z = limitZ;
            }
            al::rotateVecToVec(front, &frontOnPlane, &limitDir, degree);
        }
    }
}

void Meragon::init(const al::ActorInitInfo& info)
{
    sead::Quatf quat;
    al::initActor(this, info);
    for (s32 i = 0; mFireBalls.mPtrNumMax > i; i++) {
        FireBall* fireBall_ = new FireBall("\211\212\202\314\222\145" /* 炎の弾 */);
        void* newFireBall = fireBall_;
        ((void (*)(s32, s32))field<s32>(field<s32>(fireBall_, 0x0), 0x4))((s32)newFireBall, (s32)&info);
        mFireBalls.pushBack((FireBall*)newFireBall);
    }
    al::tryGetQuat(&quat, info);
    al::calcFrontDirByQuat(&mKeyPoseFront, quat);
    al::initNerve(this, &sMeragonNrvWalk, 2);
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, &sMeragonBlowDownParam, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sMeragonNrvBlowDown, "state:BlowDown");
    EnemyStatePressDown* statePressDown = new EnemyStatePressDown(this, &sMeragonHipDropDownParam, NULL);
    mStateHipDropDown = statePressDown;
    al::initNerveState(this, (al::NerveStateBase*)statePressDown, &sMeragonNrvHipDropDown, "state:HipDropDown");
    al::setSyncRailToNearestPos(this);
    al::initRailClippingInfo(&mClippingTrans, this, 100.0f, 100.0f);
    makeActorAppeared();
    mRailSectionIndex = al::getRailSectionIndex(this);
    al::offCollide(this);
    rp::initItemCoin(this, info, 1);
}

void MeragonNrvFire::execute(al::NerveKeeper* a1)
{
    sead::Vector3f shootTransSum;
    sead::Vector3f frontOffset;
    sead::Vector3f shootTrans;
    sead::Vector3f scaledFront;
    Meragon* host = (Meragon*)a1->mHost;
    if (al::isStep(host, 0)) {
        s32 fireBallNum = host->mFireBalls.mPtrNum;
        if (fireBallNum > 0) {
            if (fireBallNum != 0) {
            }
            if (host->mFireBalls.mPtrNum != 0) {
                FireBall* fireBall = *host->mFireBalls.ptrs();
                if (fireBall) {
                    sead::Vector3f* front = &al::getFront(host);
                    sead::Vector3f* trans = &al::getTrans(host);
                    scaledFront.setMul(al::getFront(host), 100.0f);
                    frontOffset = scaledFront;
                    shootTransSum.setAdd(*trans, frontOffset);
                    shootTrans = shootTransSum;
                    fireBall->shoot(shootTrans, *front, 12.0f);
                }
            }
        }
    }
    if (al::isFirstStep(host)) al::tryStartAction(host, "Fire");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sMeragonNrvWalk);
}

void MeragonNrvWalk::execute(al::NerveKeeper* a1)
{
    sead::Vector3f toPlayer;
    sead::Vector3f playerPos;
    s32 newSectionIndex;
    Meragon* host = (Meragon*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Walk");
    f32 prevDistance = al::calcDistanceToPreviousRailPoint(host);
    f32 pointDistance = al::calcDistanceToNextRailPoint(host);
    f32 moveSpeed = host->mMoveSpeed;
    if (prevDistance < pointDistance) pointDistance = prevDistance;
    al::moveSyncRailTurn(host, al::lerpValue(pointDistance * 0.005f, 2.0f, moveSpeed));
    playerPos.setAdd(rp::getPlayerPos(), sMeragonAimOffset);
    toPlayer = playerPos;
    toPlayer.setSub(toPlayer, al::getTrans(host));
    toPlayer.y = 0.0f;
    al::normalize(&toPlayer);
    sead::Vector3f* front = &al::getFront(host);
    al::rotateVecToVec(al::getFrontPtr(host), front, &toPlayer, 3.0f);
    sead::Vector3f* gravity = &al::getGravity(host);
    f32 upX = -gravity->x;
    f32 upY = -gravity->y;
    f32 upZ = -gravity->z;
    host->limitFrontElevation(al::getFrontPtr(host), upX, upY, upZ, 45.0f);
    if (al::isRailReachedGoal(host)) {
        newSectionIndex = -1;
    } else {
        newSectionIndex = al::getRailSectionIndex(host);
    }
    s32 railSectionIndex = host->mRailSectionIndex;
    if (railSectionIndex != newSectionIndex) {
        if (railSectionIndex >= 0) al::setNerve(host, &sMeragonNrvSearch);
        host->mRailSectionIndex = newSectionIndex;
    }
}

Meragon::Meragon(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mFireBalls.mPtrNum = 0;
    mFireBalls.mPtrNumMax = 0;
    mFireBalls.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mFireBalls)->setBuffer(2, (void*)mFireBallBuffer);
    mMoveSpeed = 8.0f;
    mRailSectionIndex = 0;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mClippingTrans.x = sead::Vector3f::zero.x;
    mClippingTrans.y = y;
    mClippingTrans.z = z;
}

void MeragonNrvSearch::execute(al::NerveKeeper* a1)
{
    Meragon* host = (Meragon*)a1->mHost;
    if (al::isFirstStep(host) && !al::isSklAnimPlaying(host, "Walk", 0)) al::tryStartAction(host, "Walk");
    if (rp::isNearPlayer(host, 1000.0f) && !rp::isPlayerInvincible()) {
        al::setNerve(host, &sMeragonNrvFireStart);
        return;
    }
    if (!al::isGreaterStep(host, 0x1E)) return;
    al::setNerve(host, &sMeragonNrvWalk);
}

void MeragonNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Meragon* host = (Meragon*)a1->mHost;
    al::onCollide(host);
    if (!al::updateNerveState(host)) return;
    if (!al::isMsgPlayerInvincibleAttack(host->mStateBlowDown->mMsg)) {
        rp::appearPopCoinAbove(host);
    } else {
        rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    }
    host->kill();
}

void MeragonNrvAttackHit::execute(al::NerveKeeper* a1)
{
    Meragon* host = (Meragon*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackHit");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sMeragonNrvWalk);
}

void MeragonNrvFireStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f toPlayer;
    sead::Vector3f playerPos;
    Meragon* host = (Meragon*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "FireStart");
    playerPos.setAdd(rp::getPlayerPos(), sMeragonAimOffset);
    toPlayer = playerPos;
    toPlayer.setSub(toPlayer, al::getTrans(host));
    if (!al::normalizeOrZero(&toPlayer)) {
        sead::Vector3f* front = &al::getFront(host);
        al::rotateVecToVec(al::getFrontPtr(host), front, &toPlayer, 4.0f);
    }
    sead::Vector3f* gravity = &al::getGravity(host);
    f32 upX = -gravity->x;
    f32 upY = -gravity->y;
    f32 upZ = -gravity->z;
    host->limitFrontElevation(al::getFrontPtr(host), upX, upY, upZ, 45.0f);
    if (al::isActionEnd(host)) al::setNerve(host, &sMeragonNrvFire);
}

void MeragonNrvPressDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f up;
    sead::Quatf quat;
    Meragon* host = (Meragon*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* front = &al::getFront(host);
        sead::Vector3f* gravity = &al::getGravity(host);
        f32 upY = -gravity->y;
        f32 upZ = -gravity->z;
        up.x = -gravity->x;
        up.y = upY;
        up.z = upZ;
        al::makeQuatUpFront(&quat, up, *front);
        al::updatePoseQuat(host, quat);
        al::setVelocityZero(host);
        al::tryStartAction(host, "PressDown");
    }
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    host->kill();
}

void MeragonNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f up;
    sead::Quatf quat;
    Meragon* host = (Meragon*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* front = &al::getFront(host);
        sead::Vector3f* gravity = &al::getGravity(host);
        f32 upY = -gravity->y;
        f32 upZ = -gravity->z;
        up.x = -gravity->x;
        up.y = upY;
        up.z = upZ;
        al::makeQuatUpFront(&quat, up, *front);
        al::updatePoseQuat(host, quat);
    }
    if (!al::updateNerveState(host)) return;
    rp::appearCountUpCoinAbove(host);
    host->kill();
}
