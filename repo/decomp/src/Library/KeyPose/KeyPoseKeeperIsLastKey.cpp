#include "Library/LiveActor/LiveActor.hpp"
#include "Types.hpp"

bool al::KeyPoseKeeper::isLastKey()
{
    s32 currentIndex = mCurrentIndex;
    return !mIsForward ? (s32)((u32)(currentIndex - 1) >> 0x1F) : (mKeyPoseNum <= currentIndex + 1 ? 1 : 0);
}
