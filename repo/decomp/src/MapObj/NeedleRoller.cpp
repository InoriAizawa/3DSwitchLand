#include "MapObj/NeedleRoller.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NeedleRollerNrvFreeMove.hpp"
#include "Library/Nerve/NeedleRollerNrvMove.hpp"
#include "Library/Nerve/NeedleRollerNrvWait.hpp"
#include "Library/Nerve/NeedleTrapNrvDelay.hpp"
#include "Library/Nerve/NeedleTrapNrvSwitchWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NeedleTrap.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void NeedleTrap::startBySwitch()
{
    if (!al::isNerve(this, &sNeedleTrapNrvSwitchWait)) return;
    al::setNerve(this, &sNeedleTrapNrvDelay);
}

bool NeedleRoller::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if ((!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerInvincibleTouch(msg) && !al::isMsg9(msg) && !al::isMsgPlayerStatueTouch(msg)) || !al::isHitCylinderSensor(other, self, mSideDir, 30.0f)) {
        if (!al::isMsgKickKouraBreak(msg) && !al::isMsgPlayerBoomerangBreak(msg)) {
            isReceived = al::isMsgPlayerFireBallAttack(msg);
            if (!isReceived) return isReceived;
            isReceived = al::isHitCylinderSensor(other, self, mSideDir, 30.0f);
            if (!isReceived) return isReceived;
            rp::startHitReactionAttackerByMsg(msg, self, other);
        } else if (!al::isSensorCollisionParts(self)) {
            return al::isHitCylinderSensor(other, self, mSideDir, 30.0f);
        }
    } else {
        al::startHitReactionBreak(this);
        rp::appearCountUpCoin(this, al::getTrans(this));
        kill();
    }
    isReceived = true;
    return isReceived;
}

void NeedleRollerNrvFreeMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f moveDir;
    NeedleRoller* host = (NeedleRoller*)a1->mHost;
    host->mMtxConnector->multVec(&moveDir, host->mMoveDir);
    f32 speed = host->mSpeed;
    f32 absSpeed = speed;
    if (!(speed > 0.0f)) absSpeed = -absSpeed;
    f32 y = moveDir.y;
    s32 isSlowBefore = absSpeed < 3.0f ? 1 : 0;
    const char* p = (const char*)(s32)0xBD4CCCCD;
    if (y > 0.05f) {
        speed -= 0.5f;
        host->mSpeed = speed;
    }
    if ((u32)bits(moveDir.y) > (u32)(s32)p) {
        speed += 0.5f;
        host->mSpeed = speed;
    }
    f32 newSpeed = speed * 0.95f;
    f32 moveDistance = host->mMoveDistance;
    f32 minDistance = host->mMinDistance;
    host->mSpeed = newSpeed;
    host->mMoveDistance = moveDistance + newSpeed;
    if (moveDistance + newSpeed < minDistance) {
        host->mMoveDistance = minDistance;
        if (newSpeed < 0.0f) {
            f32 reboundSpeed = newSpeed * -0.6f;
            host->mSpeed = reboundSpeed;
            f32 hitVolume = reboundSpeed * 0.2f;
            if (!(hitVolume > 0.0f)) hitVolume = -hitVolume;
            if (hitVolume > 0.3f) al::setSeVolume((al::SoundVolumeControl*)al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeOjNeedleRollerHit"), hitVolume);
        }
    }
    f32 maxDistance = host->mMaxDistance;
    if (host->mMoveDistance > maxDistance) {
        f32 speed2 = host->mSpeed;
        host->mMoveDistance = maxDistance;
        if (speed2 > 0.0f) {
            f32 reboundSpeed2 = speed2 * -0.6f;
            host->mSpeed = reboundSpeed2;
            f32 hitVolume2 = reboundSpeed2 * 0.2f;
            if (!(hitVolume2 > 0.0f)) hitVolume2 = -hitVolume2;
            if (hitVolume2 > 0.3f) al::setSeVolume((al::SoundVolumeControl*)al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeOjNeedleRollerHit"), hitVolume2);
        }
    }
    f32 speed3 = host->mSpeed;
    if (!(speed3 > 0.0f)) speed3 = -speed3;
    s32 isSlow = speed3 < 3.0f ? 1 : 0;
    if (isSlowBefore == isSlow) {
        if (isSlow != 0) return;
    } else {
        if (isSlow != 0) p = "Wait";
        if (isSlow != 0) {
            al::tryStartAction(host, p);
            return;
        }
        al::tryStartAction(host, "Ground");
    }
    f32 speed4 = host->mSpeed;
    f32 absSpeed2 = speed4;
    if (!(speed4 > 0.0f)) {
        speed4 = -speed4;
        absSpeed2 = -absSpeed2;
    }
    f32 rollVolume = absSpeed2 * 0.16666667f;
    f32 rollPitch = 0.2f + speed4 * 0.09090909f;
    if (rollVolume > 0.3f) {
        al::Se* rollSound = al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvNeedleRollerMove", 2);
        al::setSeVolume((al::SoundVolumeControl*)rollSound, rollVolume);
        rollSound->mTempoRatio = rollPitch;
    }
}

void NeedleRoller::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isHitCylinderSensor(other, self, mSideDir, 30.0f)) return;
    al::sendMsgEnemyAttack(other, self);
}

void NeedleRoller::initAfterPlacement()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f startOffset;
    sead::Vector3f up;
    sead::Vector3f arrowStart;
    sead::Vector3f arrow;
    sead::Vector3f vector;
    mMtxConnector = new al::MtxConnector();
    al::calcUpDirByQuat(&up, this);
    vector.setMul(up, -150.0f);
    arrow = vector;
    sead::Vector3f* trans = &al::getTrans(this);
    vector2.setMul(up, 50.0f);
    startOffset = vector2;
    vector3.setAdd(*trans, startOffset);
    arrowStart = vector3;
    al::attachMtxConnectorToCollision(mMtxConnector, this, arrowStart, arrow);
}

