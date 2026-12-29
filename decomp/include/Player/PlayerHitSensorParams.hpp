#pragma once

#include "Player/PlayerHitSensorParam.hpp"

// Where the hit sensors are and how big, for one figure of the player.
// 0x30 bytes, as far as is known
class PlayerHitSensorParams
{
public:
    PlayerHitSensorParam mHead; // 0
    PlayerHitSensorParam mBody; // 10
    PlayerHitSensorParam mFoot; // 20
};
