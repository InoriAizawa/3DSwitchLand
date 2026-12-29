#include "Player/PlayerFallSlowlyState.hpp"

void PlayerFallSlowlyState::endBrake()
{
    mIsBrake = false;
}

void PlayerFallSlowlyState::start()
{
    if (!mIsFirst) mIsBrake = false;
    mIsFirst = false;
}

PlayerFallSlowlyState::PlayerFallSlowlyState()
{
    mIsFirst = true;
    mIsBrake = true;
}

bool PlayerFallSlowlyState::isFirst()
{
    return mIsFirst;
}

bool PlayerFallSlowlyState::isBrake()
{
    return mIsBrake;
}
