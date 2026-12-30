#include "Library/Movement/AddVelocityAgainstGravity.hpp"

#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::addVelocityAgainstGravity(al::LiveActor* actor, f32 accel)
{
    sead::Vector3f vector;
    sead::Vector3f accelVec;
    accelVec.setMul(al::getGravity(actor), -accel);
    vector = accelVec;
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* velocity = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20, -accel);
    velocity->setAdd(*velocity, vector);
}
