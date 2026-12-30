#pragma once

#include "Types.hpp"

// Virtual functions: start speed, frame from which the player brakes, brake rate to the front and to the side, acceleration and highest speed to the side, name of the animation without and with a propeller box.
// 0x4 bytes, as far as is known
class PlayerRollingParam
{
public:
    virtual f32 getStartSpeed() = 0; // v00
    virtual f32 getBrakeStartFrame() = 0; // v04
    virtual f32 getFrontBrakeRate() = 0; // v08
    virtual f32 getSideBrakeRate() = 0; // v0C
    virtual f32 getSideAccel() = 0; // v10
    virtual f32 getSideSpeedMax() = 0; // v14
    virtual const char* getActionName() = 0; // v18
    virtual const char* getWearBoxActionName() = 0; // v1C

};
