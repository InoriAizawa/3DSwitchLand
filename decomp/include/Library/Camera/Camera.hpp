#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class Camera; }
namespace al { class CameraDashAngleTunerParam; }
namespace al { class CameraParamVision; }
namespace al { class CameraRotatorParam; }

// How far the camera tilts (degrees) and moves back while the player dashes.
// 0xc bytes, as far as is known
class al::CameraDashAngleTunerParam
{
public:
    CameraDashAngleTunerParam(); // 001B6574
    void init(al::ByamlIter* info); // 001B64F4
    void invalidate(); // 001B64E0

    f32 mAddAngleMax; // 0
    f32 mZoomOutOffsetMax; // 4
    u8 unk8[0x4];
};

// 0x4c bytes, as far as is known
class al::Camera
{
public:
    Camera(const char* name); // 00261000
    virtual void load(al::ByamlIter* iter); // 00260A7C v00
    virtual void loadRail(const al::ByamlIter& rails); // 0012A6BC v04
    virtual void setTargetPos(sead::Vector3f* targetPos); // 0012A6A8 v08
    virtual void v3(); // 0012A6B4 v0C
    virtual void v4(); // 0012A6AC v10
    virtual void v5(); // 0012A6B0 v14
    virtual void calc(); // 0012A6B8 v18
    virtual void v7(); // 0012A6A4 v1C
    void invalidateAngleParams(); // 00253598
    void func_0025BD20(); // 0025BD20

    const char* mName; // 4
    sead::Vector3f unk8; // 8
    sead::Vector3f mPosition; // 14
    sead::Vector3f mLookAt; // 20
    sead::Vector3f mUp; // 2C
    s32 mInterpoleFrame; // 38
    al::CameraParamVision* mVisionParam; // 3C
    al::CameraDashAngleTunerParam* mDashAngleTunerParam; // 40
    u8* unk44; // 44
    al::CameraRotatorParam* mRotatorParam; // 48
};
