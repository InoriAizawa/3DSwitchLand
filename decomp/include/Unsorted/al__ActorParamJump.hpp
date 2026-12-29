#pragma once

#include "Types.hpp"

namespace al { class ActorParamJump; }

// 0x8 bytes, as far as is known
class al::ActorParamJump
{
public:
    f32 mSpeedFront; // 0
    f32 mSpeedUp; // 4
};
