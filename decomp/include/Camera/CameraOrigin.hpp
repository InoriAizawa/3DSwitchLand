#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00149244;
namespace al { class LayoutCameraInfo; }

// 0xc bytes, as far as is known
struct S_00149244
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x34 bytes, as far as is known
class al::LayoutCameraInfo
{
public:
    sead::Vector3f mCameraPos; // 0
    sead::Vector3f mCameraFrontDir; // C
    sead::Vector3f mPlayerPos; // 18
    f32 mDistance; // 24
    f32 mLimitParallax; // 28
    f32 mStereoLevel; // 2C
    f32 mFovyDegree; // 30
};

namespace rp { void calcCameraOrigin(sead::Vector3f* origin, const sead::Vector3f& trans); } // 00149244
namespace al { f32 getCameraStereoLevel(al::LayoutCameraInfo* a1); } // 001492A0
