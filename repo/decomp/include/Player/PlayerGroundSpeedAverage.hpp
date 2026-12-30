#pragma once

#include "Types.hpp"

class PlayerCollision;
class PlayerProperty;

// The average of the player's speed over the last frames on the ground, at most 30.
// 0x90 bytes
class PlayerGroundSpeedAverage
{
public:
    PlayerGroundSpeedAverage(); // 001BA7EC
    virtual void reset(); // 001BA6A0 v00
    virtual f32 getAverage(); // 0032F174 v04
    void update(); // 001BA6B0

    PlayerProperty* mProperty; // 4
    PlayerCollision* mCollision; // 8
    f32 mSpeeds[30]; // C
    u32 mIndex; // 84
    u32 mSpeedNum; // 88
    f32 mAverage; // 8C
};
