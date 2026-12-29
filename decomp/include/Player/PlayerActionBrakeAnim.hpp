#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;

// Plays an animation while the player's speed goes down by a rate.
// 0x10 bytes, as far as is known
class PlayerActionBrakeAnim : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionBrakeAnim, PlayerAction);
    PlayerActionBrakeAnim(PlayerActionParts* parts, const char* animName, f32 brakeRate); // 00196E58
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 00196D54 v0C
    virtual void move(); // 00196DE0 v10
    virtual void setup(); // 00196D9C v14
    virtual void end() {} // 0013DE44, v18

    PlayerActionParts* mParts; // 4
    const char* mAnimName; // 8
    f32 mBrakeRate; // C
};
