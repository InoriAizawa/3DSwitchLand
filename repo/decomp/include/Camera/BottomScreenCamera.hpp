#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class BottomScreenCamera;
class BottomScreenCameraParam;
struct S_C_003D73C8_4;
struct S_C_003D73C8_4_0;
namespace sead { class LookAtCamera; }
namespace sead { class PerspectiveProjection; }

// 0x8 bytes, as far as is known
struct S_C_003D73C8_4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x34 bytes, as far as is known
struct S_C_003D73C8_4
{
    S_C_003D73C8_4_0* unk0; // 0
    sead::Matrix34f unk4; // 4
};

// The camera of what the lower screen shows, given by where it looks at, the distance and two angles.
// 0x2c bytes
class BottomScreenCamera
{
public:
    BottomScreenCamera(const char* name, const BottomScreenCameraParam& param, f32 aspect); // 00276694
    virtual void update(); // 001E2DEC v00

    sead::LookAtCamera* mCamera; // 4
    sead::PerspectiveProjection* mProjection; // 8
    sead::Vector3f mTarget; // C
    f32 mDistance; // 18
    f32 mPitchDegree; // 1C
    f32 mYawDegree; // 20
    f32 mFovyDegree; // 24
    f32 mAspect; // 28
};
