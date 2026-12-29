#pragma once

#include "Types.hpp"

// Virtual functions: speed to the front and speed of the jump, each from the speed before it, gravity, and the animation's name.
// 0x4 bytes, as far as is known
class PlayerRollingJumpParam
{
public:
    virtual f32 getFrontSpeed(f32 speed) = 0; // v00
    virtual f32 getUpSpeed() = 0; // v04
    virtual f32 getGravityAccel(f32 upSpeed) = 0; // v08
    virtual const char* getActionName() = 0; // v0C

};
