#pragma once

#include "Player/PlayerRollingJumpParam.hpp"
#include "Types.hpp"

// The jump out of a raccoon's tail attack on the spot.
// 0x4 bytes, as far as is known
class PlayerRollingJumpParamTailSquat : public PlayerRollingJumpParam
{
public:
    virtual f32 getFrontSpeed(f32 speed); // 00345430 v00
    virtual f32 getUpSpeed(); // 00345400 v04
    virtual f32 getGravityAccel(f32 upSpeed); // 003453E8 v08
    virtual const char* getActionName(); // 00345418 v0C

};
