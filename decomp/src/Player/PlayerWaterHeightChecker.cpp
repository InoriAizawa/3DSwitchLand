#include "Math/Vector.hpp"
#include "Player/PlayerWaterHeightChecker.hpp"
#include "Types.hpp"

PlayerWaterHeightChecker::PlayerWaterHeightChecker()
{
    mIsFoundSurface = false;
    mSurfacePos = *&sead::Vector3f::zero;
    mHeight = 0.0f;
}

bool PlayerWaterHeightChecker::isFoundSurface()
{
    return mIsFoundSurface;
}

f32 PlayerWaterHeightChecker::getHeight()
{
    return mHeight;
}
