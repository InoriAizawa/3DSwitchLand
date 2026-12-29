#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class ResVectorCurveKey; } }

// 0x10 bytes, as far as is known
class nw::anim::ResVectorCurveKey
{
public:
    sead::Vector3f mValue; // 0
    u32 mFlags; // C
};
