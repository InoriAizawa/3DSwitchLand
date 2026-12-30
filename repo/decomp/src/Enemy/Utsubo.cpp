#include "Enemy/Utsubo.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorGet.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/HitSensor/SensorPlayerOnly.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/UtsuboNrvAttack.hpp"
#include "Library/Nerve/UtsuboNrvAttackEnd.hpp"
#include "Library/Nerve/UtsuboNrvAttackSign.hpp"
#include "Library/Nerve/UtsuboNrvDown.hpp"
#include "Library/Nerve/UtsuboNrvReaction.hpp"
#include "Library/Nerve/UtsuboNrvReturn.hpp"
#include "Library/Nerve/UtsuboNrvReturnEnd.hpp"
#include "Library/Nerve/UtsuboNrvReturnWait.hpp"
#include "Library/Nerve/UtsuboNrvStandBy.hpp"
#include "Library/Nerve/UtsuboNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BC9D0;
extern s32 data_003BC9D4;

sead::Quatf& al::getCurrentKeyQuat(al::KeyPoseKeeper* keeper)
{
    return keeper->getCurrentKeyPose()->mQuat;
}

void Utsubo::kill()
{
    al::LiveActor::kill();
    al::tryOnSwitchDeadOn(&((al::IUseStageSwitch&)*this));
}

void al::tryOnSwitchDeadOn(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* newAccesser = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_DeadOn);
        stageSwitchAccesser = newAccesser;
        if (!stageSwitchAccesser) return;
        newAccesser->isTypeKillDeadOn();
    }
    if (stageSwitchAccesser && stageSwitchAccesser->FUN_0024e734() && !stageSwitchAccesser->isOnSwitch()) al::onStageSwitch(stageSwitchAccesser);
}

void al::initSwitchDeadOn(al::IUseStageSwitch* user, const al::ActorInitInfo& info)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    al::StageSwitchKeeper* stageSwitchKeeper6 = user->getStageSwitchKeeper();
    stageSwitchKeeper6->initForWrite(cStageSwitchKind_DeadOn, *info.mPlacementInfo);
}

bool Utsubo::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f frontDir;
    const char* reactionName;
    s32 isReceived;
    if (!mFlags.mIsDead && !al::isNerve(this, &sUtsuboNrvDown) && mHitInterval <= 0) {
        if (al::isSensorName(self, "Cylinder")) {
            al::calcFrontDirByQuat(&frontDir, this);
            if (!al::isHitCylinderSensor(other, self, frontDir, 170.0f)) return false;
        }
        if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangReflect(msg) && !al::isMsgKickKouraReflect(msg) && !al::isMsgKickStoneAttack(msg)) {
            if (!al::isMsgPlayerInvincibleAttack(msg) && (!al::isMsgTrample11(msg) || !isHitFromAbove(this, other, self))) return false;
            rp::startHitReactionAttackerByMsg(msg, self, other);
            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
            al::startHitReactionDeath(this);
            mHitMsg = msg;
            al::setNerve(this, &sUtsuboNrvDown);
            if (al::isMsgTrample11(msg)) return false;
            isReceived = 1;
        } else {
            mHitInterval = 0xA;
            if (isHitGoToNextKey(other)) mKeyPoseKeeper->next();
            if (al::isMsgPlayerFireBallAttack(msg)) {
                reactionName = "\203\164\203\100\203\103\203\101\203\173\201\133\203\213\203\161\203\142\203\147" /* ファイアボールヒット */;
            } else if (al::isMsgPlayerBoomerangBreak(msg)) {
                reactionName = "\203\165\201\133\203\201\203\211\203\223\203\161\203\142\203\147" /* ブーメランヒット */;
            } else if (al::isMsgKickKouraReflect(msg)) {
                reactionName = "\203\114\203\142\203\116\215\142\227\205\203\161\203\142\203\147" /* キック甲羅ヒット */;
            } else if (al::isMsgKickStoneAttack(msg)) {
                reactionName = "\203\114\203\142\203\116\217\254\220\316\203\161\203\142\203\147" /* キック小石ヒット */;
            } else {
                reactionName = "\222\156\221\240\203\150\203\215\203\142\203\166(\224\275\216\313)\203\161\203\142\203\147" /* 地蔵ドロップ(反射)ヒット */;
            }
            al::startHitReaction(this, reactionName, &other->mPosition);
            s32 hitCount = mHitCount + 1;
            mHitCount = hitCount;
            mHitMsg = msg;
            if (hitCount < 0xF) {
                al::setNerve(this, &sUtsuboNrvReaction);
                return true;
            }
            al::startHitReactionDeath(this);
            al::setNerve(this, &sUtsuboNrvDown);
            isReceived = 1;
        }
        return isReceived;
    }
    return false;
}

