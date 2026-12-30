#include "Player/PlayerActionConditionBrakeEndInputBack.hpp"

#include "Player/PlayerActionBrake_4.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerProperty.hpp"

bool PlayerActionConditionBrakeEndInputBack::isMet()
{
    PlayerActionBrake_4* brake = mBrake;
    bool isEnd = brake->isEnd();
    if (!isEnd) return isEnd;
    PlayerProperty* property = mProperty;
    return rp::isPlayerInputBack(mInput, property, property->mFrontVec);
}

PlayerActionConditionBrakeEndInputBack::PlayerActionConditionBrakeEndInputBack(PlayerInput* input, PlayerProperty* property, PlayerActionBrake_4* brake)
{
    mInput = input;
    mProperty = property;
    mBrake = brake;
}
