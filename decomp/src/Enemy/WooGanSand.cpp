#include "Enemy/WooGanSand.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/WooGanSandFunctor.hpp"
#include "Enemy/WooGanSandShadowState.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WooGanSandNrvAttack.hpp"
#include "Library/Nerve/WooGanSandNrvAttackStart.hpp"
#include "Library/Nerve/WooGanSandNrvAttackWait.hpp"
#include "Library/Nerve/WooGanSandNrvBlowDown.hpp"
#include "Library/Nerve/WooGanSandNrvDeath.hpp"
#include "Library/Nerve/WooGanSandNrvDisappear.hpp"
#include "Library/Nerve/WooGanSandNrvHide.hpp"
#include "Library/Nerve/WooGanSandNrvMove.hpp"
#include "Library/Nerve/WooGanSandNrvMoveRestart.hpp"
#include "Library/Nerve/WooGanSandNrvMoveStart.hpp"
#include "Library/Nerve/WooGanSandNrvPressDown.hpp"
#include "Library/Nerve/WooGanSandNrvSink.hpp"
#include "Library/Nerve/WooGanSandNrvWait.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/AppearStepNrvAppearTypes.hpp"
#include "MapObj/AppearStepNrvDisappearTypes.hpp"
#include "MapObj/AppearStepNrvEndTypes.hpp"
#include "MapObj/AppearStepNrvWaitTypes.hpp"
#include "MapObj/AppearStepTypes.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/NoteObj.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern s32 data_003BCC34;
extern s32 data_003BCC38;
extern u8 data_003BCC3C[];

void AppearStep::startAppear()
{
    if (!al::isNerve(this, &sAppearStepNrvDisappear) && !al::isNerve(this, &sAppearStepNrvEnd)) return;
    al::invalidateClipping(this);
    al::setNerve(this, &sAppearStepNrvAppear);
    makeActorAppeared();
}

void AppearStep::startDisappear()
{
    if (!al::isNerve(this, &sAppearStepNrvAppear) && !al::isNerve(this, &sAppearStepNrvWait)) return;
    al::invalidateClipping(this);
    al::setNerve(this, &sAppearStepNrvDisappear);
}

