#pragma once

#include "Types.hpp"

namespace al { class ActorParamRebound; }

// 0xc bytes, as far as is known
class al::ActorParamRebound
{
public:
    f32 mReboundRate; // 0
    f32 mSpeedMinToRebound; // 4
    f32 mFrictionH; // 8
};
