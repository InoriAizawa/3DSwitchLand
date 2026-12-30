#include "Enemy/GororiParts.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/Gorori.hpp"
#include "Enemy/GororiGenerator.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/Collider.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Collision/ColliderCheckPos.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/Collision/TriangleNotFloor.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GororiNrvBreak.hpp"
#include "Library/Nerve/GororiNrvDisappear.hpp"
#include "Library/Nerve/GororiNrvHold.hpp"
#include "Library/Nerve/GororiNrvMove.hpp"
#include "Library/Nerve/GororiNrvPrepare.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool GororiGenerator::tryAddCoin()
{
    s32 v;
    s32 appearedCoinNum = mAppearedCoinNum;
    if (appearedCoinNum < 3) {
        mAppearedCoinNum = appearedCoinNum + 1;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void GororiGenerator::stop()
{
    mIsRequestStop = true;
    mIsRequestStart = false;
}

void GororiGenerator::start()
{
    mIsRequestStart = true;
    mIsRequestStop = false;
}

bool al::isMsg48(u32 msg)
{
    return (s32)msg == 0x30 ? 1 : 0;
}

bool al::sendMsg48(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x30, sender, receiver);
}

sead::Vector3f* al::isMsg49(u32 a1)
{
    return (s32)a1 == 0x31 ? (sead::Vector3f*)1 : NULL;
}

s32 al::sendMsg49(al::HitSensor* a1, al::HitSensor* a2)
{
    al::LiveActor* parentActor = a1->mParentActor;
    return parentActor->receiveMsg(0x31, a2, a1);
}

s32 al::sendMsgGororiAttack(al::HitSensor* a1, al::HitSensor* a2)
{
    al::LiveActor* parentActor = a1->mParentActor;
    return parentActor->receiveMsg(0x2E, a2, a1);
}

s32 al::sendMsgGororiBigAttack(al::HitSensor* a1, al::HitSensor* a2)
{
    al::LiveActor* parentActor = a1->mParentActor;
    return parentActor->receiveMsg(0x2F, a2, a1);
}

void Gorori::startBreak()
{
    sead::Vector3f upDir;
    sead::Vector3f frontDir;
    al::setVelocityZero(this);
    al::offCollide(this);
    al::LiveActor* breakModel = mBreakModel;
    breakModel->appear();
    al::calcFrontDir(&frontDir, this);
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x17 = -gravity->y;
    f32 x18 = -gravity->z;
    upDir.x = -gravity->x;
    upDir.y = x17;
    upDir.z = x18;
    al::makeQuatUpFront(al::getQuatPtr(mBreakModel), upDir, frontDir);
    al::startHitReactionBreak(this);
    al::invalidateHitSensors(this);
    al::setNerve(this, &sGororiNrvBreak);
}

bool rp::isGeneratedByParent(const al::ActorInitInfo& info)
{
    s32 b18;
    s32 generateParent = -1;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&b18, "GenerateParent")) {
        s32 v3 = b18;
        if (v3 != -1) generateParent = v3;
    }
    return (generateParent >> 0x1F) + 1;
}

void al::setVelocityY(al::LiveActor* actor, f32 y)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    field<f32>(vcall<s32>(poseKeeper, 0x20), 0x4) = y;
}

bool al::sendMsg44(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x2C, sender, receiver);
}

Gorori::Gorori(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mSpeed = 8.0f;
    mBreakModel = NULL;
    void* p = operator new(8);
    if (p) {
        field<s32>(p, 0x4) = (s32)&al::isNotFloorTriangle;
        field<s32>(p, 0x0) = (s32)data_003D6DF0;
    }
    mGenerator = NULL;
    mReflectTimer = 0;
    mFilterStep = 0;
    mIsOnGround = true;
    mIsEmitMoveEffect = false;
    mTriangleFilter = (al::TriangleFilterBase*)p;
    mTimeInAir = 0;
    nn::math::MTX34Copy(&mMoveEffectMtx, &sIdentityMatrix34);
    nn::math::MTX34Copy(&mLandEffectMtx, &sIdentityMatrix34);
    mIsBig = false;
    mReflectCount = 0;
    mIsReflected = false;
    mIsStartLaunchReaction = true;
    mHoldMtx = NULL;
    mHoldOffset = NULL;
}

