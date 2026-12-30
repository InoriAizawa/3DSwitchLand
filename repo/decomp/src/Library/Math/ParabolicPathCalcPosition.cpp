#include "Library/Math/ParabolicPathCalcPosition.hpp"

#include "Library/Math/ParabolicPath.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 func_00216F6C()
{
    return 1;
}

void al::ParabolicPath::calcPosition(sead::Vector3f* outPos, f32 rate)
{
    s32 b54[15];
    f32 x = mHorizontalDistance * rate;
    ((sead::Vector3f*)((s32)b54 + 0x2C))->setMul(mUpDir, (mCoefB + mCoefA * rate) * rate);
    copy<3>(b54, (void*)((s32)b54 + 0x2C));
    ((sead::Vector3f*)((s32)b54 + 0x2C))->setAdd(mStart, *(sead::Vector3f*)b54);
    copy<3>((void*)((s32)b54 + 0x18), (void*)((s32)b54 + 0x2C));
    ((sead::Vector3f*)((s32)b54 + 0x28))->setMul(mHorizontalDir, x);
    copy<3>((void*)((s32)b54 + 0xC), (void*)((s32)b54 + 0x28));
    ((sead::Vector3f*)((s32)b54 + 0x28))->setAdd(*(sead::Vector3f*)((s32)b54 + 0x18), *(sead::Vector3f*)((s32)b54 + 0xC));
    copy<3>(outPos, (void*)((s32)b54 + 0x28));
}
