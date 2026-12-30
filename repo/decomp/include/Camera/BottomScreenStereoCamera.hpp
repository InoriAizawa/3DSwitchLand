#pragma once

#include "Camera/BottomScreenCamera.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class BottomScreenCameraParam;
namespace sead { class StereoCamera; }

// The same for the upper screen, in 3D.
// 0x38 bytes
class BottomScreenStereoCamera : public BottomScreenCamera
{
public:
    BottomScreenStereoCamera(const char* name, const BottomScreenCameraParam& param, f32 aspect); // 001E6E54
    virtual void update(); // 001E6E2C v00
    void updateStereoMatrices(); // 00265B70

    sead::StereoCamera* mStereoCamera; // 2C
    f32 mDepthLevel; // 30
    f32 mFactor; // 34
};
