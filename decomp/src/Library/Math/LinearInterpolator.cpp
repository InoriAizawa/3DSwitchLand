#include "Library/Math/LinearInterpolator.hpp"
#include "Types.hpp"

bool al::LinearInterpolator::update()
{
    s32 isMoving;
    s32 restFrame = mRestFrame;
    if (restFrame <= -1) {
        isMoving = 0;
    } else {
        if (restFrame == 0) {
            mValue = mTarget;
        } else {
            f32 value = mValue;
            mValue = (mTarget - value) / (f32)restFrame + value;
        }
        mRestFrame = restFrame - 1;
        isMoving = 1;
    }
    return isMoving;
}

al::LinearInterpolator::LinearInterpolator()
{
    mValue = 0.0f;
    mTarget = 0.0f;
    mRestFrame = -1;
}

f32 al::LinearInterpolator::getValue()
{
    return mValue;
}
