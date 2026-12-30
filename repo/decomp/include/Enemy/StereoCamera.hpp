#pragma once

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Sead/DirectCamera.hpp"
#include "Library/Sead/DirectProjection.hpp"
#include "Types.hpp"

class PackunInkBulletNrvDisappear;
class PackunInkBulletNrvHitScreen;
namespace sead { class LookAtCamera; }
namespace sead { class PerspectiveProjection; }
namespace sead { class StereoCamera; }

// 0x2d0 bytes, as far as is known
class sead::StereoCamera
{
public:
    StereoCamera(); // 002E0530
    void initialize(); // 00295758
    void setLimitParallax(f32 limitParallax); // 00241548
    void calcMatrices(sead::PerspectiveProjection* projection, sead::LookAtCamera* camera, f32 depthLevel, f32 factor); // 00265B88
    f32 getDepthLevel(); // 0036E718

    sead::DirectProjection mLeftProjection; // 0
    sead::DirectProjection mRightProjection; // D4
    sead::DirectCamera mLeftCamera; // 1A8
    sead::DirectCamera mRightCamera; // 20C
    nn::ulcd::StereoCamera mStereoCamera; // 270
};

namespace al { f32 getSceneCameraDepthLevel(); } // 0025EB94

extern PackunInkBulletNrvDisappear sPackunInkBulletNrvDisappear;
extern PackunInkBulletNrvHitScreen sPackunInkBulletNrvHitScreen;
