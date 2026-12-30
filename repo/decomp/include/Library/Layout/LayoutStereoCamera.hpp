#pragma once

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LayoutStereoCamera; }

// 0x148 bytes
class al::LayoutStereoCamera
{
public:
    virtual void vf00() {}
    LayoutStereoCamera(); // 001E4780
    void update(); // 001E4494
    void calcLeftMatrix(sead::Matrix44f* mtx); // 001E43E4
    void calcRightMatrix(sead::Matrix44f* mtx); // 001E4438

    f32 mFovyDegree; // 4
    nn::ulcd::StereoCamera mStereoCamera; // 8
    sead::Matrix44f mProjectionLeft; // 68
    sead::Matrix44f mProjectionRight; // A8
    sead::Matrix34f mViewLeft; // E8
    sead::Matrix34f mViewRight; // 118
};
