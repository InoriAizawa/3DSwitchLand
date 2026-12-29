#include "MapObj/Pole.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Input/PadHoldDown.hpp"
#include "Input/PadHoldUp.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Layout/DualWipe.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorSensingArea.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/PoleNrvBindStart.hpp"
#include "Library/Nerve/PoleNrvBindWait.hpp"
#include "Library/Nerve/PoleNrvClimb.hpp"
#include "Library/Nerve/PoleNrvFall.hpp"
#include "Library/Nerve/PoleNrvJump.hpp"
#include "Library/Nerve/PoleNrvTurnLeft.hpp"
#include "Library/Nerve/PoleNrvTurnRight.hpp"
#include "Library/Nerve/PoleNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "MapObj/PoleFall.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"
#include "Util/PlayerConditionUtil.hpp"

void PoleNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f newTrans;
    sead::Vector3f transSum;
    sead::Vector3f offset;
    sead::Vector3f newFront;
    sead::Vector3f velocity;
    sead::Vector3f frontOffset;
    Pole* host = (Pole*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* puppetFront = &rp::getPuppetFront(host->mPuppet);
        f32 backZ = -puppetFront->z;
        f32 backY = -puppetFront->y + 3.0f;
        velocity.x = -puppetFront->x;
        velocity.z = backZ;
        velocity.y = backY;
        al::normalize(&velocity);
        velocity.setMul(velocity, 45.0f);
        rp::setPuppetVelocity(host->mPuppet, velocity);
        sead::Vector3f* oldFront = &rp::getPuppetFront(host->mPuppet);
        f32 newFrontY = -oldFront->y;
        f32 newFrontZ = -oldFront->z;
        newFront.x = -oldFront->x;
        newFront.y = newFrontY;
        newFront.z = newFrontZ;
        rp::setPuppetFront(host->mPuppet, newFront);
        sead::Vector3f* puppetTrans = &rp::getPuppetTrans(host->mPuppet);
        frontOffset.setMul(rp::getPuppetFront(host->mPuppet), 30.0f);
        offset = frontOffset;
        transSum.setAdd(*puppetTrans, offset);
        newTrans = transSum;
        rp::setPuppetTrans(host->mPuppet, newTrans);
        rp::endPuppetAndNull(&host->mPuppet, &sPoleBindEndParam);
        al::validateClipping(host);
        al::CameraTicket* camera = host->mCamera;
        if (camera) al::endCamera(camera);
    }
    if (!al::isStep(host, 0x14)) return;
    if (al::isValidStageSwitchB(&((al::IUseStageSwitch&)*host))) al::offStageSwitchB(&((al::IUseStageSwitch&)*host));
    al::setNerve(host, &sPoleNrvWait);
}

bool Pole::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f reflectDir;
    sead::Vector3f horizontalOffset;
    sead::Vector3f senderOffset;
    sead::Vector3f axisPos;
    sead::Vector3f axisPosDiff;
    bool result;
    if (!rp::isMsgBindStart(msg)) {
        if (!rp::isMsgBindInit(msg)) {
            if (al::isMsg59(msg)) {
                if (al::isNerve(this, &sPoleNrvWait)) return false;
                rp::sendPuppetMsg59(mPuppet);
                return true;
            }
            if (rp::isMsgBindCancel(msg)) {
                if (mPuppet) {
                    rp::endPuppetAndNull(&mPuppet, NULL);
                    al::validateClipping(this);
                    al::CameraTicket* camera = mCamera;
                    if (camera) al::endCamera(camera);
                }
                al::setNerve(this, &sPoleNrvWait);
                return true;
            }
            if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangReflect(msg)) {
                result = al::isMsgKickKouraReflect(msg);
                if (!result) return result;
            }
            result = al::isSensorName(self, "Reaction");
            if (result) {
                senderOffset.setSub(other->mPosition, self->mPosition);
                horizontalOffset = senderOffset;
                al::verticalizeVec(&horizontalOffset, sead::Vector3f::ey, horizontalOffset);
                f32 offsetX = horizontalOffset.x;
                f32 offsetY = horizontalOffset.y;
                f32 offsetZ = horizontalOffset.z;
                if (__builtin_sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ) > 80.0f) return false;
                if (!al::isMsgPlayerFireBallAttack(msg)) return true;
                reflectDir = horizontalOffset;
                al::normalizeOrDirZ(&reflectDir);
                axisPosDiff.setSub(other->mPosition, horizontalOffset);
                axisPos = axisPosDiff;
                rp::boundFireBall(other, axisPos, reflectDir);
                return false;
            }
        } else {
            mPuppet = rp::startPlayerPuppet(self, other);
            al::invalidateClipping(this);
            al::setNerve(this, &sPoleNrvBindStart);
            result = true;
        }
    } else {
        result = al::isNerve(this, &sPoleNrvWait);
        if (result) {
            if (!rp::isPlayerOnGround()) return true;
            return false;
        }
    }
    return result;
}

