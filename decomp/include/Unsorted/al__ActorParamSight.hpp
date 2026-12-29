#pragma once

#include "Types.hpp"

namespace al { class ActorParamSight; }

// 0xc bytes, as far as is known
class al::ActorParamSight
{
public:
    f32 mDistance; // 0
    f32 mDegreeH; // 4
    f32 mDegreeV; // 8
};
