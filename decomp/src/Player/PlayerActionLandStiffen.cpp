#include "Player/PlayerActionLandStiffen.hpp"

#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerProperty.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionLandStiffen::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveOnGround();
}

void PlayerActionLandStiffen::setup()
{
    s32 string[2];
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string)) sead::SafeString("LandStiffen");
    animator->startAnim((*(sead::SafeString*)string));
    PlayerProperty* property = mParts->mProperty;
    property->mVelocity.x = 0.0f;
    property->mVelocity.y = 0.0f;
    property->mVelocity.z = 0.0f;
}

void PlayerActionLandStiffen::move()
{

}

PlayerActionLandStiffen::PlayerActionLandStiffen(PlayerActionParts* parts)
{
    mParts = parts;
}
