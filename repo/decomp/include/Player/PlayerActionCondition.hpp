#pragma once

#include "Types.hpp"

// When a player action goes over to the next one. By itself it is met when a condition that was checked earlier in the frame was.
// 0x4 bytes, as far as is known
class PlayerActionCondition
{
public:
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual bool isMet() = 0; // v08
    virtual void setup() = 0; // v0C

};
