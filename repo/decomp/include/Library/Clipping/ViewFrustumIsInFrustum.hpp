#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ViewFrustum; }
namespace sead { class Matrix44f; }

// 0x5c bytes, as far as is known
class al::ViewFrustum
{
public:
    ViewFrustum(); // 00260448
    void set(sead::Matrix34f* viewMtx, f32 fovyDegree, f32 aspect, f32 near, f32 far); // 0024DDF8
    bool isInsideLeft(const sead::Vector3f& position, f32 radius); // 003302C0
    bool isInsideRight(const sead::Vector3f& position, f32 radius); // 00330344
    bool isInsideBottom(const sead::Vector3f& position, f32 radius); // 003303C0
    void setByCameraMtx(sead::Matrix34f* cameraMtx, f32 fovyDegree, f32 aspect, f32 near, f32 far); // 001C01AC
    bool isInFrustum(const sead::Vector3f& position, f32 radius, f32 nearDistance); // 0033012C
    bool isInFrustumFar(const sead::Vector3f& position, f32 radius, f32 nearDistance, f32 farDistance); // 00330134
    void setStereo(sead::Matrix34f* viewMtx, sead::Matrix44f* projectionMtx); // 001C0084
    bool isInsideTop(const sead::Vector3f& pos, f32 radius); // 003300AC

    sead::Vector3f mSideDir; // 0
    sead::Vector3f mUpDir; // C
    sead::Vector3f mFrontDir; // 18
    sead::Vector3f mPosition; // 24
    f32 mTanX; // 30
    f32 mSecantX; // 34
    f32 mTanY; // 38
    f32 mSecantY; // 3C
    f32 mEyeOffset; // 40
    f32 mEyeTanLeft; // 44
    f32 mEyeSecantLeft; // 48
    f32 mEyeTanRight; // 4C
    f32 mEyeSecantRight; // 50
    f32 mNear; // 54
    f32 mFar; // 58
};
