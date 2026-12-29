#pragma once

#include "Types.hpp"

class ItemMoveParam;
struct S_0016CDFC_0;

// 0x18 bytes, as far as is known
struct S_0016CDFC_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// How an item falls and slides, on land and (from 10) in water.
// 0x20 bytes, as far as is known
class ItemMoveParam
{
public:
    ItemMoveParam(); // 00280164
    void setFast(); // 0025F250

    f32 mAccel; // 0
    f32 mGravityAccel; // 4
    f32 mGroundFriction; // 8
    f32 mAirFriction; // C
    f32 mAccelInWater; // 10
    f32 mGravityAccelInWater; // 14
    f32 mGroundFrictionInWater; // 18
    f32 mAirFrictionInWater; // 1C
};
