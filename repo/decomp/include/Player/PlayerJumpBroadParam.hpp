#pragma once

#include "Types.hpp"

// The speeds of the long jump: far within the first frames of a slide, shorter and higher after them.
// 0x4 bytes, as far as is known
class PlayerJumpBroadParam
{
public:
    virtual f32 getFrontSpeed() = 0; // v00
    virtual f32 getGravityAccel(f32 upSpeed) = 0; // v04
    virtual f32 getUpSpeed(f32 upSpeed) = 0; // v08

};
