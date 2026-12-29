#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerProperty;

// How high the player is above the place of the jump, until the player is below it again.
// 0x1c bytes
class PlayerJumpHeight
{
public:
    PlayerJumpHeight(PlayerProperty* property); // 001BB48C
    virtual void start(); // 001BB3C8 v00
    virtual void end(); // 001BB3F0 v04
    void update(); // 001BB3FC

    bool mIsActive; // 4
    u8 unk5[0x3];
    PlayerProperty* mProperty; // 8
    sead::Vector3f mPrevPos; // C
    f32 mHeight; // 18
};
