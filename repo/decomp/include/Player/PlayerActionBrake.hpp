#pragma once

#include "Player/PlayerActionBrake_4.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;
class PlayerCollision;
class PlayerProperty;

// 0x18 bytes, as far as is known
class PlayerActionBrake : public PlayerAction, public PlayerActionBrake_4
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionBrake, PlayerAction);
    PlayerActionBrake(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerCollision* collision); // 00181418
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 0018129C v0C
    virtual void move(); // 001812F4 v10
    virtual void setup(); // 001812AC v14
    virtual void vf18() {} // 0013DE44, v18
    virtual bool isEnd(); // v1C

    s32 mFrame; // 8
    IUsePlayerAnimator* mAnimator; // C
    PlayerProperty* mProperty; // 10
    PlayerCollision* mCollision; // 14
};
