#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraVelocityOffsetter; }
namespace al { class CameraVerticalAbsorber; }
namespace al { class ParallelCamera; }

// Looks at the player from a fixed direction and distance, inside a box.
// 0x88 bytes
class al::ParallelCamera : public al::Camera
{
public:
    ParallelCamera(const char* name); // 0018C3F4
    virtual void load(al::ByamlIter* iter); // 0018C2D0 v00
    virtual void v3(); // 001A67C8 v0C
    virtual void calc(); // 0018C0D8 v18

    al::CameraVelocityOffsetter* mVelocityOffsetter; // 4C
    al::CameraVerticalAbsorber* mVerticalAbsorber; // 50
    f32 mDistance; // 54
    f32 mAngleV; // 58
    f32 mAngleH; // 5C
    f32 mUpOffset; // 60
    f32 mSideOffset; // 64
    f32 mSideDegree; // 68
    sead::Vector3f mLimitBoxMin; // 6C
    sead::Vector3f mLimitBoxMax; // 78
    bool mIsLimitAngleFix; // 84
    u8 unk85[0x3];
};

namespace rp { void calcCameraTargetTrans(sead::Vector3f* trans); } // 002CFBB4
