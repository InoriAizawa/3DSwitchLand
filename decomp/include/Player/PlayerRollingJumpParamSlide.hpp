#pragma once

#include "Player/PlayerRollingJumpParam.hpp"
#include "Types.hpp"

// The jump out of the roll that began with a slide or a charged squat, also for a raccoon.
// 0x4 bytes, as far as is known
class PlayerRollingJumpParamSlide : public PlayerRollingJumpParam
{
public:
    virtual f32 getFrontSpeed(f32 speed); // 0032E52C v00
    virtual f32 getUpSpeed(); // 0032E4FC v04
    virtual f32 getGravityAccel(f32 upSpeed); // 0032E4E4 v08
    virtual const char* getActionName(); // 0032E514 v0C

};