void Gorori::appearCountUpCoin()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f offsetBig;
    sead::Vector3f coinTransBig;
    sead::Vector3f vector2;
    sead::Vector3f offset;
    sead::Vector3f coinTrans;
    sead::Vector3f vector;
    GororiGenerator* generator = mGenerator;
    if (generator && generator->tryAddCoin()) {
        if (!al::isEqualString(al::getModelName(this), "GororiBig")) {
            sead::Vector3f* vector3f = &al::getTrans(this);
            vector.setMul(al::getGravity(this), 150.0f);
            offset = vector;
            vector2.setSub(*vector3f, offset);
            coinTrans = vector2;
            rp::appearCountUpCoin(mGenerator, coinTrans);
            return;
        }
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        vector3.setMul(al::getGravity(this), 200.0f);
        offsetBig = vector3;
        vector4.setSub(*vector3f2, offsetBig);
        coinTransBig = vector4;
        rp::appearCountUpCoinThreeThunk(mGenerator, coinTransBig);
    }
}

bool Gorori::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f upDir;
    s32 isReceived;
    if (!mFlags.mIsDead && !al::isNerve(this, &sGororiNrvDisappear) && !al::isNerve(this, &sGororiNrvBreak) && !al::isNerve(this, &sGororiNrvPrepare)) {
        if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsg9(msg) && !al::isMsgPlayerStatueTouch(msg)) {
            if (!al::isMsgPlayerBoomerangBreak(msg) && !al::isMsgKickKouraBreak(msg)) {
                if (!al::isMsg48(msg)) {
                    isReceived = (s32)al::isMsg49(msg);
                    if (isReceived == 0) return isReceived;
                    if (!al::isEqualString(al::getModelName(this), "GororiBig")) {
                        if (mGenerator) {
                            sead::Vector3f* gravity = &al::getGravity(this);
                            f32 x17 = -gravity->y;
                            f32 x18 = -gravity->z;
                            upDir.x = -gravity->x;
                            upDir.y = x17;
                            upDir.z = x18;
                            sead::Vector3f* vector3f2 = &al::getTrans(this);
                            rp::appearPopCoin(mGenerator, *vector3f2, upDir, false);
                        }
                        startBreak();
                        return false;
                    }
                } else if (al::isEqualString(al::getModelName(this), "GororiBig")) {
                    return false;
                }
                reflectOtherGorori(self, other, 0.9f);
                return true;
            }
        } else {
            al::startHitReactionBlowHitDirect(this, other, self);
            appearCountUpCoin();
            startBreak();
            if (al::isMsgPlayerInvincibleAttack(msg)) return false;
        }
        isReceived = 1;
        return isReceived;
    }
    return false;
}