void PoleNrvFall::execute(al::NerveKeeper* a1)
{
    ((Pole*)a1->mHost)->exeFall();
}

void PoleNrvTurnLeft::execute(al::NerveKeeper* a1)
{
    ((Pole*)a1->mHost)->exeTurn();
}

void Pole::exeTurn()
{
    bool isFirst = al::isFirstStep(this);
    if (isFirst) {
        sead::FormatFixedSafeString<64> actionName(mFaceNum == 2 ? "SquarePole180Turn" : "SquarePoleTurn");
        bool isTurnLeft = al::isNerve(this, &sPoleNrvTurnLeft);
        if (!isTurnLeft) {
            actionName.append("R");
        } else {
            actionName.append("L");
        }
        rp::startPuppetAction(mPuppet, actionName);
    }
    bool isTriggerJump = rp::isPadTriggerJump(0);
    PlayerBindPuppet* puppet = mPuppet;
    if (isTriggerJump) {
        f32 animFrame = rp::getPuppetAnimFrame(puppet);
        f32 animFrameMax = rp::getPuppetAnimFrameMax(mPuppet);
        if (animFrame / animFrameMax > 0.7f) {
            bool isJumpFromLeft = al::isNerve(this, &sPoleNrvTurnLeft);
            s32 faceNum2 = mFaceNum;
            s32 faceIndex2 = mFaceIndex;
            if (!isJumpFromLeft) {
                mFaceIndex = (faceIndex2 + 1) % faceNum2;
            } else {
                mFaceIndex = (faceIndex2 - 1) % faceNum2;
            }
        }
        al::setNerve(this, &sPoleNrvJump);
        return;
    }
    bool isActionEnd = rp::isPuppetActionEnd(puppet);
    if (isActionEnd) {
        bool isLeft = al::isNerve(this, &sPoleNrvTurnLeft);
        s32 faceNum = mFaceNum;
        s32 faceIndex = mFaceIndex;
        if (!isLeft) {
            mFaceIndex = (faceIndex + 1) % faceNum;
        } else {
            mFaceIndex = (faceIndex - 1) % faceNum;
        }
        rp::startPuppetAction(mPuppet, sead::SafeString("SquarePoleWait"));
        al::setNerve(this, &sPoleNrvBindWait);
    }
}

void PoleNrvBindWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f zeroVelocity;
    Pole* host = (Pole*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::startPuppetAction(host->mPuppet, sead::SafeString("SquarePoleWait"));
        zeroVelocity.x = 0.0f;
        zeroVelocity.y = 0.0f;
        zeroVelocity.z = 0.0f;
        rp::setPuppetVelocity(host->mPuppet, zeroVelocity);
    }
    if (rp::isPadHoldUp(0)) {
        al::setNerve(host, &sPoleNrvClimb);
        return;
    }
    if (rp::isPadHoldDown(0)) {
        al::setNerve(host, &sPoleNrvFall);
        return;
    }
    if (rp::isPadTriggerJump(0)) {
        al::setNerve(host, &sPoleNrvJump);
        return;
    }
    if (rp::isPadHoldLeft(0)) {
        al::setNerve(host, &sPoleNrvTurnLeft);
        return;
    }
    if (!rp::isPadHoldRight(0)) return;
    al::setNerve(host, &sPoleNrvTurnRight);
}

void Pole::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorMapObj(self) || !al::isSensorName(self, "Push")) return;
    al::sendMsg42(other, self);
}

void PoleNrvBindStart::execute(al::NerveKeeper* a1)
{
    ((Pole*)a1->mHost)->exeBindStart();
}

void Pole::initAfterPlacement()
{
    sead::Vector3f startSum;
    sead::Vector3f upOffset;
    sead::Vector3f up;
    sead::Vector3f startOffset;
    sead::Vector3f start;
    sead::Vector3f arrow;
    sead::Vector3f downArrow;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    downArrow.setMul(up, -200.0f);
    arrow = downArrow;
    sead::Vector3f* trans = &al::getTrans(this);
    upOffset.setMul(up, 50.0f);
    startOffset = upOffset;
    startSum.setAdd(*trans, startOffset);
    start = startSum;
    al::attachMtxConnectorToCollision(mMtxConnector, this, start, arrow);
    sead::Vector3f* currentTrans = &al::getTrans(this);
    f32 transX = currentTrans->x;
    f32 transY = currentTrans->y;
    mInitialTrans.z = currentTrans->z;
    mInitialTrans.x = transX;
    mInitialTrans.y = transY;
    sead::Quatf* quatf = &al::getQuat(this);
    f32 quatX = quatf->x;
    f32 quatY = quatf->y;
    f32 quatZ = quatf->z;
    mInitialQuat.w = quatf->w;
    mInitialQuat.x = quatX;
    mInitialQuat.y = quatY;
    mInitialQuat.z = quatZ;
}

