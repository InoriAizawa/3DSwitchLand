#include "Library/LiveActor/ActorVelocityScale.hpp"

#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::startHitReactionOnGround(al::LiveActor* actor)
{
    al::startHitReaction(actor, "\222\205\222\156" /* 着地 */);
}

void al::scaleVelocity(al::LiveActor* actor, f32 scale)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* velocity = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20);
    velocity->setMul(*velocity, scale);
}
