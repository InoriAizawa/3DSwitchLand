#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraVerticalAbsorber; }
namespace al { class FollowCamera; }

// Keeps its distance and its angle to the player within limits and stays inside a box.
// 0x7c bytes
class al::FollowCamera : public al::Camera
{
public:
    FollowCamera(const char* name); // 0017A334
    virtual void load(al::ByamlIter* iter); // 0017A248 v00
    virtual void v3(); // 00179ED4 v0C
    virtual void calc(); // 00179EF4 v18

    al::CameraVerticalAbsorber* mVerticalAbsorber; // 4C
    f32 mPushDistance; // 50
    f32 mPullDistance; // 54
    f32 mLowAngle; // 58
    f32 mHighAngle; // 5C
    f32 mUpOffset; // 60
    sead::Vector3f mLimitBoxMin; // 64
    sead::Vector3f mLimitBoxMax; // 70
};
