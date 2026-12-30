#include "MapObj/FloaterMapPartsParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/KeyPose/KeyPoseMove.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/FloaterMapPartsNrvAdvance.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/FloaterMapParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool FloaterMapParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isMsgPlayerFloorTouch(msg)) mRideTimer = 2;
    return false;
}

void FloaterMapParts::updateMove()
{
    bool isAdvance = al::isNerve(this, &sFloaterMapPartsNrvAdvance);
    f32 speed = mSpeed;
    f32 newSpeed = isAdvance ? speed + mAdvanceAccel : speed - mBackAccel;
    mSpeed = newSpeed;
    f32 advanceSpeedMax = mAdvanceSpeedMax;
    f32 speedMin = -mBackSpeedMax;
    if (newSpeed < speedMin) {
        newSpeed = speedMin;
    } else if (newSpeed > advanceSpeedMax) {
        newSpeed = advanceSpeedMax;
    }
    f32 coord = mCoord;
    mSpeed = newSpeed;
    f32 newCoord = coord + newSpeed;
    f32 moveDistance = mMoveDistance;
    mCoord = newCoord;
    if (newCoord < 0.0f) {
        newCoord = 0.0f;
    } else if (newCoord > moveDistance) {
        newCoord = moveDistance;
    }
    mCoord = newCoord;
    f32 poseRate = newCoord / moveDistance;
    sead::Vector3f* trans = al::getTransPtr(this);
    al::calcLerpKeyTrans(trans, mKeyPoseKeeper, poseRate);
    sead::Quatf* quat = al::getQuatPtr(this);
    al::calcSlerpKeyQuat(quat, mKeyPoseKeeper, poseRate);
}

void FloaterMapParts::init(const al::ActorInitInfo& info)
{
    al::initNerveAction(this, "Wait", &sFloaterMapPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::KeyPoseKeeper* keyPoseKeeper = al::createKeyPoseKeeper(info);
    mKeyPoseKeeper = keyPoseKeeper;
    mMoveDistance = al::calcKeyMoveDistance(keyPoseKeeper);
    mCoord = 0.0f;
    mSpeed = 0.0f;
    mAdvanceSpeedMax = 15.0f;
    if (al::tryGetArg0(&mAdvanceSpeedMax, info)) mAdvanceSpeedMax *= 0.1f;
    mAdvanceAccel = 1.0f;
    if (al::tryGetArg1(&mAdvanceAccel, info)) mAdvanceAccel *= 0.1f;
    mBackSpeedMax = 15.0f;
    if (al::tryGetArg2(&mBackSpeedMax, info)) mBackSpeedMax *= 0.1f;
    mBackAccel = 0.5f;
    if (al::tryGetArg3(&mBackAccel, info)) mBackAccel *= 0.1f;
    mBackDelay = 3;
    al::tryGetArg4(&mBackDelay, info);
    mIsAlwaysInvalidClipping = mFlags.mIsInvalidClipping;
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

FloaterMapParts::FloaterMapParts(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mKeyPoseKeeper = NULL;
    mMoveDistance = 0.0f;
    mCoord = 0.0f;
    mSpeed = 0.0f;
    mAdvanceSpeedMax = 15.0f;
    mAdvanceAccel = 1.0f;
    mBackSpeedMax = 15.0f;
    mBackAccel = 0.5f;
    mIsAlwaysInvalidClipping = false;
    mRideTimer = 0;
    mBackDelay = 3;
    mTimeSinceRide = 0;
}
