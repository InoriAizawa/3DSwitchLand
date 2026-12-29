#pragma once

#include "Player/PlayerJumpBroadParam.hpp"
#include "Types.hpp"

// 0x4 bytes, as far as is known
class PlayerJumpBroadParamShort : public PlayerJumpBroadParam
{
public:
    virtual f32 getFrontSpeed(); // 0032C4F4 v00
    virtual f32 getGravityAccel(f32 upSpeed); // 0032C4C4 v04
    virtual f32 getUpSpeed(f32 upSpeed); // 0032C4DC v08

};
