#pragma once

#include "Types.hpp"

namespace al { class ActorParamMove; }

// 0x18 bytes, as far as is known
class BunbunKouraAttackParam
{
public:
    s32* mAttackTime; // 0
    s32* mBrakeTime; // 4
    al::ActorParamMove* mSignMove; // 8
    al::ActorParamMove* mAttackMove; // C
    al::ActorParamMove* mBrakeMove; // 10
    al::ActorParamMove* mStopMove; // 14
};