bool WooGanSand::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f pushDir;
    sead::Vector3f hipDropDiff;
    sead::Vector3f pushDiff2;
    sead::Vector3f trampleDiff;
    sead::Vector3f pushDiff;
    sead::Vector3f addVelocity;
    bool v4;
    s32 y;
    bool isHipDrop;
    bool v15;
    bool isPush = al::isMsg41(msg);
    f32 pushScale = 1.0f;
    if (isPush) {
        bool v31 = al::isNerve(this, &sWooGanSandNrvMoveStart);
        if (v31 || al::isNerve(this, &sWooGanSandNrvSink) || al::isNerve(this, &sWooGanSandNrvMoveRestart) || al::isNerve(this, &sWooGanSandNrvMove) || al::isNerve(this, &sWooGanSandNrvAttackStart) || al::isNerve(this, &sWooGanSandNrvAttackWait)) {
            v4 = rp::isSensorWooGanSandBody(other);
            if (!v4) return v4;
        }
        bool isMoving = al::isNerve(this, &sWooGanSandNrvMove);
        f32 pushSpeed = isMoving ? 4.0f : 3.0f;
        f32 radius = self->mRadius;
        pushDiff.setSub(self->mPosition, other->mPosition);
        f32 diffX = pushDiff.x;
        f32 diffZ = pushDiff.z;
        pushDir.x = diffX;
        pushDir.z = diffZ;
        pushDir.y = 0.0f;
        if (radius != 0.0f) {
            f32 distanceRate = (diffX * diffX + diffZ * diffZ) / (radius * radius);
            if (distanceRate < 3.2399998f) {
                if (distanceRate < 0.25f) distanceRate = 0.25f;
                pushScale = (pushScale - (distanceRate - 0.25f) * 0.3344482f) * 16.0f;
            }
        }
        bool isZero = al::normalizeOrZero(&pushDir);
        if (isZero) pushDir = *&sead::Vector3f::ez;
        bool isWooGanSand = rp::isSensorWooGanSandBody(other);
        if (isWooGanSand) pushSpeed = (other < self ? pushSpeed * 1.9f : 0.100000024f * pushSpeed) * pushScale;
        sead::Vector3f* vector3f5 = &al::getVelocity(this);
        f32 addSpeed = pushSpeed - (vector3f5->x * pushDir.x + vector3f5->y * pushDir.y + vector3f5->z * pushDir.z);
        if (!(addSpeed > 0.0f)) return true;
        sead::Vector3f* vector3f6 = al::getVelocityPtr(this);
        addVelocity.setMul(pushDir, addSpeed);
        pushDiff2 = addVelocity;
        vector3f6->setAdd(*vector3f6, pushDiff2);
        return true;
    }
    bool isWait = al::isNerve(this, &sWooGanSandNrvWait);
    if ((isWait || (al::isNerve(this, &sWooGanSandNrvSink) && al::isLessEqualStep(this, 0x1E))) && al::isSensorEnemyBody(self)) {
        bool isBlowDown = rp::isMsgBlowDown(msg);
        if (!isBlowDown) {
            al::isNerve(this, &sWooGanSandNrvAttack);
            bool isTrample = al::isMsgPlayerTrample(msg);
            if (isTrample) {
                sead::Vector3f* vector3f = &al::getActorTrans(other);
                trampleDiff.setSub(*vector3f, al::getActorTrans(self));
                y = bits(trampleDiff.y);
                sead::Vector3f* vector3f2 = &al::getVelocity(other->mParentActor);
                f32 trampleSpeedY = vector3f2->y;
                if (0x41200000 <= y) {
                    if (!(0.0f < trampleSpeedY)) trampleSpeedY = -trampleSpeedY;
                    if (trampleSpeedY >= 15.0f) goto L123;
                }
            }
            al::isNerve(this, &sWooGanSandNrvAttack);
            isHipDrop = rp::isMsgPlayerHipDropAll(msg);
            if (isHipDrop) {
                bool v13 = al::isMsg9(msg);
                if (!v13) goto L123;
                sead::Vector3f* vector3f3 = &al::getActorTrans(other);
                hipDropDiff.setSub(*vector3f3, al::getActorTrans(self));
                s32 y3 = bits(hipDropDiff.y);
                sead::Vector3f* vector3f4 = &al::getVelocity(other->mParentActor);
                f32 hipDropSpeedY = vector3f4->y;
                if (0x41200000 <= y3) {
                    if (!(0.0f < hipDropSpeedY)) hipDropSpeedY = -hipDropSpeedY;
                    if (hipDropSpeedY >= 15.0f) goto L123;
                }
            }
            v15 = al::isMsgGororiAttack(msg);
            if (!v15) {
                v4 = al::isMsgGororiBigAttack(msg);
                if (!v4) return v4;
            }
        L123:;
            al::setNerve(this, &sWooGanSandNrvPressDown);
            al::startHitReactionPressDown(this);
        } else {
            al::setNerve(this, &sWooGanSandNrvBlowDown);
            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
        }
        mAttackMsg = msg;
        setVelocityX(0.0f);
        setVelocityZ(0.0f);
        bool isGororiAttack = al::isMsgGororiAttack(msg);
        if (isGororiAttack || al::isMsgGororiBigAttack(msg)) return true;
        rp::startHitReactionAttackerByMsg(msg, self, other);
        return true;
    }
    v4 = false;
    return v4;
}

void WooGanSand::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isSensorPlayer(other)) {
        if (!al::isSensorEnemyAttack(self)) return;
        if (al::isNerve(this, &sWooGanSandNrvAttack) || al::isNerve(this, &sWooGanSandNrvWait)) {
            al::sendMsgEnemyAttack(other, self);
            al::sendMsg41(other, self);
            return;
        }
    }
    if (rp::isSensorWooGanSandBody(self)) {
        if (!al::isNerve(this, &sWooGanSandNrvMoveStart) && !al::isNerve(this, &sWooGanSandNrvSink) && !al::isNerve(this, &sWooGanSandNrvMoveRestart) && !al::isNerve(this, &sWooGanSandNrvMove) && !al::isNerve(this, &sWooGanSandNrvAttackStart) && !al::isNerve(this, &sWooGanSandNrvAttackWait)) {
            if ((!al::isNerve(this, &sWooGanSandNrvAttack) && !al::isNerve(this, &sWooGanSandNrvWait) && !al::isNerve(this, &sWooGanSandNrvPressDown) && !al::isNerve(this, &sWooGanSandNrvBlowDown)) || (!rp::isSensorWooGanSandBody(other) && (!al::isSensorEnemy(other) || al::isSensorEnemyAttack(other) || al::isSensorEnemyBody(other)))) goto L7C;
        } else if (!rp::isSensorWooGanSandBody(other)) {
            goto L7C;
        }
        al::sendMsgPushAndKillVelocityToTarget(this, self, other);
    }