// Turns the rock by the way it moved and keeps the place of the dust under it.
void Gorori::updateRoll(bool isOnGround)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f moveDir;
    sead::Vector3f groundNormal;
    sead::Vector3f radiusOffset;
    sead::Vector3f velocity;
    sead::Vector3f vector;
    sead::Vector3f effectTrans;
    sead::Vector3f up;
    sead::Vector3f moment;
    f32 y;
    f32 radius;
    if (!isOnGround) {
        sead::Vector3f* vector3f = &al::getGravity(this);
        f32 x5 = -vector3f->x;
        f32 x6 = -vector3f->y;
        up.z = -vector3f->z;
        up.x = x5;
        up.y = x6;
    } else {
        sead::Vector3f* vector3f2 = &al::getOnGroundNormal(this, 0);
        f32 x9 = vector3f2->x;
        y = vector3f2->y;
        up.z = vector3f2->z;
        up.x = x9;
        up.y = y;
        sead::Vector3f* vector3f3 = &al::getOnGroundNormal(this, 0);
        f32 x12 = vector3f3->x;
        f32 y2 = vector3f3->y;
        groundNormal.z = vector3f3->z;
        groundNormal.x = x12;
        groundNormal.y = y2;
        sead::Vector3f* vector3f4 = &al::getVelocity(this);
        f32 x17 = vector3f4->x;
        f32 y3 = vector3f4->y;
        moveDir.z = vector3f4->z;
        moveDir.x = x17;
        moveDir.y = y3;
        if (al::normalizeOrZero(&moveDir)) {
            moveDir.x = mMoveEffectMtx.m[0][2];
            moveDir.y = mMoveEffectMtx.m[1][2];
            moveDir.z = mMoveEffectMtx.m[2][2];
        }
        if (!al::isParallelDirection(groundNormal, moveDir, 0.01f)) {
            sead::Vector3f* vector3f5 = &al::getTrans(this);
            vector.setMul(groundNormal, al::getSensorRadius(this));
            radiusOffset = vector;
            vector2.setSub(*vector3f5, radiusOffset);
            effectTrans = vector2;
            al::makeMtxUpSidePos(&mMoveEffectMtx, groundNormal, moveDir, effectTrans);
        }
    }
    if (al::isEqualString(al::getModelName(this), "GororiBig")) {
        radius = 150.0f;
    } else {
        radius = 75.0f;
    }
    vector3.setMul(al::getVelocity(this), 1.0f);
    velocity = vector3;
    al::calcMomentRollBall(&moment, velocity, up, radius);
    sead::Quatf* quat = al::getQuatPtr(this);
    al::rotateQuatMoment(quat, *quat, moment);
}

void Gorori::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    s32 isMsgSent;
    f32 attackRadius;
    s32 isAttackSent;
    if (al::isSensorPlayer(other)) {
        if (al::isEqualString(al::getModelName(this), "GororiBig")) {
            attackRadius = 135.0f;
        } else {
            attackRadius = 60.0f;
        }
        f32 x42 = self->mPosition.x - other->mPosition.x;
        f32 x43 = self->mPosition.y - other->mPosition.y;
        f32 x44 = self->mPosition.z - other->mPosition.z;
        if (__builtin_sqrtf(x42 * x42 + x43 * x43 + x44 * x44) < other->mRadius + attackRadius) {
            if ((al::isNerve(this, &sGororiNrvPrepare) || al::isNerve(this, &sGororiNrvMove)) && al::sendMsgEnemyAttack(other, self)) return;
            al::sendMsg42(other, self);
        }
        al::sendMsg44(other, self);
        return;
    }
    if (al::isNerve(this, &sGororiNrvMove)) {
        if (!al::sendMsgEnemyAttack(other, self)) {
            if (!al::isEqualString(al::getModelName(this), "GororiBig")) {
                isAttackSent = al::sendMsgGororiAttack(other, self);
            } else {
                isAttackSent = al::sendMsgGororiBigAttack(other, self);
            }
            if (isAttackSent == 0) {
                if (!al::isEqualString(al::getModelName(this), "GororiBig")) {
                    isMsgSent = al::sendMsg48(other, self);
                } else {
                    isMsgSent = al::sendMsg49(other, self);
                }
                if (isMsgSent != 0) goto L83;
                al::sendMsg41(other, self);
                return;
            }
            mReflectTimer = 3;
        }
        al::startHitReaction(this, "\223\107\220\201\202\253\224\362\202\316\202\265" /* 敵吹き飛ばし */, self, other);
        return;
    }
    if (!al::isNerve(this, &sGororiNrvPrepare) || !al::sendMsg42(other, self)) return;
L83:;
    mReflectTimer = 3;
}

