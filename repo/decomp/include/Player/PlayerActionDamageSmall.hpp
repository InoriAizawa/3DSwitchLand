#pragma once

#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;
class PlayerCollision;
class PlayerDamageKeeper;
class PlayerInput;
class PlayerProperty;
class PlayerSound;

// The player stands still, hurt, and shrinks.
// 0x20 bytes, as far as is known
class PlayerActionDamageSmall : public PlayerAction, public IUsePlayerActionEnd
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionDamageSmall, PlayerAction);
    PlayerActionDamageSmall(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerInput* input, PlayerCollision* collision, PlayerSound* sound, PlayerDamageKeeper* damageKeeper); // 0018A388
    virtual bool isEnd(); // v08
    virtual void moveCollision(); // 0018A2C0 v0C
    virtual void move(); // 0018A370 v10
    virtual void setup(); // 0018A300 v14
    virtual void end(); // 0018A378 v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C

    IUsePlayerAnimator* mAnimator; // 8
    PlayerProperty* mProperty; // C
    PlayerInput* mInput; // 10
    PlayerCollision* mCollision; // 14
    PlayerSound* mSound; // 18
    PlayerDamageKeeper* mDamageKeeper; // 1C
};
