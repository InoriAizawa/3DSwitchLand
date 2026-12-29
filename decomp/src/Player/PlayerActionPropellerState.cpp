#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerPropellerState.hpp"
#include "Types.hpp"

bool PlayerActionPropeller::isFlying()
{
    return mIsFlying;
}

bool PlayerActionPropeller::isFloat()
{
    s32 result;
    if (mIsFlying && mState == cPlayerPropellerState_Float) {
        PlayerInput* input = mParts->mInput;
        if (input->isHoldJump()) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

bool PlayerActionPropeller::isRise()
{
    return mIsFlying && mState == cPlayerPropellerState_Rise ? 1 : 0;
}