void UtsuboNrvReaction::execute(al::NerveKeeper* a1)
{
    sead::Vector3f targetTrans;
    sead::Vector3f moveDir;
    sead::Vector3f diff;
    f32 y;
    Utsubo* host = (Utsubo*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Reaction");
        sead::Vector3f* trans = &al::getTrans(host);
        f32 transX = trans->x;
        y = trans->y;
        host->mStartTrans.z = trans->z;
        host->mStartTrans.x = transX;
        host->mStartTrans.y = y;
        sead::Vector3f* nextKeyTrans = &al::getNextKeyTrans(host->mKeyPoseKeeper);
        f32 targetX = nextKeyTrans->x;
        f32 targetY = nextKeyTrans->y;
        f32 targetZ = nextKeyTrans->z;
        targetTrans.z = targetZ;
        targetTrans.x = targetX;
        targetTrans.y = targetY;
        f32 diffX = host->mStartTrans.x - targetX;
        f32 diffY = host->mStartTrans.y - targetY;
        f32 diffZ = host->mStartTrans.z - targetZ;
        if (__builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ) >= 150.0f) {
            diff.setSub(targetTrans, host->mStartTrans);
            moveDir = diff;
            al::normalize(&moveDir);
            host->mReactionTargetTrans.setMulAdd(150.0f, moveDir, host->mStartTrans);
        } else {
            host->mReactionTargetTrans.x = targetX;
            host->mReactionTargetTrans.y = targetY;
            host->mReactionTargetTrans.z = targetZ;
        }
    }
    f32 moveX = host->mStartTrans.x - host->mReactionTargetTrans.x;
    f32 moveY = host->mStartTrans.y - host->mReactionTargetTrans.y;
    f32 moveZ = host->mStartTrans.z - host->mReactionTargetTrans.z;
    f32 rate = al::calcNerveJumpRate(host, toInt(__builtin_sqrtf(moveX * moveX + moveY * moveY + moveZ * moveZ) * 0.04f));
    al::lerpVec(al::getTransPtr(host), host->mStartTrans, host->mReactionTargetTrans, rate);
    if (!al::isActionEnd(host)) return;
    host->mKeyPoseKeeper->next();
    if (!host->mIsHitFromBehind) {
        al::setNerve(host, &sUtsuboNrvWait);
        return;
    }
    al::setNerve(host, &sUtsuboNrvReturnWait);
}

void Utsubo::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    al::HitSensor* result = (al::HitSensor*)al::isNerve(this, &sUtsuboNrvStandBy);
    if (!result) {
        result = (al::HitSensor*)al::isSensorEnemyAttack(self);
        if (result) {
            if (al::isSensorPlayerOnly(other)) {
                al::sendMsgEnemyAttack(other, self);
                al::sendMsg41(other, self);
            }
            result = other;
            if (mIsStopAtPlayer) {
                result = (al::HitSensor*)al::isSensorPlayer(result);
                if (result) {
                    result = (al::HitSensor*)al::isNerve(this, &sUtsuboNrvAttack);
                    if (result) {
                        mKeyPoseKeeper->next();
                        al::setNerve(this, &sUtsuboNrvAttackEnd);
                    }
                }
            }
        }
    }
}

void Utsubo::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    if (mIsStopAtPlayer) return;
    al::invalidateCollisionParts(this);
}