void NeedleRoller::init(const al::ActorInitInfo& info)
{
    sead::Vector3f toNextKey;
    f32 shadowLength;
    sead::Vector3f shadowSize;
    al::initActorWithArchiveName(this, info, "NeedleRoller", NULL);
    sead::Quatf* quat = &al::getQuat(this);
    f32 w = quat->w;
    f32 y = quat->y;
    f32 z = quat->z;
    mInitQuat.x = quat->x;
    mInitQuat.w = w;
    mInitQuat.y = y;
    mInitQuat.z = z;
    mKeyPoseKeeper = al::createKeyPoseKeeper(info);
    sead::Vector3f* trans = &al::getTrans(this);
    f32 x13 = trans->x;
    f32 y2 = trans->y;
    mInitTrans.z = trans->z;
    mInitTrans.x = x13;
    mInitTrans.y = y2;
    al::calcFrontDirByQuat(&mMoveDir, this);
    al::calcSideDirByQuat(&mSideDir, this);
    al::initJointLocalXRotator(this, &mRotateX, "NeedleRoller");
    sead::Vector3f* nextKeyTrans = &al::getNextKeyTrans(mKeyPoseKeeper);
    toNextKey.setSub(*nextKeyTrans, al::getTrans(this));
    f32 keyDistance = toNextKey.x * mMoveDir.x + toNextKey.y * mMoveDir.y + toNextKey.z * mMoveDir.z;
    if (keyDistance < 0.0f) {
        mMinDistance = keyDistance;
        mMaxDistance = 0.0f;
    }
    if (!(keyDistance < 0.0f)) {
        mMaxDistance = keyDistance;
        mMinDistance = 0.0f;
    }
    if (!al::isObjectName(info, "NeedleRollerFreeMove")) {
        al::initNerve(this, &sNeedleRollerNrvWait, 0);
        mSpeed = 8.0f;
        al::tryGetArg0(&mSpeed, info);
    } else {
        al::initNerve(this, &sNeedleRollerNrvFreeMove, 0);
        al::tryStartAction(this, "Wait");
    }
    shadowLength = -1.0f;
    if (al::tryGetArg7(&shadowLength, info)) {
        sead::Vector3f* currentShadowSize = al::getShadowSize(this, 0);
        f32 x45 = currentShadowSize->x;
        f32 y3 = currentShadowSize->y;
        shadowSize.z = currentShadowSize->z;
        shadowSize.x = x45;
        shadowSize.y = y3;
        shadowSize.y = shadowLength;
        al::setShadowSize(this, shadowSize, 0);
    }
    rp::initItemCountUpCoin(this, info, 1);
    makeActorAppeared();
}

void NeedleRoller::control()
{
    mRotateX = al::modf(mMoveDistance * 0.02f * 57.295776f + 360.0f, 360.0f);
    sead::Vector3f* transPtr = al::getTransPtr(this);
    transPtr->setMulAdd(mMoveDistance, mMoveDir, mInitTrans);
    al::setQuat(this, mInitQuat);
    al::connectPoseQT(this, mMtxConnector);
}

NeedleRoller::NeedleRoller(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMtxConnector = NULL;
    mKeyPoseKeeper = NULL;
    mInitTrans = *&sead::Vector3f::zero;
    mMoveDir = *&sead::Vector3f::ez;
    mSideDir = *&sead::Vector3f::ex;
    mMoveDistance = 0.0f;
    mMinDistance = 0.0f;
    mMaxDistance = 0.0f;
    mSpeed = 0.0f;
    mRotateX = 0.0f;
}

void al::MtxConnector::multVec(sead::Vector3f* out, const sead::Vector3f& vec)
{
    sead::Matrix34f worldMtx;
    f32 y;
    f32 z;
    sead::Matrix34f* parentMtx = mParentMtx;
    if (!parentMtx) {
        y = vec.y;
        z = vec.z;
        out->x = vec.x;
        out->y = y;
        out->z = z;
        return;
    }
    al::multMtx(&worldMtx, *parentMtx, mBaseMtx);
    worldMtx.m[0][3] = sead::Vector3f::zero.x;
    worldMtx.m[1][3] = sead::Vector3f::zero.y;
    worldMtx.m[2][3] = sead::Vector3f::zero.z;
    transformVector(out, &worldMtx, (sead::Vector3f*)&vec);
}

void NeedleRollerNrvMove::execute(al::NerveKeeper* a1)
{
    f32 limitDistance;
    NeedleRoller* host = (NeedleRoller*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Ground");
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvNeedleRollerMove", 2)->mTempoRatio = 0.7f;
    f32 speed = host->mSpeed;
    f32 newDistance = host->mMoveDistance + speed;
    host->mMoveDistance = newDistance;
    if (!(speed > 0.0f)) {
        limitDistance = host->mMinDistance;
        if (!(newDistance < limitDistance)) return;
    } else {
        limitDistance = host->mMaxDistance;
        if (!(newDistance > limitDistance)) return;
    }
    host->mMoveDistance = limitDistance;
    host->mSpeed = -speed;
    al::setNerve(host, &sNeedleRollerNrvWait);
    al::startHitReactionEnd(host);
}

void NeedleRollerNrvWait::execute(al::NerveKeeper* a1)
{
    NeedleRoller* host = (NeedleRoller*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterEqualStep(host, 0xA)) return;
    al::setNerve(host, &sNeedleRollerNrvMove);
}
