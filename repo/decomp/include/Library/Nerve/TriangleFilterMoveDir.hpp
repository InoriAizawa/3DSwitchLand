#pragma once

#include "Library/Collision/TriangleFilterBase.hpp"
#include "Math/Vector.hpp"

namespace al { class Triangle; }
namespace al { class TriangleFilterMoveDir; }

// Leaves out the triangles that face where the mover is going, and what another filter doesn't want.
// 0xc bytes, as far as is known
class al::TriangleFilterMoveDir : public al::TriangleFilterBase
{
public:
    bool isInvalidTriangle(const al::Triangle& triangle); // 00364D2C

    sead::Vector3f* mMoveDir; // 4
    al::TriangleFilterBase* mFilter; // 8
};