void Utsubo::control()
{
    sead::Vector3f bodyStart;
    sead::Vector3f bodyDiff;
    sead::Vector3f bodyEnd;
    s32 hitInterval = mHitInterval;
    if (hitInterval > 0) mHitInterval = hitInterval - 1;
    sead::Vector3f* result = (sead::Vector3f*)al::isNerve(this, &sUtsuboNrvStandBy);
    if (!result) {
        transformVector(&bodyStart, getBaseMtx(), &sUtsuboBodyStart);
        transformVector(&bodyEnd, getBaseMtx(), &sUtsuboBodyEnd);
        bodyDiff.setSub(bodyEnd, bodyStart);
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        f32 axisX = bodyDiff.x;
        f32 y = bodyDiff.y;
        f32 axisZ = bodyDiff.z;
        f32 rate = (playerTrans->x * axisX + playerTrans->y * y + playerTrans->z * axisZ - (bodyStart.x * axisX + bodyStart.y * y + bodyStart.z * axisZ)) / (axisX * axisX + y * y + axisZ * axisZ);
        mPlayerRateOnBody = rate;
        if (rate < 0.0f) {
            rate = 0.0f;
        } else if (rate > 1.0f) {
            rate = 1.0f;
        }
        bodyDiff.setMul(bodyDiff, rate);
        result = &mBodySensorPos;
        result->setAdd(bodyStart, bodyDiff);
    }
}

// Whether the hit sends the eel on to its next key pose; a hit from behind only counts while it returns.
bool Utsubo::isHitGoToNextKey(al::HitSensor* other)
{
    sead::Vector3f frontDir;
    sead::Vector3f dirToOther;
    bool isTargetNerve;
    if (mIsReactToBackHit) {
        al::calcFrontDir(&frontDir, this);
        dirToOther.setSub(other->mPosition, al::getTrans(this));
        if (!al::normalizeOrZero(&dirToOther) && frontDir.x * dirToOther.x + frontDir.y * dirToOther.y + frontDir.z * dirToOther.z < 0.0f) {
            mIsHitFromBehind = true;
            if (al::isNerve(this, &sUtsuboNrvAttackEnd) || al::isNerve(this, &sUtsuboNrvReturnWait)) return true;
            isTargetNerve = al::isNerve(this, &sUtsuboNrvReturn);
            if (isTargetNerve) return true;
            return isTargetNerve;
        }
    }
    mIsHitFromBehind = false;
    if (!al::isNerve(this, &sUtsuboNrvWait) && !al::isNerve(this, &sUtsuboNrvAttackSign) && !al::isNerve(this, &sUtsuboNrvAttack)) {
        isTargetNerve = al::isNerve(this, &sUtsuboNrvReturnEnd);
        if (!isTargetNerve) return isTargetNerve;
    }
    return true;
}

void Utsubo::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    al::tryGetArg5(&mIsStopAtPlayer, info);
    al::tryGetArg6(&mIsReactToBackHit, info);
    al::initActor(this, info);
    mKeyPoseKeeper = al::createKeyPoseKeeper(info);
    al::setHitSensorPosPtr(this, "Body", &mBodySensorPos);
    s32 v10 = data_003BC9D4;
    functorBase.mFunction = data_003BC9D0;
    functorBase.mFunctionAdjustment = v10;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5DFC;
    functorBase.mObject = this;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase)) {
        al::initNerve(this, &sUtsuboNrvWait, 0);
    } else {
        al::initNerve(this, &sUtsuboNrvStandBy, 0);
    }
    sead::Quatf* quat = al::getQuatPtr(this);
    sead::Quatf* keyQuat = &al::getCurrentKeyQuat(mKeyPoseKeeper);
    f32 w = keyQuat->w;
    copy<3>(quat, keyQuat);
    quat->w = w;
    al::trySyncStageSwitchAppear(this);
    rp::initItemCoin(this, info, 3);
    al::initSwitchDeadOn(&((al::IUseStageSwitch&)*this), info);
}

void UtsuboNrvDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f dirSum;
    sead::Vector3f backPart;
    sead::Vector3f jointBack;
    sead::Vector3f upPart;
    sead::Vector3f scaledBack;
    sead::Vector3f jointUp;
    sead::Vector3f coinOffset;
    sead::Vector3f coinDir;
    sead::Vector3f scaledUp;
    sead::Vector3f coinPos;
    Utsubo* host = (Utsubo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Down");
    if (al::isActionEnd(host)) {
        sead::Matrix34f* jointMtx = al::getJointMtxPtr(host, "JointRoot");
        coinOffset.x = -230.0f;
        coinOffset.y = 0.0f;
        coinOffset.z = 0.0f;
        transformVector(&coinPos, jointMtx, &coinOffset);
        if (!al::isMsgPlayerInvincibleAttack(host->mHitMsg) && !al::isMsgTrample11(host->mHitMsg)) {
            f32 m = jointMtx->m[0][0];
            f32 m2 = jointMtx->m[1][0];
            f32 m3 = jointMtx->m[2][0];
            jointUp.x = jointMtx->m[0][1];
            jointUp.y = jointMtx->m[1][1];
            jointUp.z = jointMtx->m[2][1];
            scaledUp.setMul(jointUp, 0.6f);
            upPart = scaledUp;
            jointBack.x = -m;
            jointBack.y = -m2;
            jointBack.z = -m3;
            scaledBack.setMul(jointBack, 0.39999998f);
            backPart = scaledBack;
            dirSum.setAdd(upPart, backPart);
            coinDir = dirSum;
            rp::appearPopCoinsRandomVelocity(host, coinPos, coinDir, 3, 40.0f, 0.35f);
        } else {
            rp::appearCountUpCoinThreeAbove(host, coinPos);
        }
        host->kill();
    }
}

Utsubo::Utsubo(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mKeyPoseKeeper = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mBodySensorPos.x = sead::Vector3f::zero.x;
    mBodySensorPos.y = y;
    mBodySensorPos.z = z;
    mPlayerRateOnBody = 0.0f;
    mIsStopAtPlayer = false;
    mIsReactToBackHit = false;
    mIsHitFromBehind = false;
    mStartTrans = *&sead::Vector3f::zero;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mReactionTargetTrans.x = sead::Vector3f::zero.x;
    mReactionTargetTrans.y = y2;
    mReactionTargetTrans.z = z2;
    mHitCount = 0;
    mHitInterval = 0;
    mHitMsg = -1;
}

void UtsuboNrvReturn::execute(al::NerveKeeper* a1)
{
    Utsubo* host = (Utsubo*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Return");
        sead::Vector3f* trans = &al::getTrans(host);
        f32 transX = trans->x;
        f32 y = trans->y;
        host->mStartTrans.z = trans->z;
        host->mStartTrans.x = transX;
        host->mStartTrans.y = y;
    }
    s32 moveFrame = host->calcMoveFrame(host->mStartTrans);
    f32 rate = al::calcNerveJumpRate(host, moveFrame);
    sead::Vector3f* nextKeyTrans = &al::getNextKeyTrans(host->mKeyPoseKeeper);
    al::lerpVec(al::getTransPtr(host), host->mStartTrans, *nextKeyTrans, rate);
    if (!al::isStep(host, moveFrame)) return;
    host->mKeyPoseKeeper->next();
    al::setNerve(host, &sUtsuboNrvReturnEnd);
}

