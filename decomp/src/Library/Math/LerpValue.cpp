#include "Library/Math/LerpValue.hpp"

#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

f32 al::lerpValue(f32 rate, f32 start, f32 end)
{
    f32 clampedRate = rate;
    if (clampedRate < 0.0f) {
        clampedRate = 0.0f;
    } else if (clampedRate > 1.0f) {
        clampedRate = 1.0f;
    }
    return (1.0f - clampedRate) * start + end * clampedRate;
}

void al::calcLocalOffsetTrans(sead::Vector3f* out, al::LiveActor* actor, const sead::Vector3f& offset)
{
    sead::Matrix34f actorMtx;
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)&actorMtx);
    actorMtx.m[0][3] = sead::Vector3f::zero.x;
    actorMtx.m[1][3] = sead::Vector3f::zero.y;
    actorMtx.m[2][3] = sead::Vector3f::zero.z;
    transformVector(out, &actorMtx, (sead::Vector3f*)&offset);
    out->setAdd(*out, actor->mPoseKeeper->mTrans);
}
