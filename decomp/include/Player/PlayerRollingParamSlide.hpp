#pragma once

#include "Player/PlayerRollingParam.hpp"
#include "Types.hpp"

// The roll out of a slide after its first frames, or out of a squat that is charged or still moving.
// 0x4 bytes, as far as is known
class PlayerRollingParamSlide : public PlayerRollingParam
{
public:
    virtual f32 getStartSpeed(); // 0032C030 v00
    virtual f32 getBrakeStartFrame(); // 0032C078 v04
    virtual f32 getFrontBrakeRate(); // 0032C048 v08
    virtual f32 getSideBrakeRate(); // 0032C0B0 v0C
    virtual f32 getSideAccel(); // 0032C060 v10
    virtual f32 getSideSpeedMax(); // 0032C098 v14
    virtual const char* getActionName(); // 0032C020 v18
    virtual const char* getWearBoxActionName(); // 0032C0C8 v1C

};
