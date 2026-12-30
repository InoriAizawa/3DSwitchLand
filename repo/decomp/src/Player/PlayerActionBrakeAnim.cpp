#include "Player/PlayerActionBrakeAnim.hpp"

#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Types.hpp"

void PlayerActionBrakeAnim::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    bool v = collision->isOnGround();
    PlayerCollision* collision2 = mParts->mCollision;
    if (!v) {
        collision2->moveInAir();
        return;
    }
    collision2->moveOnGround();
}

PlayerActionBrakeAnim::PlayerActionBrakeAnim(PlayerActionParts* parts, const char* animName, f32 brakeRate)
{
    mParts = parts;
    mAnimName = animName;
    mBrakeRate = brakeRate;
}
