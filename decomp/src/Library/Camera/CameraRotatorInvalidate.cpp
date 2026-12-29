#include "Library/Camera/CameraRotator.hpp"

void al::CameraRotator::invalidate()
{
    mIsEnable = false;
    mDirection = 0;
}

void al::CameraRotator::reset()
{
    mDirection = 0;
    mAngle = 0.0f;
}
