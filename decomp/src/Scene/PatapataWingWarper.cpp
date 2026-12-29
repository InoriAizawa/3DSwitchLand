#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

PatapataWingWarper::PatapataWingWarper()
{
    mTrans = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mRotate.z = sead::Vector3f::zero.z;
    mRotate.x = x;
    mRotate.y = y;
    mPuppet = NULL;
    mScreenFade = NULL;
    mBgmName = NULL;
    initNerve(&sPatapataWingWarperNrvWait, 0);
}
