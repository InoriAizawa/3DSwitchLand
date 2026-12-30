#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nn { namespace hid { class GyroscopeReader; } }

// 0x80 bytes
class GyroInput : public al::ISceneObj
{
public:
    GyroInput(); // 0015E19C
    virtual ~GyroInput(); // 0015E2DC v0C
    void reset(f32 tiltDegree); // 0013A3B0
    void limitDirection(sead::Vector3f* dir, f32 minYaw, f32 maxYaw, f32 minPitch, f32 maxPitch); // 0013A220
    bool update(); // 0015DCB0
    void setFrontDir(const sead::Vector3f& dir); // 0015DE64
    void reset(); // 0015DC50
    void setMagnification(f32 magnification); // 0025F7A4

    nn::hid::GyroscopeReader* mReader; // 4
    u8 mZeroDriftMode; // 8
    u8 unk9[0x3];
    sead::Vector3f mAngularVelocity; // C
    sead::Vector3f mAngle; // 18
    sead::Vector3f mSideDir; // 24
    sead::Vector3f mUpDir; // 30
    sead::Vector3f mFrontDir; // 3C
    f32 mMagnification; // 48
    f32 mStickSpeed; // 4C
    sead::Matrix34f mBaseMtx; // 50
};
