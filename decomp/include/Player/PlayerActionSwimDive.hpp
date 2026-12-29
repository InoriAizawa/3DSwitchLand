#pragma once

#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;
class IUsePlayerInputFrame;
class PlayerActionParts;
class PlayerActionSwimDive;
class PlayerAttack;
class PlayerCollision;
class PlayerEffect;
class PlayerInput;
class PlayerProperty;
class PlayerSound;
struct S_00171CD4_10;
struct S_00171CD4_18;
struct S_00171CD4_8;
struct S_00171CD4_C_0;

// 0x10 bytes, as far as is known
struct S_00171CD4_C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00171CD4_8
{
    s32* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00171CD4_10
{
    u8 unk0[0x8];
};

// The parts of the player that every action works with.
// 0x24 bytes, as far as is known
class PlayerActionParts
{
public:
    PlayerActionParts(PlayerProperty* property, IUsePlayerAnimator* animator, PlayerEffect* effect, PlayerSound* sound, PlayerCollision* collision, PlayerInput* input, IUsePlayerInputFrame* inputTriggerResetter, PlayerAttack* attack, f32 a9) : mProperty(property), mAnimator(animator), mEffect(effect), mSound(sound), mCollision(collision), mInput(input), mInputTriggerResetter(inputTriggerResetter), mAttack(attack), unk20(a9) {}
    PlayerProperty* mProperty; // 0
    IUsePlayerAnimator* mAnimator; // 4
    PlayerEffect* mEffect; // 8
    PlayerSound* mSound; // C
    PlayerCollision* mCollision; // 10
    PlayerInput* mInput; // 14
    IUsePlayerInputFrame* mInputTriggerResetter; // 18
    PlayerAttack* mAttack; // 1C
    f32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_00171CD4_18
{
    s32* unk0; // 0
};

// 0x10 bytes, as far as is known
class PlayerActionSwimDive : public PlayerAction, public IUsePlayerActionEnd
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSwimDive, PlayerAction);
    PlayerActionSwimDive(PlayerActionParts* parts); // 00171CD4
    virtual bool isEnd(); // v08
    virtual void moveCollision(); // 00171AC0 v0C
    virtual void move(); // 00171BD8 v10
    virtual void setup(); // 00171B08 v14
    virtual void end(); // 0013DE44 v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C

    PlayerActionParts* mParts; // 8
    bool mIsSlow; // C
    u8 unkD[0x3];
};
