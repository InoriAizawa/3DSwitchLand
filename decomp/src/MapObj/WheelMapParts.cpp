#include "MapObj/WheelMapParts.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/SwitchKeepOnAreaGroup.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/SwitchOnAreaGroup.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

bool WheelMapParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f offset;
    sead::Vector3f touchPos;
    bool isTouched = al::isMsgPlayerFloorTouch(msg);
    if (isTouched) {
        if (!al::isMySensor(self, this)) {
            sead::Vector3f* vector3f = &al::getActorTrans(self);
            touchPos.x = vector3f->x;
            touchPos.y = vector3f->y;
            touchPos.z = vector3f->z;
        } else {
            touchPos = other->mPosition;
        }
        offset.setSub(touchPos, al::getTrans(this));
        isTouched = true;
        mPlayerOffset = mFrontDir.x * offset.x + mFrontDir.y * offset.y + mFrontDir.z * offset.z;
    }
    return isTouched;
}

void WheelMapParts::init(const al::ActorInitInfo& info)
{
    al::initNerveAction(this, "Wait", &sWheelMapPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Quatf* quatf = &al::getQuat(this);
    mStartQuat.x = quatf->x;
    mStartQuat.y = quatf->y;
    mStartQuat.z = quatf->z;
    mStartQuat.w = quatf->w;
    al::calcSideDirByQuat(&mSideDir, mStartQuat);
    crossProduct(&mFrontDir, &mSideDir, &sead::Vector3f::ey);
    rp::createChildSteps(info, this);
    mAccel = 100.0f;
    al::tryGetArg0(&mAccel, info);
    mRailDegree = 360.0f;
    al::tryGetArg1(&mRailDegree, info);
    bool isExistRail = al::isExistRail(info);
    if (isExistRail) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
        mIsRailForward = al::isRailGoingFront(this);
        f32 railCoord = al::getRailCoord(this);
        f32 railRate = railCoord / al::getRailTotalLength(this);
        f32 railDegree = mRailDegree;
        mRotateDegree = mIsRailForward ? railDegree * railRate : -(railRate * railDegree);
    }
    mSwitchKeepOnAreaGroup = al::createSwitchKeepOnAreaGroup(this, info);
    mSwitchOnAreaGroup = al::createSwitchOnAreaGroup(this, info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void WheelMapParts::control()
{
    if (mSwitchKeepOnAreaGroup) {
        sead::Vector3f* vector3f = &al::getTrans(this);
        mSwitchKeepOnAreaGroup->update(*vector3f);
    }
    if (!mSwitchOnAreaGroup) return;
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    mSwitchOnAreaGroup->update(*vector3f2);
}

WheelMapParts::WheelMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mSwitchKeepOnAreaGroup = NULL;
    mSwitchOnAreaGroup = NULL;
    mStartQuat = *&sead::Quatf::unit;
    mSideDir = *&sead::Vector3f::ex;
    mFrontDir = *&sead::Vector3f::ez;
    mRailDegree = 360.0f;
    mRotateDegree = 0.0f;
    mRotateSpeed = 0.0f;
    mAccel = 100.0f;
    mPlayerOffset = 0.0f;
    mIsRailForward = true;
}

bool al::isRailGoingFront(al::LiveActor* actor)
{
    sead::Vector3f front;
    al::calcFrontDir(&front, actor);
    sead::Vector3f* vector3f = &actor->mRailKeeper->mRailRider->mDirection;
    return front.x * vector3f->x + front.y * vector3f->y + front.z * vector3f->z >= 0.0f ? 1 : 0;
}
