#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraVerticalAbsorber; }
namespace al { class TowerTargetCamera; }

// Circles around a target, such as a boss, so that the player always stands between the two.
// 0x64 bytes
class al::TowerTargetCamera : public al::Camera
{
public:
    TowerTargetCamera(const char* name); // 001A271C
    virtual void load(al::ByamlIter* iter); // 001A268C v00
    virtual void setTargetPos(sead::Vector3f* targetPos); // 001A24AC v08
    virtual void calc(); // 001A24B4 v18

    al::CameraVerticalAbsorber* mVerticalAbsorber; // 4C
    f32 mDistance; // 50
    f32 mUpOffset; // 54
    f32 mAngleV; // 58
    f32 mTargetRadius; // 5C
    sead::Vector3f* mTargetPos; // 60
};
