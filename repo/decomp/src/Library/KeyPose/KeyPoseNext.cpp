#include "Library/LiveActor/LiveActor.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

al::KeyPose* al::KeyPoseKeeper::getNextKeyPose()
{
    s32 nextIndex;
    s32 currentIndex = mCurrentIndex;
    if (!mIsForward) {
        nextIndex = currentIndex - 1;
        if (nextIndex < 0) nextIndex = mKeyPoseNum - 1;
    } else {
        nextIndex = currentIndex + 1;
        if (mKeyPoseNum <= nextIndex) nextIndex = 0;
    }
    return &mKeyPoses[nextIndex];
}

u32 sead::Random::getU32()
{
    u32 x = mX;
    u32 y = mY;
    u32 w = mW;
    u32 z = mZ;
    s32 mixed = x ^ x << 0xB;
    s32 result = mixed ^ (u32)mixed >> 8 ^ (w ^ w >> 0x13);
    mW = result;
    mZ = w;
    mY = z;
    mX = y;
    return result;
}
