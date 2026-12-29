#pragma once

#include "Math/Vector.hpp"

namespace al { class CheckInfoBase; }
namespace al { class CollisionPartsFilterBase; }
namespace al { class TriangleFilterBase; }

// 0xc bytes, as far as is known
class al::CheckInfoBase
{
public:
    sead::Vector3f* mPosition; // 0
    al::CollisionPartsFilterBase* mPartsFilter; // 4
    al::TriangleFilterBase* mTriangleFilter; // 8
};
