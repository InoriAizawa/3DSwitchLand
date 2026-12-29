#pragma once

#include "Player/PlayerActionConditionDashSquat.hpp"
#include "Player/PlayerActionMove_8.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;
class PlayerActionMove;
class PlayerAttack;
class PlayerCollision;
class PlayerFigureStatus;
class PlayerInput;
class PlayerProperty;
class PlayerSound;
class PlayerSuperStarDashCounter;
struct S_001B99F0;
struct S_C_003D045C_38;

// 0x4 bytes, as far as is known
struct S_C_003D045C_38
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_001B99F0
{
    IUsePlayerAnimator* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Walking and running; mAnimLevel goes from 0 for standing over 1 for walking and 2 for running to 3 for the dash with the star.
// 0x44 bytes, as far as is known
class PlayerActionMove : public PlayerAction, public PlayerActionMove_4, public PlayerActionMove_8
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionMove, PlayerAction);
    PlayerActionMove(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerInput* input, PlayerCollision* collision, PlayerSound* sound, PlayerAttack* attack, PlayerSuperStarDashCounter* superStarDashCounter, PlayerFigureStatus* figureStatus); // 001A46C0
    virtual bool isDash(); // v08
    virtual void moveCollision(); // 001A3D30 v0C
    virtual void move(); // 001A3F00 v10
    virtual void setup(); // 001A3D40 v14
    virtual void end(); // 001A4684 v18
    virtual void resetFrame(); // v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    void updateAnimRate(bool isBrake, f32 speed); // 001A3930
    void updateAnimBlend(bool isBrake, f32 speed); // 001A3A50

    IUsePlayerAnimator* mAnimator; // C
    PlayerProperty* mProperty; // 10
    PlayerInput* mInput; // 14
    PlayerCollision* mCollision; // 18
    PlayerSound* mSound; // 1C
    PlayerAttack* mAttack; // 20
    S_001B99F0* unk24; // 24
    PlayerSuperStarDashCounter* mSuperStarDashCounter; // 28
    f32 mAnimLevel; // 2C
    f32 mDashStartRate; // 30
    u32 mDashStartFrame; // 34
    s32 mFrame; // 38
    PlayerFigureStatus* mFigureStatus; // 3C
    u32 mFullSpeedFrame; // 40
};

namespace rp { f32 accelPlayerSpeed(f32 speed, f32 maxSpeed, f32 accel); } // 00173578
namespace rp { f32 cutPlayerSpeed(f32 speed, f32 minSpeed); } // 001735A8
void func_001B99F0(S_001B99F0* a0, IUsePlayerAnimator* a1); // 001B99F0
namespace rp { f32 brakePlayerSpeed(u32 brakeFrame, f32 speed); } // 0025285C
