#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraVerticalAbsorber; }

// Keeps its direction and looks at a point between the player and a target, so that the target stays in view.
// 0x80 bytes
class ParallelTargetCamera : public al::Camera
{
public:
    ParallelTargetCamera(const char* name); // 001B686C
    virtual void load(al::ByamlIter* iter); // 001B6784 v00
    virtual void setTargetPos(sead::Vector3f* targetPos); // 001B658C v08
    virtual void calc(); // 001B6594 v18

    al::CameraVerticalAbsorber* mVerticalAbsorber; // 4C
    f32 mDistance; // 50
    f32 mAngleV; // 54
    f32 mUpOffset; // 58
    f32 mTargetRadius; // 5C
    f32 mTargetLookRate; // 60
    sead::Vector3f mLimitBoxMin; // 64
    sead::Vector3f mLimitBoxMax; // 70
    sead::Vector3f* mTargetPos; // 7C
};