void UtsuboNrvAttackSign::execute(al::NerveKeeper* a1)
{
    Utsubo* host = (Utsubo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackSign");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sUtsuboNrvAttack);
}

void UtsuboNrvWait::execute(al::NerveKeeper* a1)
{
    Utsubo* host = (Utsubo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    s32 waitFrame = al::getCurrentKeyArg2(host->mKeyPoseKeeper);
    if (waitFrame < 0) waitFrame = 0x3C;
    if (!al::isGreaterEqualStep(host, waitFrame) || rp::isPlayerInvincible()) return;
    al::setNerve(host, &sUtsuboNrvAttackSign);
}

void UtsuboNrvAttack::execute(al::NerveKeeper* a1)
{
    Utsubo* host = (Utsubo*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Attack");
        sead::Vector3f* trans = &al::getTrans(host);
        f32 transX = trans->x;
        f32 y = trans->y;
        host->mStartTrans.z = trans->z;
        host->mStartTrans.x = transX;
        host->mStartTrans.y = y;
    }
    s32 moveFrame = host->calcMoveFrame(host->mStartTrans);
    f32 rate = al::calcNerveEaseInRate(host, moveFrame);
    sead::Vector3f* nextKeyTrans = &al::getNextKeyTrans(host->mKeyPoseKeeper);
    al::lerpVec(al::getTransPtr(host), host->mStartTrans, *nextKeyTrans, rate);
    if (!al::isStep(host, moveFrame) && (!host->mIsStopAtPlayer || 0x3F866666 <= bits(host->mPlayerRateOnBody))) return;
    host->mKeyPoseKeeper->next();
    al::setNerve(host, &sUtsuboNrvAttackEnd);
}

void UtsuboNrvReturnWait::execute(al::NerveKeeper* a1)
{
    Utsubo* host = (Utsubo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    s32 waitFrame = al::getCurrentKeyArg2(host->mKeyPoseKeeper);
    if (waitFrame < 0) waitFrame = 0x3C;
    if (!al::isGreaterEqualStep(host, waitFrame)) return;
    al::setNerve(host, &sUtsuboNrvReturn);
}

void UtsuboNrvReturnEnd::execute(al::NerveKeeper* a1)
{
    Utsubo* host = (Utsubo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "ReturnEnd");
    if (!al::isActionEnd(host)) return;
    if (al::getCurrentKeyArg2(host->mKeyPoseKeeper) == 0) {
        al::setNerve(host, &sUtsuboNrvAttackSign);
        return;
    }
    al::setNerve(host, &sUtsuboNrvWait);
}

void UtsuboNrvAttackEnd::execute(al::NerveKeeper* a1)
{
    Utsubo* host = (Utsubo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackEnd");
    if (!al::isActionEnd(host)) return;
    if (al::getCurrentKeyArg2(host->mKeyPoseKeeper) == 0) {
        al::setNerve(host, &sUtsuboNrvReturn);
        return;
    }
    al::setNerve(host, &sUtsuboNrvReturnWait);
}

void UtsuboNrvStandBy::execute(al::NerveKeeper* a1)
{
    Utsubo* host = (Utsubo*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

bool isHitFromAbove(al::LiveActor* actor, al::HitSensor* other, al::HitSensor* self)
{
    s32 vectors[18];
    al::calcFrontDirByQuat((sead::Vector3f*)vectors, actor);
    s32 x5 = bits(other->mPosition.x);
    s32 y = bits(other->mPosition.y);
    field<s32>(vectors, 0x1C) = bits(other->mPosition.z);
    field<s32>(vectors, 0x14) = x5;
    field<s32>(vectors, 0x18) = y;
    ((sead::Vector3f*)((s32)vectors + 0x14))->setSub(*(sead::Vector3f*)((s32)vectors + 0x14), self->mPosition);
    if (!al::normalizeOrZero((sead::Vector3f*)((s32)vectors + 0x14))) {
        sead::Vector3f* gravity = &al::getGravity(actor);
        f32 x18 = -gravity->z;
        f32 x19 = -gravity->y;
        field<f32>(vectors, 0x20) = -gravity->x;
        field<f32>(vectors, 0x24) = x19;
        field<f32>(vectors, 0x28) = x18;
        if (!al::isParallelDirection(*(sead::Vector3f*)vectors, *(sead::Vector3f*)((s32)vectors + 32), 0.01f)) {
            sead::Vector3f* gravity2 = &al::getGravity(actor);
            f32 x27 = -gravity2->y;
            f32 x28 = -gravity2->z;
            field<f32>(vectors, 0x2C) = -gravity2->x;
            field<f32>(vectors, 0x30) = x27;
            field<f32>(vectors, 0x34) = x28;
            al::verticalizeVec((sead::Vector3f*)((s32)vectors + 0x38), *(sead::Vector3f*)((s32)vectors + 0x2C), *(sead::Vector3f*)vectors);
            if (al::normalizeOrZero((sead::Vector3f*)((s32)vectors + 0x38))) return false;
            al::verticalizeVec((sead::Vector3f*)((s32)vectors + 0x14), *(sead::Vector3f*)((s32)vectors + 0x38), *(sead::Vector3f*)((s32)vectors + 0x14));
            sead::Vector3f* gravity3 = &al::getGravity(actor);
            if (-(gravity3->z * field<f32>(vectors, 0x1C) + (gravity3->x * field<f32>(vectors, 0x14) + gravity3->y * field<f32>(vectors, 0x18))) <= 0.34202015f) return false;
        } else if (field<f32>(vectors, 0x0) * field<f32>(vectors, 0x14) + field<f32>(vectors, 0x4) * field<f32>(vectors, 0x18) + field<f32>(vectors, 0x8) * field<f32>(vectors, 0x1C) <= 0.34202015f) {
            return false;
        }
        return true;
    }
    return false;
}