void Gorori::updateEffect(bool isOnGround, f32 playerDistanceSquared)
{
    sead::Vector3f vector2;
    sead::Vector3f radiusOffset;
    sead::Vector3f groundNormal;
    sead::Vector3f moveDir;
    sead::Vector3f effectTrans;
    sead::Vector3f vector;
    if (mTimeInAir > 6 && isOnGround) {
        sead::Vector3f* vector3f = &al::getOnGroundNormal(this, 0);
        f32 x3 = vector3f->x;
        f32 y = vector3f->y;
        groundNormal.z = vector3f->z;
        groundNormal.x = x3;
        groundNormal.y = y;
        sead::Vector3f* vector3f2 = &al::getVelocity(this);
        f32 x8 = vector3f2->x;
        f32 y2 = vector3f2->y;
        moveDir.z = vector3f2->z;
        moveDir.x = x8;
        moveDir.y = y2;
        if (al::normalizeOrZero(&moveDir)) {
            moveDir.x = mLandEffectMtx.m[0][2];
            moveDir.y = mLandEffectMtx.m[1][2];
            moveDir.z = mLandEffectMtx.m[2][2];
        }
        if (!al::isParallelDirection(groundNormal, moveDir, 0.01f)) {
            sead::Vector3f* vector3f3 = &al::getTrans(this);
            vector.setMul(groundNormal, al::getSensorRadius(this));
            radiusOffset = vector;
            vector2.setSub(*vector3f3, radiusOffset);
            effectTrans = vector2;
            al::makeMtxUpSidePos(&mLandEffectMtx, groundNormal, moveDir, effectTrans);
        }
        al::emitEffect(&((al::IUseEffectKeeper&)*this), "Land", NULL);
    }
    if (!mIsEmitMoveEffect) {
        if (isOnGround && mTimeInAir <= 0) {
            al::emitEffect(&((al::IUseEffectKeeper&)*this), "Move", NULL);
            mIsEmitMoveEffect = true;
        }
    } else if (mTimeInAir > 6 || playerDistanceSquared > 4000000.0f) {
        al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "Move");
        mIsEmitMoveEffect = false;
    }
}

void Gorori::updateVelocity(bool isOnGround)
{
    sead::Vector3f accel;
    sead::Vector3f horizontalVel;
    sead::Vector3f wallNormal;
    sead::Vector3f verticalVel;
    s32 isAttackedWall;
    s32 v10;
    s32 isBig = al::isEqualString(al::getModelName(this), "GororiBig");
    al::Collider* collider = mCollider;
    s32 isAttackedFloor = 0;
    if (0.0f <= collider->mWallDepth && (collider->mFlags & 16) != 0) {
        al::HitSensor* wallSensor = al::getConnectedSensor(collider->mWallHitInfo);
        if (wallSensor) {
            if (isBig == 0) {
                isAttackedWall = al::sendMsgGororiAttack(wallSensor, al::getHitSensor(this, NULL));
            } else {
                isAttackedWall = al::sendMsgGororiBigAttack(wallSensor, al::getHitSensor(this, NULL));
            }
            if (isAttackedWall != 0) return;
        }
    }
    al::Collider* collider2 = mCollider;
    if (collider2->mFloorDepth >= 0.0f) {
        al::HitSensor* floorSensor = al::getConnectedSensor(collider2->mFloorHitInfo);
        if (!floorSensor) goto L45;
        if (isBig == 0) {
            v10 = al::sendMsgGororiAttack(floorSensor, al::getHitSensor(this, NULL));
        } else {
            v10 = al::sendMsgGororiBigAttack(floorSensor, al::getHitSensor(this, NULL));
        }
        isAttackedFloor = v10;
    }
    if (isAttackedFloor != 0) return;
L45:;
    al::Collider* collider3 = mCollider;
    if (0.0f <= collider3->mWallDepth && (collider3->mFlags & 16) != 0) {
        collider3->mWallHitInfo.calcFixVectorNormal(&wallNormal, NULL);
        sead::Vector3f* vector3f = &al::getVelocity(this);
        if (0.0f > vector3f->x * wallNormal.x + vector3f->y * wallNormal.y + vector3f->z * wallNormal.z && reflectWall(wallNormal, *al::getCollidedWallPos(this), 0.92f)) return;
    }
    sead::Vector3f* gravity = &al::getGravity(this);
    al::isEqualString(al::getModelName(this), "GororiBig");
    f32 friction = 1.0f;
    if (al::isOnGround_002684F8(this, 0)) friction = 0.7f;
    sead::Vector3f* vector3f3 = &al::getVelocity(this);
    al::verticalizeVec(&horizontalVel, *gravity, *vector3f3);
    al::parallelizeVec(&verticalVel, *gravity, *vector3f3);
    horizontalVel.setMulAdd(friction, verticalVel, horizontalVel);
    al::setVelocity(this, horizontalVel);
    if (!isOnGround) {
        al::isEqualString(al::getModelName(this), "GororiBig");
        al::scaleVelocity(this, 1.0f);
        al::isEqualString(al::getModelName(this), "GororiBig");
        al::addVelocityToGravity(this, 1.2f);
        return;
    }
    accel = *gravity;
    al::isEqualString(al::getModelName(this), "GororiBig");
    accel.setMul(accel, 1.0f);
    al::verticalizeVec(&accel, al::getOnGroundNormal(this, 0), accel);
    al::addVelocityLimit(this, accel, mSpeed);
}

