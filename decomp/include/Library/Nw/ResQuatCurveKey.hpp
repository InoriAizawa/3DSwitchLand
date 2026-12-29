#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class ResQuatCurveKey; } }

// 0x14 bytes, as far as is known
class nw::anim::ResQuatCurveKey
{
public:
    sead::Quatf mValue; // 0
    u32 mFlags; // 10
};
