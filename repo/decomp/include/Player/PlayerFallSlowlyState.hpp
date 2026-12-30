#pragma once

#include "Player/IPlayerFallSlowlyState.hpp"
#include "Player/PlayerFallSlowlyState_4.hpp"
#include "Types.hpp"

// Only the first slow fall after leaving the ground brakes the fall; landing makes the next one the first again.
// 0xc bytes
class PlayerFallSlowlyState : public IPlayerFallSlowlyState, public PlayerFallSlowlyState_4
{
public:
    PlayerFallSlowlyState(); // 001B4C38
    virtual void start(); // 001B4C20 v00
    virtual bool isFirst(); // 0032E758 v04
    virtual bool isBrake(); // 0032E760 v08
    virtual void endBrake(); // 001B4C14 v0C
    virtual void reset(); // v10

    bool mIsFirst; // 8
    bool mIsBrake; // 9
    u8 unkA[0x2];
};