void Gorori::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    f32 speedArg;
    s32 string[2];
    al::initActorPoseTQSV(this);
    objectName = NULL;
    const char* archiveName = "Gorori";
    if (al::tryGetObjectName(&objectName, info) && (al::isEqualString(objectName, "GororiBigGenerator") || al::isEqualString(objectName, "GororiBigGeneratorAir"))) archiveName = "GororiBig";
    if (mIsBig) archiveName = "GororiBig";
    new (((sead::SafeString*)string)) sead::SafeString(archiveName);
    al::initActorWithArchiveName(this, info, (*(sead::SafeString*)string), NULL);
    if (al::isPlaced(info)) {
        al::tryGetArg0(&speedArg, info);
        mSpeed = (f32)toInt(speedArg);
        f32 radius = al::getSensorRadius(this);
        mFilterStep = toInt(radius * 2.0f / mSpeed);
    }
    mBreakModel = al::createBreakModel(this, info, NULL, "Break");
    al::initNerve(this, &sGororiNrvPrepare, 0);
    if (!al::isEqualString(al::getModelName(this), "GororiBig")) {
        rp::initItemCoin(this, info, 1);
    } else {
        rp::initItemCountUpCoin(this, info, 3);
    }
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "Move", &mMoveEffectMtx);
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "Land", &mLandEffectMtx);
    makeActorAppeared();
    al::offCollide(this);
    al::hideShadow(this);
}

void Gorori::appear()
{
    al::isNerve(this, &sGororiNrvMove);
    al::invalidateHitSensors(this);
    al::setVelocityZero(this);
    mIsOnGround = true;
    mIsEmitMoveEffect = false;
    mReflectCount = 0;
    mIsReflected = false;
    mIsStartLaunchReaction = true;
    al::setNerve(this, &sGororiNrvPrepare);
    al::LiveActor::appear();
}

void GororiNrvMove::execute(al::NerveKeeper* a1)
{
    ((Gorori*)a1->mHost)->exeMove();
}

void GororiNrvHold::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f rotateRadian;
    sead::Vector3f vector;
    sead::Matrix34f rotateMtx;
    sead::Matrix34f offsetMtx;
    sead::Matrix34f localMtx;
    sead::Matrix34f holdMtx;
    Gorori* gorori = (Gorori*)a1->mHost;
    f32 x = sGororiHoldRotateDegree.y * 0.017453292f;
    f32 x2 = sGororiHoldRotateDegree.z * 0.017453292f;
    rotateRadian.x = sGororiHoldRotateDegree.x * 0.017453292f;
    rotateRadian.y = x;
    rotateRadian.z = x2;
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    al::makeMtxRT(&rotateMtx, rotateRadian, vector);
    vector2.x = 0.0f;
    vector2.y = 0.0f;
    vector2.z = 0.0f;
    al::makeMtxRT(&offsetMtx, vector2, *gorori->mHoldOffset);
    al::multMtx(&localMtx, offsetMtx, rotateMtx);
    al::multMtx(&holdMtx, *gorori->mHoldMtx, localMtx);
    al::updatePoseMtx(gorori, &holdMtx);
}

