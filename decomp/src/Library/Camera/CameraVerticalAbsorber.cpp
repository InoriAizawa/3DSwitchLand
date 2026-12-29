#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__CameraVerticalAbsorberNrvAbsorb.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

al::CameraVerticalAbsorber::CameraVerticalAbsorber()
{
    mIsInvalid = false;
    mAbsorbHeight = 0.0f;
    unk10 = 0;
    mPlayerHeight = 0.0f;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mPrevLookAt.x = sead::Vector3f::zero.x;
    mPrevLookAt.y = y;
    mPlayerAirFrame = 0;
    mPrevLookAt.z = z;
    initNerve(&sCameraVerticalAbsorberNrvAbsorb, 0);
}
