#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/SeesawMapParts.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

bool SeesawMapParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f rideOffset;
    sead::Vector3f ridePos;
    bool isFloorTouch = al::isMsgPlayerFloorTouch(msg);
    if (isFloorTouch) {
        bool v2 = al::isMySensor(self, this);
        if (!v2) {
            sead::Vector3f* vector3f = &al::getActorTrans(self);
            ridePos.x = vector3f->x;
            ridePos.y = vector3f->y;
            ridePos.z = vector3f->z;
        } else {
            ridePos = other->mPosition;
        }
        rideOffset.setSub(ridePos, al::getTrans(this));
        mRideSide = mFrontDir.x * rideOffset.x + mFrontDir.y * rideOffset.y + mFrontDir.z * rideOffset.z >= 0.0f ? 1 : -1;
        isFloorTouch = true;
    }
    return isFloorTouch;
}

void SeesawMapParts::init(const al::ActorInitInfo& info)
{
    al::initNerveAction(this, "Wait", &sSeesawMapPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Quatf* quatf = &al::getQuat(this);
    mInitQuat.x = quatf->x;
    mInitQuat.y = quatf->y;
    mInitQuat.z = quatf->z;
    mInitQuat.w = quatf->w;
    al::calcSideDirByQuat(&mSideDir, mInitQuat);
    al::calcFrontDirByQuat(&mFrontDir, mInitQuat);
    al::tryGetArg0(&mAngleMax, info);
    rp::createChildSteps(info, this);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

SeesawMapParts::SeesawMapParts(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mInitQuat.x = sead::Quatf::unit.x;
    mInitQuat.y = x5;
    mInitQuat.z = x6;
    mInitQuat.w = x7;
    mSideDir = *&sead::Vector3f::ex;
    mFrontDir = *&sead::Vector3f::ez;
    mAngleDegree = 0.0f;
    mAngleVelocity = 0.0f;
    mAngleMax = 45.0f;
    mRideSide = 0;
    mRidePower = 0;
}
