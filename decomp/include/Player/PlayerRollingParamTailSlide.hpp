#pragma once

#include "Player/PlayerRollingParam.hpp"
#include "Types.hpp"

// The roll of a raccoon figure after the slide's first frames, with the tail out.
// 0x4 bytes, as far as is known
class PlayerRollingParamTailSlide : public PlayerRollingParam
{
public:
    virtual f32 getStartSpeed(); // 0032F1E0 v00
    virtual f32 getBrakeStartFrame(); // 0032F228 v04
    virtual f32 getFrontBrakeRate(); // 0032F1F8 v08
    virtual f32 getSideBrakeRate(); // 0032F260 v0C
    virtual f32 getSideAccel(); // 0032F210 v10
    virtual f32 getSideSpeedMax(); // 0032F248 v14
    virtual const char* getActionName(); // 0032F1C8 v18
    virtual const char* getWearBoxActionName(); // 0032F278 v1C

};
