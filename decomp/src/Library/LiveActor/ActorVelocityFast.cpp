#include "Library/LiveActor/ActorVelocityFast.hpp"

#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

bool al::isVelocityFast(al::LiveActor* actor, f32 speed)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    s32 velocity = vcall<s32>(poseKeeper, 0x8);
    f32 velocityX = field<f32>(velocity, 0x0);
    f32 velocityZ = field<f32>(velocity, 0x8);
    f32 velocityY = field<f32>(velocity, 0x4);
    return velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ > speed * speed ? 1 : 0;
}

al::LiveActor* al::getPlayerActor()
{
    return ::getPlayerActor();
}
