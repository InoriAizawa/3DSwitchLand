#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00167744;
namespace al { class CollisionPartsFilterBase; }
namespace al { class HitSensor; }
namespace al { class TriangleFilterBase; }

// 0x4 bytes, as far as is known
struct S_00167744
{
    s32 unk0; // 0
};

namespace al { bool getFirstSensorOnArrow(sead::Vector3f* hitPosition, al::HitSensor** sensor, const sead::Vector3f& start, const sead::Vector3f& arrow, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter); } // 00167744
