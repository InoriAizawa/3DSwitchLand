#pragma once

#include "Player/PlayerRollingParam.hpp"
#include "Types.hpp"

// The roll out of a squat on the spot.
// 0x4 bytes, as far as is known
class PlayerRollingParamSquat : public PlayerRollingParam
{
public:
    virtual f32 getStartSpeed(); // 0032AFFC v00
    virtual f32 getBrakeStartFrame(); // 0032B044 v04
    virtual f32 getFrontBrakeRate(); // 0032B014 v08
    virtual f32 getSideBrakeRate(); // 0032B07C v0C
    virtual f32 getSideAccel(); // 0032B02C v10
    virtual f32 getSideSpeedMax(); // 0032B064 v14
    virtual const char* getActionName(); // 0032AFE4 v18
    virtual const char* getWearBoxActionName(); // 0032B094 v1C

};
