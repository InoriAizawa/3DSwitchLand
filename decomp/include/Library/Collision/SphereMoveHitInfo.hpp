#pragma once

#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Types.hpp"

namespace al { class SphereMoveHitInfo; }

// Where a moving sphere touches a collision triangle; mMoveRate is the part of the way it has gone by then.
// 0x6c bytes, as far as is known
class al::SphereMoveHitInfo
{
public:
    SphereMoveHitInfo(); // 001676C4

    f32 mMoveRate; // 0
    sead::Vector3f mHitPosition; // 4
    al::Triangle mTriangle; // 10
};

namespace al { bool isLessMoveRate(const al::SphereMoveHitInfo& a, const al::SphereMoveHitInfo& b); } // 001676A8
