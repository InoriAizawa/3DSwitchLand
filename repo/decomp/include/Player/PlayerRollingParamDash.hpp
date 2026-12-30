#pragma once

#include "Player/PlayerRollingParam.hpp"
#include "Types.hpp"

// The roll out of the first frames of a dash's slide: the fastest one.
// 0x4 bytes, as far as is known
class PlayerRollingParamDash : public PlayerRollingParam
{
public:
    virtual f32 getStartSpeed(); // 00329844 v00
    virtual f32 getBrakeStartFrame(); // 0032988C v04
    virtual f32 getFrontBrakeRate(); // 0032985C v08
    virtual f32 getSideBrakeRate(); // 003298C4 v0C
    virtual f32 getSideAccel(); // 00329874 v10
    virtual f32 getSideSpeedMax(); // 003298AC v14
    virtual const char* getActionName(); // 00329834 v18
    virtual const char* getWearBoxActionName(); // 003298DC v1C

};