L7C:;
    if (al::isNerve(this, &sWooGanSandNrvAttack) && al::isSensorEnemyAttack(self) && al::isNerve(this, &sWooGanSandNrvAttack)) al::sendMsg51(other, self);
}

void WooGanSandNrvAttackStart::execute(al::NerveKeeper* a1)
{
    ((WooGanSand*)a1->mHost)->exeAttackStart();
}

// Shared by AttackStart, which still follows the target, and AttackWait, which only slows down.
void WooGanSand::exeAttackStart()
{
    sead::Vector3f randomOffset;
    if (!al::isNerve(this, &sWooGanSandNrvAttackStart)) {
        walkToTarget(2);
    } else {
        if (al::isFirstStep(this)) {
            setShadowState(cWooGanSandShadowState_Disappear);
            al::showModelIfHide(this);
            al::tryStartAction(this, "AttackStart");
        }
        if (!rp::isPlayerStatueOnGround()) {
            sead::Vector3f* vector3f = &rp::getPlayerTrans();
            f32 playerX = vector3f->x;
            f32 playerY = vector3f->y;
            mTargetPos.z = vector3f->z;
            mTargetPos.x = playerX;
            mTargetPos.y = playerY;
        } else {
            al::getRandomVector(&randomOffset, 1000.0f);
            mTargetPos.setAdd(rp::getPlayerTrans(), randomOffset);
        }
        walkToTarget(1);
        if (al::isGreaterEqualStep(this, 0) || mTargetDistance < 50.0f) al::setNerve(this, &sWooGanSandNrvAttackWait);
    }
    if (!al::isActionEnd(this) && !al::isGreaterEqualStep(this, 0xF)) return;
    setVelocityX(0.0f);
    setVelocityZ(0.0f);
    mShadowState = cWooGanSandShadowState_Hide;
    al::invalidateShadow(this, "Body");
    al::setNerve(this, &sWooGanSandNrvAttack);
}

void WooGanSand::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase2;
    al::FunctorBase functorBase;
    al::initActor(this, info);
    al::initNerve(this, &sWooGanSandNrvHide, 0);
    copy<2>(&functorBase2.mFunction, (void*)data_003BCC3C);
    field<s32>(&functorBase2, 0x0) = (s32)data_003D5ACC;
    functorBase2.mObject = this;
    s32 v5 = data_003BCC34;
    s32 v6 = data_003BCC38;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5ACC;
    functorBase.mObject = this;
    functorBase.mFunction = v5;
    functorBase.mFunctionAdjustment = v6;
    if (!al::listenStageSwitchOnOffAppear(&((al::IUseStageSwitch&)*this), functorBase, functorBase2)) {
        makeActorAppeared();
    } else {
        makeActorDead();
    }
    al::setColliderFilterSpecialPurpose(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    rp::initItemCoin(this, info, 1);
    al::getShadow(this, "Body");
}

void WooGanSand::control()
{
    al::LiveActor* liveActor = al::getShadow(this, "Body");
    if (liveActor) {
        WooGanSandShadowState shadowState = mShadowState;
        if (shadowState == cWooGanSandShadowState_Appear) {
            if (al::isActionEnd(liveActor)) setShadowState(cWooGanSandShadowState_Wait);
        } else if (shadowState != cWooGanSandShadowState_Wait && shadowState == cWooGanSandShadowState_Disappear && al::isActionEnd(liveActor)) {
            setShadowState(cWooGanSandShadowState_Hide);
        }
    }
}

void WooGanSandNrvMove::execute(al::NerveKeeper* a1)
{
    ((WooGanSand*)a1->mHost)->exeMove();
}

WooGanSand::WooGanSand(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mTimer = 0;
    unk64 = 0.0f;
    unk68 = 0.0f;
    unk88 = 0;
    unk89 = 0;
    mIsSwitchOff = false;
    mIsPlayerLost = false;
    mPlayerLostTime = 0;
    mShadowState = cWooGanSandShadowState_None;
    mAttackMsg = 0;
}

bool al::sendMsg51(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x33, sender, receiver);
}

