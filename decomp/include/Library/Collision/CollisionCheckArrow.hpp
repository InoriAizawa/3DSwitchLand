#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class CollisionPartsFilterBase; }
namespace al { class TriangleFilterBase; }

namespace al { s32 checkStrikeArrow(const sead::Vector3f& start, const sead::Vector3f& arrow, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter); } // 001D41B0
