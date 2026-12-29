#include "Demo/DemoEndRollFlyController.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Library/Nerve/DemoEndRollFlyControllerNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

DemoEndRollFlyController::DemoEndRollFlyController()
{
    f32 x;
    mPlayer = NULL;
    mPeach = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mStartTrans.x = sead::Vector3f::zero.x;
    mStartTrans.y = y;
    mStartTrans.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mOffset.x = sead::Vector3f::zero.x;
    mOffset.y = y2;
    mOffset.z = z2;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z3 = sead::Vector3f::zero.z;
    mReturnOffset.x = sead::Vector3f::zero.x;
    mReturnOffset.y = y3;
    mReturnOffset.z = z3;
    f32 y4 = sead::Vector3f::zero.y;
    f32 z4 = sead::Vector3f::zero.z;
    mVelocity.x = sead::Vector3f::zero.x;
    mVelocity.y = y4;
    mVelocity.z = z4;
    f32 y5 = sead::Vector3f::ex.y;
    f32 z5 = sead::Vector3f::ex.z;
    mSideDir.x = sead::Vector3f::ex.x;
    mSideDir.y = y5;
    mSideDir.z = z5;
    x = flt((s32)data_004305D8);
    f32 x2 = data_004305DC;
    mUpDir.x = sead::Vector3f::ey.x;
    mUpDir.y = x;
    mUpDir.z = x2;
    mReturnTime = 0x3C;
    mIsSpin = false;
    initNerve(&sDemoEndRollFlyControllerNrvWait, 0);
}
