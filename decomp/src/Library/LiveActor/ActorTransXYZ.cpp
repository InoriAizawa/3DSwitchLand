#include "Library/LiveActor/ActorTransXYZ.hpp"

#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::setTrans(al::LiveActor* actor, f32 x, f32 y, f32 z)
{
    sead::Vector3f* vector3f = &actor->mPoseKeeper->mTrans;
    vector3f->x = x;
    vector3f->y = y;
    vector3f->z = z;
}
