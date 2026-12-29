#include "Player/PlayerActionConditionLandSquat.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerStandUpChecker.hpp"

bool PlayerActionConditionLandSquat::isMet()
{
    if (!rp::isPlayerVelocityUp(mProperty)) {
        PlayerCollision* collision = mCollision;
        if (collision->isOnGround()) {
            PlayerInput* input = mInput;
            if (!input->isHoldSquat()) {
                PlayerStandUpChecker* standUpChecker = mStandUpChecker;
                if (standUpChecker->isEnableStandUp()) return false;
            }
            return true;
        }
    }
    return false;
}

PlayerActionConditionLandSquat::PlayerActionConditionLandSquat(PlayerCollision* collision, PlayerProperty* property, PlayerInput* input, PlayerStandUpChecker* standUpChecker)
{
    mCollision = collision;
    mStandUpChecker = standUpChecker;
    mProperty = property;
    mInput = input;
}
