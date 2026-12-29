#pragma once

#include "Math/Vector.hpp"

namespace al { class Segment; }

// 0x18 bytes, as far as is known
class al::Segment
{
public:
    sead::Vector3f mStart; // 0
    sead::Vector3f mEnd; // C
};
