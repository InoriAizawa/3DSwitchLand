#pragma once

#include "Player/PlayerJumpBroadParam.hpp"
#include "Types.hpp"

// 0x4 bytes, as far as is known
class PlayerJumpBroadParamLong : public PlayerJumpBroadParam
{
public:
    virtual f32 getFrontSpeed(); // 0032B384 v00
    virtual f32 getGravityAccel(f32 upSpeed); // 0032B354 v04
    virtual f32 getUpSpeed(f32 upSpeed); // 0032B36C v08

};
