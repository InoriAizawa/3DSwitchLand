#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x24 bytes, as far as is known
class BottomScreenCameraParam
{
public:
    sead::Vector3f mTarget; // 0
    f32 mDistance; // C
    f32 mPitchDegree; // 10
    f32 mYawDegree; // 14
    f32 mFovyDegree; // 18
    f32 mDepthLevel; // 1C
    f32 mFactor; // 20
};
