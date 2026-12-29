#include "Library/Math/ParabolicPath.hpp"
#include "Types.hpp"

f32 al::ParabolicPath::calcLength(s32 divisionNum, f32 startRate, f32 endRate)
{
    if (divisionNum <= 0) divisionNum = 1;
    f32 coefB = mCoefB;
    f32 coefA = mCoefA;
    f32 length = 0.0f;
    s32 i = 0;
    f32 rateStep = (endRate - startRate) / (f32)divisionNum;
    f32 stepWidth = mHorizontalDistance * rateStep;
    f32 prevHeight = (coefB + coefA * startRate) * startRate;
    if (divisionNum > 0) {
        do {
            s32 nextIndex = i + 1;
            i++;
            f32 curRate = startRate + rateStep * (f32)nextIndex;
            f32 height = (coefB + coefA * curRate) * curRate;
            f32 heightDiff = height - prevHeight;
            prevHeight = height;
            length = length + __builtin_sqrtf(stepWidth * stepWidth + heightDiff * heightDiff);
        } while (divisionNum > i);
    }
    return length;
}
