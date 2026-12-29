#pragma once

#include "Types.hpp"

// The names are those of the actor's own parameter file.
// 0x28 bytes, as far as is known
class EnemyStateAirDamageParam
{
public:
    f32* mGravityTrampled; // 0
    f32* mGravityHit; // 4
    f32* mAirResistanceTrampled; // 8
    f32* mTrampleStrength; // C
    f32* mFallStrengthHit; // 10
    f32* mReboundRateFloor; // 14
    f32* mReboundRateWall; // 18
    f32* mReboundMinSpeed; // 1C
    f32* mAirResistanceAbyss; // 20
    f32* mGroundFriction; // 24
};