void Pole::init(const al::ActorInitInfo& info)
{
    sead::Vector3f up2;
    sead::Vector3f lengthOffset;
    sead::Vector3f pushOffsetSum;
    sead::Vector3f clippingOffset;
    sead::Vector3f reactionOffset;
    sead::Vector3f upDir;
    s32 poleType;
    sead::Vector3f up;
    sead::Vector3f upOffset;
    al::initActor(this, info);
    sead::Vector3f* scale = &al::getScale(this);
    mUpJointTrans.y = (scale->y - 1.0f) * 100.0f;
    al::initJointLocalTransController(this, &mUpJointTrans, "Up");
    al::setScaleAll(this, 1.0f);
    f32 halfLength = (mUpJointTrans.y + 100.0f) * 0.5f;
    al::setClippingInfo(this, &mClippingPos, halfLength + 100.0f);
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    sead::Vector3f* trans = &al::getTrans(this);
    upOffset.setMul(up, al::getClippingRadius(this) * 0.5f);
    clippingOffset = upOffset;
    mClippingPos.setAdd(*trans, clippingOffset);
    sead::Vector3f* currentTrans = &al::getTrans(this);
    f32 transX = currentTrans->x;
    f32 transY = currentTrans->y;
    mBindSensorPos.z = currentTrans->z;
    mBindSensorPos.x = transX;
    mBindSensorPos.y = transY;
    al::setHitSensorPosPtr(this, "Bind", &mBindSensorPos);
    al::setSensorRadius(this, "Reaction", halfLength + 50.0f);
    al::setHitSensorPosPtr(this, "Reaction", &mClippingPos);
    reactionOffset.x = 0.0f;
    reactionOffset.y = 200.0f;
    reactionOffset.z = 0.0f;
    al::setSensorFollowPosOffset(this, "Reaction", reactionOffset);
    upDir = sead::Vector3f::ey;
    al::calcUpDirByQuat(&upDir, this);
    if (al::isReverseDirection(upDir, sead::Vector3f::ey, 0.01f)) {
        f32 upJointY = mUpJointTrans.y;
        lengthOffset.x = 0.0f;
        lengthOffset.y = upJointY + 100.0f;
        lengthOffset.z = 0.0f;
        pushOffsetSum.setAdd(lengthOffset, al::getSensorFollowPosOffset(this, "Push"));
        up2 = pushOffsetSum;
        al::setSensorFollowPosOffset(this, "Push", up2);
    }
    mCamera = al::initObjectCamera(this, info, "");
    mMtxConnector = new al::MtxConnector();
    poleType = -1;
    al::tryGetArg0(&poleType, info);
    if (poleType == 0) mFaceNum = 2;
    al::initNerve(this, &sPoleNrvWait, 0);
    makeActorAppeared();
}

void Pole::control()
{
    sead::Vector3f clippingOffset;
    sead::Vector3f up;
    sead::Vector3f top;
    sead::Vector3f newUp;
    sead::Vector3f upOffset;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    sead::Vector3f* trans = &al::getTrans(this);
    f32 transX = trans->x;
    f32 transY = trans->y;
    top.z = trans->z;
    top.x = transX;
    top.y = transY;
    top.setMulAdd(mUpJointTrans.y + 100.0f, up, top);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    al::calcClosestSegmentPoint(&mBindSensorPos, rp::getPlayerPos(), *vector3f2, top);
    al::setTrans(this, mInitialTrans);
    al::setQuat(this, mInitialQuat);
    al::connectPoseQT(this, mMtxConnector);
    newUp = sead::Vector3f::ey;
    al::calcUpDirByQuat(&newUp, this);
    sead::Vector3f* newTrans = &al::getTrans(this);
    upOffset.setMul(newUp, al::getClippingRadius(this) * 0.5f);
    clippingOffset = upOffset;
    mClippingPos.setAdd(*newTrans, clippingOffset);
}

