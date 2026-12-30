#pragma once

#include "Player/PlayerActionAir.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionGraph;
class PlayerActionJump;
class PlayerActionMove_8;
class PlayerActionParts;
class PlayerCollision;
class PlayerGroundSpeedAverage;
class PlayerInput;
class PlayerJumpCounter;
class PlayerMoveDistance;
class PlayerProperty;
struct S_00173690_0;
struct S_00173B54_8;
struct S_00173B54_88;
struct S_00173B54___4;
struct S_C_003CC37C_58;

// 0xc bytes, as far as is known
struct S_00173690_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003CC37C_58
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_00173B54_8
{
    u8 unk0[0xc];
    PlayerProperty* unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
};

// 0xc bytes, as far as is known
struct S_00173B54___4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00173B54_88
{
    u8 unk0[0x4];
};

// How many jumps in a row the player has made, for the second and third jump; starts over when the player waits too long.
// 0xc bytes, as far as is known
class PlayerJumpCounter
{
public:
    PlayerJumpCounter(); // 001980CC
    void update(); // 00197F3C
    void countUp(); // 00198090

    PlayerActionGraph* mActionGraph; // 0
    u32 mFrame; // 4
    s32 mCount; // 8
};

// 0x70 bytes, as far as is known
class PlayerActionJump : public PlayerActionAir
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionJump, PlayerActionAir);
    PlayerActionJump(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerJumpCounter* jumpCounter, PlayerGroundSpeedAverage* groundSpeedAverage, PlayerActionMove_8* moveFrameResetter, PlayerMoveDistance* moveDistance); // 00173B54
    virtual void moveCollision(); // 00173784 v0C
    virtual void move(); // 00173A98 v10
    virtual void setup(); // 00173788 v14
    virtual void end(); // 00258AE4 v18

    s32 mHoldFrame; // 58
    s32 mSoundFrame; // 5C
    PlayerJumpCounter* mJumpCounter; // 60
    PlayerGroundSpeedAverage* mGroundSpeedAverage; // 64
    void* mMoveFrameResetter; // 68
    PlayerMoveDistance* mMoveDistance; // 6C
};

namespace rp { void startPlayerJump(PlayerProperty* property, PlayerInput* input, PlayerCollision* collision, f32 speed); } // 00173690
