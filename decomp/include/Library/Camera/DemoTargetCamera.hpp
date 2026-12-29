#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class DemoTargetCamera; }

// Looks at a point between the player and a target from an angle, both seen from a little to the side.
// 0x70 bytes
class al::DemoTargetCamera : public al::Camera
{
public:
    DemoTargetCamera(const char* name); // 0019A678
    virtual void load(al::ByamlIter* iter); // 0019A584 v00
    virtual void setTargetPos(sead::Vector3f* targetPos); // 0019A33C v08
    virtual void calc(); // 0019A344 v18

    f32 mDistance; // 4C
    f32 mAngleV; // 50
    f32 mAngleH; // 54
    f32 mUpOffset; // 58
    f32 mSideOffset; // 5C
    f32 mSideDegree; // 60
    f32 mCameraOffset; // 64
    f32 mTargetLookRate; // 68
    sead::Vector3f* mTargetPos; // 6C
};
