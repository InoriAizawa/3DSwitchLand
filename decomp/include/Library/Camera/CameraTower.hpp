#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraTower; }
namespace al { class CameraVerticalAbsorber; }

// Goes around an axis, so that the player is between it and the camera; for climbing towers.
// 0x74 bytes
class al::CameraTower : public al::Camera
{
public:
    CameraTower(const char* name); // 00169804
    virtual void load(al::ByamlIter* iter); // 00169720 v00
    virtual void calc(); // 001694BC v18

    al::CameraVerticalAbsorber* mVerticalAbsorber; // 4C
    sead::Vector3f mTowerPosition; // 50
    f32 mDistance; // 5C
    f32 mUpOffset; // 60
    f32 mAngleV; // 64
    bool mIsDistanceFix; // 68
    u8 unk69[0x3];
    f32 mLimitYMin; // 6C
    f32 mLimitYMax; // 70
};
