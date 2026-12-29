#pragma once

#include "Player/PlayerRollingJumpParam.hpp"
#include "Types.hpp"

// The jump out of the roll that began with a dash's slide, also for a raccoon.
// 0x4 bytes, as far as is known
class PlayerRollingJumpParamDash : public PlayerRollingJumpParam
{
public:
    virtual f32 getFrontSpeed(f32 speed); // 0032DE24 v00
    virtual f32 getUpSpeed(); // 0032DDF8 v04
    virtual f32 getGravityAccel(f32 upSpeed); // 0032DDE0 v08
    virtual const char* getActionName(); // 0032DE10 v0C

};
