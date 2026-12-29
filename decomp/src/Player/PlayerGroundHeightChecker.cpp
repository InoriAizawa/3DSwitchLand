#include "Player/PlayerGroundHeightChecker.hpp"
#include "Types.hpp"

PlayerGroundHeightChecker::PlayerGroundHeightChecker()
{
    mArrowChecker = NULL;
    mIsExistGround = false;
    mHeight = 0.0f;
}

bool PlayerGroundHeightChecker::isExistGround()
{
    return mIsExistGround;
}

f32 PlayerGroundHeightChecker::getHeight()
{
    return mHeight;
}
