#pragma once

#include "Types.hpp"

// The names are those of the actor's own parameter file.
// 0xc bytes, as far as is known
class PunpunStateBattleVs2Param
{
public:
    f32* mTurnDegreeMax; // 0
    f32* mBoomerangReach; // 4
    s32* mDeathAreaDelayStep; // 8
};