void WooGanSand::setShadowState(WooGanSandShadowState state)
{
    if (mShadowState != state) {
        mShadowState = state;
        al::LiveActor* liveActor = al::getShadow(this, "Body");
        if (liveActor) {
            WooGanSandShadowState shadowState = mShadowState;
            if (shadowState == cWooGanSandShadowState_Appear) {
                al::validateShadow(this, "Body");
                al::tryStartAction(liveActor, "Appear");
                return;
            }
            if (shadowState == cWooGanSandShadowState_Wait) {
                al::validateShadow(this, "Body");
                al::tryStartAction(liveActor, "ShadowVolumeWoogan");
                return;
            }
            if (shadowState == cWooGanSandShadowState_Disappear) {
                al::validateShadow(this, "Body");
                al::tryStartAction(liveActor, "Disappear");
                return;
            }
            if (shadowState == cWooGanSandShadowState_Hide) {
                al::tryStartAction(liveActor, "Appear");
                al::setSklAnimFrame(liveActor, 0, 0.0f);
                mShadowState = cWooGanSandShadowState_Hide;
                al::invalidateShadow(this, "Body");
            }
        }
    }
}

void WooGanSand::setVelocityZ(f32 z)
{
    al::ActorPoseKeeperBase* poseKeeper = mPoseKeeper;
    field<f32>(vcall<s32>(poseKeeper, 0x20), 0x8) = z;
}

void WooGanSand::setVelocityX(f32 x)
{
    al::ActorPoseKeeperBase* poseKeeper = mPoseKeeper;
    field<f32>(vcall<s32>(poseKeeper, 0x20), 0x0) = x;
}

bool al::isMsgGororiBigAttack(u32 msg)
{
    return (s32)msg == 0x2F ? 1 : 0;
}

bool al::isMsgGororiAttack(u32 msg)
{
    return (s32)msg == 0x2E ? 1 : 0;
}

bool rp::isSensorWooGanSandBody(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_WooGanSandBody ? 1 : 0;
}

void WooGanSandNrvDeath::execute(al::NerveKeeper* a1)
{
    WooGanSand* host = (WooGanSand*)a1->mHost;
    if (!al::isOnGround(host, 3)) al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocityHV(host, 0.5f, 1.0f);
    if (al::isFirstStep(host)) {
        al::startHitReactionDeath(host);
        host->kill();
        return;
    }
    s32 timer = host->mTimer - 1;
    host->mTimer = timer;
    if (timer >= 0) return;
    al::setNerve(host, &sWooGanSandNrvMoveStart);
}

void WooGanSandNrvDisappear::execute(al::NerveKeeper* a1)
{
    WooGanSand* host = (WooGanSand*)a1->mHost;
    if (!al::isOnGround(host, 3)) al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocityHV(host, 0.5f, 1.0f);
    if (al::isFirstStep(host)) {
        host->setVelocityX(0.0f);
        host->setVelocityZ(0.0f);
        al::tryStartAction(host, "Disappear");
        host->setShadowState(cWooGanSandShadowState_Disappear);
    }
    if (!al::isActionEnd(host)) return;
    if (!host->mIsSwitchOff) {
        al::setNerve(host, &sWooGanSandNrvHide);
        return;
    }
    host->makeActorDead();
}

void WooGanSandNrvSink::execute(al::NerveKeeper* a1)
{
    WooGanSand* host = (WooGanSand*)a1->mHost;
    if (!al::isOnGround(host, 3)) al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocityHV(host, 0.5f, 1.0f);
    if (al::isFirstStep(host)) al::tryStartAction(host, "Sink");
    if (al::isStep(host, 0)) host->setShadowState(cWooGanSandShadowState_Appear);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sWooGanSandNrvMoveStart);
}

void WooGanSandNrvWait::execute(al::NerveKeeper* a1)
{
    WooGanSand* host = (WooGanSand*)a1->mHost;
    if (!al::isOnGround(host, 3)) al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocityHV(host, 0.5f, 1.0f);
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        host->mTimer = 0x1E;
        al::LiveActor* shadow = al::getShadow(host, "Body");
        if (shadow) {
            WooGanSandShadowState shadowState = host->mShadowState;
            if (shadowState == cWooGanSandShadowState_Appear) {
                if (al::isActionEnd(shadow)) host->setShadowState(cWooGanSandShadowState_Wait);
            } else if (shadowState != cWooGanSandShadowState_Wait && shadowState == cWooGanSandShadowState_Disappear && al::isActionEnd(shadow)) {
                host->setShadowState(cWooGanSandShadowState_Hide);
            }
        }
    }
    s32 timer = host->mTimer - 1;
    host->mTimer = timer;
    if (timer >= 0) return;
    al::setNerve(host, &sWooGanSandNrvSink);
}

