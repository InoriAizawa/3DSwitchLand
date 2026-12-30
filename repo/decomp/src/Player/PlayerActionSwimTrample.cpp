#include "Player/PlayerActionSwimTrample.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionSwimTrample::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveInAir();
}

void PlayerActionSwimTrample::setup()
{
    sead::Vector3f vector;
    s32 string[3];
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string)) sead::SafeString("SwimTrample");
    animator->startAnim((*(sead::SafeString*)string));
    PlayerProperty* property = mParts->mProperty;
    PlayerConst* playerConst = rp::getPlayerConst();
    vector.setMul(property->mOppositeGravity, playerConst->getSwimTrampleSpeed());
    property->mVelocity = vector;
    mFrame = 0;
}

void PlayerActionSwimTrample::move()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerProperty* property = mParts->mProperty;
    vector.setMul(property->mGravity, playerConst->getSwimGravityAccel());
    vector2 = vector;
    property->mVelocity.setAdd(property->mVelocity, vector2);
    mFrame++;
}

PlayerActionSwimTrample::PlayerActionSwimTrample(PlayerActionParts* parts)
{
    mParts = parts;
    mFrame = 0;
}
