#pragma once

#include "Player/PlayerRollingParam.hpp"
#include "Types.hpp"

// A raccoon's roll out of the first frames of a dash's slide.
// 0x4 bytes, as far as is known
class PlayerRollingParamTailDash : public PlayerRollingParam
{
public:
    virtual f32 getStartSpeed(); // 0032EDF8 v00
    virtual f32 getBrakeStartFrame(); // 0032EE40 v04
    virtual f32 getFrontBrakeRate(); // 0032EE10 v08
    virtual f32 getSideBrakeRate(); // 0032EE78 v0C
    virtual f32 getSideAccel(); // 0032EE28 v10
    virtual f32 getSideSpeedMax(); // 0032EE60 v14
    virtual const char* getActionName(); // 0032EDE0 v18
    virtual const char* getWearBoxActionName(); // 0032EE90 v1C

};