void WooGanSandNrvHide::execute(al::NerveKeeper* a1)
{
    WooGanSand* host = (WooGanSand*)a1->mHost;
    if (!al::isOnGround(host, 3)) al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocityHV(host, 0.5f, 1.0f);
    if (al::isFirstStep(host)) {
        host->setVelocityX(0.0f);
        host->setVelocityZ(0.0f);
        al::hideModelIfShow(host);
        host->setShadowState(cWooGanSandShadowState_Hide);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeEmWooGanSandAppear");
    }
    if (rp::isNearPlayer(host, 1500.0f) && host->mShadowState == cWooGanSandShadowState_Hide) host->setShadowState(cWooGanSandShadowState_Appear);
    if (host->mShadowState != cWooGanSandShadowState_Wait) return;
    al::setNerve(host, &sWooGanSandNrvMoveStart);
}

void WooGanSandNrvAttack::execute(al::NerveKeeper* a1)
{
    WooGanSand* host = (WooGanSand*)a1->mHost;
    if (!al::isOnGround(host, 3)) al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocityHV(host, 0.5f, 1.0f);
    if (al::isFirstStep(host)) {
        if (!rp::isPlayerStatueOnGround()) {
            sead::Vector3f* vector3f = &rp::getPlayerPos();
            al::turnVecToTarget(host, al::getFrontPtr(host), *vector3f, 180.0f);
        } else {
            al::turnVecToTarget(host, al::getFrontPtr(host), host->mTargetPos, 180.0f);
        }
        host->setVelocityX(0.0f);
        host->setVelocityZ(0.0f);
        al::tryStartAction(host, "Attack");
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sWooGanSandNrvWait);
    al::validateClipping(host);
}

void WooGanSandNrvBlowDown::execute(al::NerveKeeper* a1)
{
    WooGanSand* host = (WooGanSand*)a1->mHost;
    if (!al::isOnGround(host, 3)) al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocityHV(host, 0.5f, 1.0f);
    if (al::isFirstStep(host)) al::tryStartAction(host, "BlowDown");
    if (!al::isActionEnd(host)) return;
    rp::appearCoinByMsg(host, host->mAttackMsg);
    al::setNerve(host, &sWooGanSandNrvDeath);
}

void WooGanSandNrvPressDown::execute(al::NerveKeeper* a1)
{
    s32 isStepped;
    WooGanSand* host = (WooGanSand*)a1->mHost;
    if (!al::isOnGround(host, 3)) al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocityHV(host, 0.5f, 1.0f);
    if (!al::isMsgPlayerInvincibleAttack(host->mAttackMsg) && !al::isMsgPlayerTrample(host->mAttackMsg) && !rp::isMsgPlayerHipDropAll(host->mAttackMsg)) {
        isStepped = 0;
    } else {
        isStepped = 1;
    }
    if (!al::isFirstStep(host)) {
        if (isStepped == 0) goto L35;
    } else {
        al::tryStartAction(host, "PressDown");
        if (isStepped == 0) {
            rp::appearPopCoinAbove(host);
            goto L35;
        }
    }
    rp::tryAppearCountUpCoinAtStep7(host);
L35:;
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sWooGanSandNrvDeath);
}

void WooGanSandNrvMoveStart::execute(al::NerveKeeper* a1)
{
    WooGanSand* host = (WooGanSand*)a1->mHost;
    if (!al::isOnGround(host, 3)) al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocityHV(host, 0.5f, 1.0f);
    if (host->mIsSwitchOff) {
        al::setNerve(host, &sWooGanSandNrvDisappear);
        return;
    }
    if (!al::isFirstStep(host)) return;
    al::hideModelIfShow(host);
    if (host->mShadowState == cWooGanSandShadowState_Hide) {
        host->setShadowState(cWooGanSandShadowState_Wait);
    } else {
        al::validateShadow(host, "Body");
    }
    if (host->mShadowState != cWooGanSandShadowState_Appear) host->setShadowState(cWooGanSandShadowState_Wait);
    al::setNerve(host, &sWooGanSandNrvMove);
}

void WooGanSandNrvMoveRestart::execute(al::NerveKeeper* a1)
{
    WooGanSand* host = (WooGanSand*)a1->mHost;
    if (!al::isOnGround(host, 3)) al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocityHV(host, 0.5f, 1.0f);
    al::setNerve(host, &sWooGanSandNrvMove);
}

void WooGanSandNrvAttackWait::execute(al::NerveKeeper* a1)
{
    ((WooGanSand*)a1->mHost)->exeAttackStart();
}
