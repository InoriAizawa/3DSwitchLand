#include "Player/PlayerActionFall.hpp"

#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionFall::setup()
{
    s32 animName[2];
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)animName)) sead::SafeString("Fall");
    animator->startAnim((*(sead::SafeString*)animName));
    PlayerCollision* collision = mParts->mCollision;
    collision->takeOverGroundVelocity();
    PlayerActionAir::setup();
}

PlayerActionFall::PlayerActionFall(PlayerActionParts* parts, PlayerActionFlag_4* a2)
    : PlayerActionAir(parts, a2)
{

}

void PlayerActionFall::move()
{
    PlayerActionAir::move();
}

void PlayerActionFall::moveCollision()
{
    PlayerActionAir::moveCollision();
}
