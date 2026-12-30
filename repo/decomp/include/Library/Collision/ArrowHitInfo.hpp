#pragma once

#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Types.hpp"

namespace al { class ArrowHitInfo; }

// Where an arrow (a segment) hits a collision triangle.
// 0x88 bytes, as far as is known
class al::ArrowHitInfo
{
public:
    al::Triangle mTriangle; // 0
    f32 mDistance; // 5C
    sead::Vector3f mHitPosition; // 60
    u8 unk6C[0x18];
    u8 mHitLocation; // 84
    u8 unk85[0x3];
};
