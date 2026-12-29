#pragma once

#include "Player/PlayerRollingJumpParam.hpp"
#include "Types.hpp"

// The jump out of the roll that began with a squat on the spot.
// 0x4 bytes, as far as is known
class PlayerRollingJumpParamSquat : public PlayerRollingJumpParam
{
public:
    virtual f32 getFrontSpeed(f32 speed); // 0032E198 v00
    virtual f32 getUpSpeed(); // 0032E168 v04
    virtual f32 getGravityAccel(f32 upSpeed); // 0032E150 v08
    virtual const char* getActionName(); // 0032E180 v0C

};
