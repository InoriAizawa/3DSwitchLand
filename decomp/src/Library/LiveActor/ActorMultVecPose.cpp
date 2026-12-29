#include "Library/LiveActor/ActorMultVecPose.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::multVecPose(sead::Vector3f* outVec, al::LiveActor* actor, const sead::Vector3f& vec)
{
    sead::Matrix34f poseMtx;
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)&poseMtx);
    transformVector(outVec, &poseMtx, (sead::Vector3f*)&vec);
}

bool al::isMsg60(u32 msg)
{
    return (s32)msg == 0x3C ? 1 : 0;
}

bool al::isMySensor(al::HitSensor* sensor, al::LiveActor* actor)
{
    return sensor->mParentActor == actor ? 1 : 0;
}
