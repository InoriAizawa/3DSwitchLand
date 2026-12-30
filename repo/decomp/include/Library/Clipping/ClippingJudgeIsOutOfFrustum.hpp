#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ClippingJudge; }
namespace al { class ViewFrustum; }
namespace sead { class Plane3f; }

// Says whether the camera sees something.
// 0x50 bytes, as far as is known
class al::ClippingJudge
{
public:
    ClippingJudge(); // 001C59C8
    void update(); // 001C595C
    bool isClipped(const sead::Vector3f& position, s32 farClipFlag, f32 radius, f32 nearClipDistance); // 003313F0
    bool isOutOfFrustum(const sead::Vector3f& position, f32 radius, f32 nearClipDistance); // 0033145C

    al::ViewFrustum* mFrustum; // 0
    sead::Plane3f* mPlanes; // 4
    sead::Vector3f unk8; // 8
    sead::Vector3f unk14; // 14
    sead::Vector3f unk20[4]; // 20
};
