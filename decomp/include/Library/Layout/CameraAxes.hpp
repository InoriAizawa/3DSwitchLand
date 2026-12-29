#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00295E54_;
struct S_0039510C;
namespace nn { namespace ulcd { class CameraAxes; } }
namespace nn { namespace ulcd { class StereoCamera; } }
namespace sead { class Matrix44f; }

// 0x24 bytes, as far as is known
class nn::ulcd::CameraAxes
{
public:
    sead::Vector3f mRightDir; // 0
    sead::Vector3f mUpDir; // C
    sead::Vector3f mTargetDir; // 18
};

// 0xc bytes, as far as is known
struct S_00295E54_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0039510C
{
    s32 unk0; // 0
};

// 0x60 bytes, as far as is known
class nn::ulcd::StereoCamera
{
public:
    StereoCamera(); // 00295E40
    void Initialize(); // 00295760
    f32 GetCoefficientForParallax(); // 00338824
    void SetLimitParallax(f32 limitParallax); // 00241550
    void CalculateMatrices(sead::Matrix44f* projLeft, sead::Matrix34f* viewLeft, sead::Matrix44f* projRight, sead::Matrix34f* viewRight, f32 depthLevel, f32 factor, s32 pivot); // 0024103C
    void CalculateMatricesReal(sead::Matrix44f* projLeft, sead::Matrix34f* viewLeft, sead::Matrix44f* projRight, sead::Matrix34f* viewRight, f32 depthLevel, f32 factor, s32 pivot); // 00295914
    void SetBaseCamera(sead::Matrix34f* view); // 00241580
    void SetBaseFrustum(sead::Matrix44f* projection); // 00295850
    void SetBaseFrustum(f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far); // 002958F8

    f32 mLeft; // 0
    f32 mRight; // 4
    f32 mBottom; // 8
    f32 mTop; // C
    f32 mNear; // 10
    f32 mFar; // 14
    sead::Vector3f mPosition; // 18
    sead::Vector3f mRightDir; // 24
    sead::Vector3f mUpDir; // 30
    sead::Vector3f mTargetDir; // 3C
    f32 mLimitParallax; // 48
    f32 mLevelWidth; // 4C
    f32 mDepthLevel; // 50
    f32 mNearClip; // 54
    f32 mFarClip; // 58
    f32 mHalfEyeDistance; // 5C
};

namespace nn { namespace math { void MTX44FrustumPivot(sead::Matrix44f* out, s32 pivot, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far); } } // 002333D0
namespace nn { namespace math { void MTX44PerspectivePivot(sead::Matrix44f* out, s32 pivot, f32 fovy, f32 aspect, f32 near, f32 far); } } // 00295524
namespace nn { namespace math { f32 CosFIdx(f32 index); } } // 002956D4
namespace nn { namespace nstd { s32 TSNPrintf(const char* buffer, s32 size, const char* format, ...); } } // 0029573C
namespace nn { namespace ulcd { void CalcPoseFromViewMatrix(sead::Matrix34f* view, sead::Vector3f* position, nn::ulcd::CameraAxes* axes); } } // 00295E54
namespace nn { namespace math { void MTX34LookAtOriginFromZ(sead::Matrix34f* out, f32 distance); } } // 002F5588
namespace nn { namespace nstd { s32 TVSNPrintf(const char* buffer, s32 size, const char* format, void* args); } } // 0039510C

extern s32 sIdentityMtx34Guard;
extern s32 sIdentityMtx44Guard;
extern sead::Matrix34f sIdentityMtx34;
extern sead::Matrix44f sIdentityMtx44;
