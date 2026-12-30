#pragma once

#include "Player/PlayerRollingParam.hpp"
#include "Types.hpp"

// A raccoon's tail attack out of a squat on the spot; the player stays there.
// 0x4 bytes, as far as is known
class PlayerRollingParamTailSquat : public PlayerRollingParam
{
public:
    virtual f32 getStartSpeed(); // 0032EEC8 v00
    virtual f32 getBrakeStartFrame(); // 0032EF10 v04
    virtual f32 getFrontBrakeRate(); // 0032EEE0 v08
    virtual f32 getSideBrakeRate(); // 0032EF48 v0C
    virtual f32 getSideAccel(); // 0032EEF8 v10
    virtual f32 getSideSpeedMax(); // 0032EF30 v14
    virtual const char* getActionName(); // 0032EEB0 v18
    virtual const char* getWearBoxActionName(); // 0032EF60 v1C

};