// Two rocks that hit each other swap their speeds.
bool Gorori::reflectOtherGorori(al::HitSensor* self, al::HitSensor* other, f32 rate)
{
    sead::Vector3f otherVelocity;
    sead::Vector3f velocity;
    s32 isReflected;
    s32 reflectTimer = mReflectTimer;
    mIsReflected = true;
    if (reflectTimer > 0) {
        isReflected = 0;
    } else {
        mReflectTimer = 3;
        sead::Vector3f* vector3f = &al::getVelocity(this);
        f32 x5 = vector3f->x;
        f32 y = vector3f->y;
        velocity.z = vector3f->z;
        velocity.x = x5;
        velocity.y = y;
        al::LiveActor* otherActor = other->mParentActor;
        sead::Vector3f* vector3f2 = &al::getVelocity(otherActor);
        f32 x10 = vector3f2->x;
        f32 y2 = vector3f2->y;
        otherVelocity.z = vector3f2->z;
        otherVelocity.x = x10;
        otherVelocity.y = y2;
        velocity.setMul(velocity, rate);
        otherVelocity.setMul(otherVelocity, rate);
        al::setVelocity(this, otherVelocity);
        al::setVelocity(otherActor, velocity);
        al::startHitReaction(this, "\203\123\203\215\203\212\223\257\216\155\224\275\216\313" /* ゴロリ同士反射 */, self, other);
        isReflected = 1;
    }
    return isReflected;
}

bool Gorori::reflectWall(const sead::Vector3f& normal, const sead::Vector3f& hitPos, f32 rate)
{
    sead::Vector3f wallNormal;
    sead::Vector3f normalVelocity;
    sead::Vector3f velocity;
    s32 isReflected;
    f32 z;
    f32 x = normal.x;
    f32 y = normal.y;
    wallNormal.z = normal.z;
    wallNormal.x = x;
    wallNormal.y = y;
    al::verticalizeVec(&wallNormal, al::getGravity(this), wallNormal);
    if (al::normalizeOrZero(&wallNormal)) {
        isReflected = 0;
    } else {
        al::parallelizeVec(&normalVelocity, wallNormal, al::getVelocity(this));
        f32 x22 = normalVelocity.x;
        f32 y2 = normalVelocity.y;
        z = normalVelocity.z;
        al::startSeByNameWithVolume(&((al::IUseAudioKeeper&)*this), "SeEmGororiHit", __builtin_sqrtf(x22 * x22 + y2 * y2 + z * z) * 0.06666667f);
        al::startHitReaction(this, "\225\307\224\275\216\313" /* 壁反射 */, (sead::Vector3f*)&hitPos);
        sead::Vector3f* vector3f = &al::getVelocity(this);
        f32 x35 = vector3f->x;
        f32 y3 = vector3f->y;
        velocity.z = vector3f->z;
        velocity.x = x35;
        velocity.y = y3;
        al::reboundVecRestrict(&velocity, wallNormal, 1.0f, 0.0f);
        velocity.setMul(velocity, rate);
        al::setVelocity(this, velocity);
        isReflected = 1;
    }
    return isReflected;
}

void GororiNrvDisappear::execute(al::NerveKeeper* a1)
{
    Gorori* host = (Gorori*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::offCollide(host);
        al::setVelocityZero(host);
        al::tryStartAction(host, "DisAppear");
    }
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void GororiNrvBreak::execute(al::NerveKeeper* a1)
{
    Gorori* host = (Gorori*)a1->mHost;
    if (!al::isStep(host, 1)) return;
    host->kill();
}

void GororiNrvPrepare::execute(al::NerveKeeper* a1)
{
    Gorori* host = (Gorori*)a1->mHost;
    al::setVelocityZero(host);
    if (al::isFirstStep(host)) {
        al::hideShadow(host);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeEmGororiPrepare");
        al::setColliderFilterTriangle(host, host->mTriangleFilter);
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGororiNrvMove);
}
