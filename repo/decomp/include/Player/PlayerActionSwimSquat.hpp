#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerActionSwimSquat;
class PlayerCollisionSizeChanger;
class PlayerInput;
class PlayerProperty;
class PlayerSwimSquatState;
class PlayerWaterFlow;
struct S_00172C60__0;
struct S_0019F59C;
struct S_C_003CFCBC_14;

// 0x10 bytes, as far as is known
struct S_00172C60__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_C_003CFCBC_14
{
    s32 unk0; // 0
    u8 unk4; // 4
    u8 unk5[0x3];
};

// 0x4 bytes, as far as is known
struct S_0019F59C
{
    s32* unk0; // 0
};

// Crouching and creeping along the bottom under water.
// 0x20 bytes, as far as is known
class PlayerActionSwimSquat : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSwimSquat, PlayerAction);
    PlayerActionSwimSquat(PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger, PlayerWaterFlow* waterFlow, PlayerCountdown* countdown); // 0019F59C
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 0019F3B0 v0C
    virtual void move(); // 0019F434 v10
    virtual void setup(); // 0019F3C0 v14
    virtual void end(); // 001B4D20 v18
    void updateGravity(); // 0019F000
    void updateState(); // 0019F100
    void updateWaterFlow(); // 0019F200

    PlayerActionParts* mParts; // 4
    PlayerCollisionSizeChanger* mCollisionSizeChanger; // 8
    PlayerWaterFlow* mWaterFlow; // C
    u32 mResistFlowFrame; // 10
    PlayerSwimSquatState* mState; // 14
    s32 mStartFrame; // 18
    PlayerCountdown* mCountdown; // 1C
};

namespace rp { void calcPlayerSwimSquatVelocity(PlayerProperty* property, PlayerInput* input, f32 speed, f32 frontRate, f32 brakeRate); } // 00172C60
