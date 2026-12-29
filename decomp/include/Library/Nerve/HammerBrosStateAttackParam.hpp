#pragma once

#include "Types.hpp"

// 0x10 bytes, as far as is known
class HammerBrosStateAttackParam
{
public:
    s32* mAttackInterval; // 0
    s32* mReleaseStep; // 4
    f32* mTurnSpeed; // 8
    s32* mAttackEndStep; // C
};
