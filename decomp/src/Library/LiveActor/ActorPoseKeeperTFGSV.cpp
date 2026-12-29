#include "Library/LiveActor/ActorPoseKeeperTFGSVTypes.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

al::ActorPoseKeeperTFGSV::ActorPoseKeeperTFGSV()
{
    mGravity.x = 0.0f;
    mGravity.y = -1.0f;
    mGravity.z = 0.0f;
}

sead::Vector3f* al::ActorPoseKeeperTFGSV::getGravity()
{
    return &mGravity;
}

void al::ActorPoseKeeperTFGSV::calcBaseMtx(sead::Matrix34f* mtx)
{
    sead::Vector3f vector;
    sead::Vector3f* vector3f = getFront();
    sead::Vector3f* gravity = getGravity();
    f32 x = -gravity->x;
    f32 x2 = -gravity->y;
    vector.z = -gravity->z;
    vector.x = x;
    vector.y = x2;
    al::makeMtxUpSidePos(mtx, vector, *vector3f, mTrans);
}