void Pole::calcAnim()
{
    sead::Vector3f front2;
    sead::Vector3f puppetTransSum;
    sead::Vector3f puppetOffset;
    sead::Vector3f front;
    sead::Vector3f up;
    sead::Vector3f puppetTrans;
    sead::Vector3f heightOffset;
    sead::Vector3f rotateAxis;
    f32 puppetHeight;
    f32 otherHeightLimit;
    al::LiveActor::calcAnim();
    if (mPuppet) {
        up = sead::Vector3f::ey;
        al::calcUpDirByQuat(&up, this);
        bool isReverse = al::isReverseDirection(up, rp::getPuppetUp(mPuppet), 0.01f);
        f32 heightLimit = 100.0f;
        f32 upJointY = mUpJointTrans.y;
        s32 isUpsideDown = isReverse;
        if (isUpsideDown == 0) {
            puppetHeight = mPuppetHeight;
            heightLimit = upJointY + heightLimit - 90.0f;
            otherHeightLimit = 120.0f;
            if (!(puppetHeight < otherHeightLimit)) {
                if (puppetHeight > heightLimit) goto L1F;
                goto L31;
            }
        } else {
            puppetHeight = mPuppetHeight;
            otherHeightLimit = upJointY + heightLimit - 70.0f;
            if (heightLimit > puppetHeight) goto L1F;
            if (!(puppetHeight > otherHeightLimit)) goto L31;
        }
        puppetHeight = otherHeightLimit;
        goto L31;
    L1F:;
        puppetHeight = heightLimit;
    L31:;
        mPuppetHeight = puppetHeight;
        sead::Vector3f* trans = &al::getTrans(this);
        heightOffset.setMul(up, mPuppetHeight);
        puppetOffset = heightOffset;
        puppetTransSum.setAdd(*trans, puppetOffset);
        puppetTrans = puppetTransSum;
        rp::setPuppetTrans(mPuppet, puppetTrans);
        front = sead::Vector3f::ez;
        al::calcFrontDirByQuat(&front, this);
        front2.x = -front.x;
        front2.y = -front.y;
        front2.z = -front.z;
        if (isUpsideDown == 0) {
            rotateAxis = up;
        } else {
            f32 axisX = -up.x;
            f32 axisY = -up.y;
            rotateAxis.z = -up.z;
            rotateAxis.x = axisX;
            rotateAxis.y = axisY;
        }
        al::rotateVectorDegree(&front2, rotateAxis, 360.0f / (f32)mFaceNum * (f32)mFaceIndex);
        rp::setPuppetFront(mPuppet, front2);
    }
}

void PoleNrvClimb::execute(al::NerveKeeper* a1)
{
    sead::Vector3f up;
    Pole* host = (Pole*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) rp::startPuppetAction(host->mPuppet, sead::SafeString("SquarePoleClimb"));
    bool isDash = rp::isPadHoldDash(0);
    rp::setPuppetAnimRate(host->mPuppet, !isDash ? 1.0f : 1.5f);
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, host);
    bool isDashNow = rp::isPadHoldDash(0);
    f32 upY = up.y;
    f32 climbSpeed = isDashNow ? 10.5f : 7.0f;
    f32 puppetHeight = host->mPuppetHeight;
    if (!(upY > 0.0f)) climbSpeed = -climbSpeed;
    host->mPuppetHeight = puppetHeight + climbSpeed;
    bool isHoldDown = rp::isPadHoldDown(0);
    if (!isHoldDown) {
        bool isHoldUp = rp::isPadHoldUp(0);
        if (!isHoldUp) {
            rp::setPuppetAnimRate(host->mPuppet, 1.0f);
            al::setNerve(host, &sPoleNrvBindWait);
            return;
        }
        bool isTriggerJump = rp::isPadTriggerJump(0);
        if (isTriggerJump) {
            rp::setPuppetAnimRate(host->mPuppet, 1.0f);
            al::setNerve(host, &sPoleNrvJump);
        }
    } else {
        al::setNerve(host, &sPoleNrvFall);
    }
}

Pole::Pole(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    mMtxConnector = NULL;
    mClippingPos.x = 0.0f;
    mClippingPos.y = 0.0f;
    mClippingPos.z = 0.0f;
    mInitialTrans.x = 0.0f;
    mInitialTrans.y = 0.0f;
    mInitialTrans.z = 0.0f;
    mInitialQuat = *&sead::Quatf::unit;
    mUpJointTrans.x = 0.0f;
    mUpJointTrans.y = 0.0f;
    mUpJointTrans.z = 0.0f;
    mBindSensorPos.x = 0.0f;
    mBindSensorPos.y = 0.0f;
    mBindSensorPos.z = 0.0f;
    mPuppetHeight = 0.0f;
    mFallSpeed = 0.0f;
    mFaceIndex = 0;
    mCamera = NULL;
    mFaceNum = 4;
}

void PoleNrvWait::execute(al::NerveKeeper* a1)
{

}

void PoleNrvTurnRight::execute(al::NerveKeeper* a1)
{
    ((Pole*)a1->mHost)->exeTurn();
}
