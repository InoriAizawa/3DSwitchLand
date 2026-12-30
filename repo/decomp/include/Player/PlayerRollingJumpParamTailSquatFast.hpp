#pragma once

#include "Player/PlayerRollingJumpParam.hpp"
#include "Types.hpp"

// The jump out of a raccoon's tail attack on the spot, with the squat charged or the player still moving.
// 0x4 bytes, as far as is known
class PlayerRollingJumpParamTailSquatFast : public PlayerRollingJumpParam
{
public:
    virtual f32 getFrontSpeed(f32 speed); // 0034C9CC v00
    virtual f32 getUpSpeed(); // 0034C99C v04
    virtual f32 getGravityAccel(f32 upSpeed); // 0034C984 v08
    virtual const char* getActionName(); // 0034C9B4 v0C

};
