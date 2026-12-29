#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionAir;
class PlayerActionFlag_4;
class PlayerActionParts;
class PlayerJumpHoldTimer;
struct S_0018E1C0;
struct S_0018E36C;
struct S_0018E36C_;
struct S_0018FD3C_4;
struct S_00258C50_0;
struct S_C_003CE898_0;
struct S_C_003CE898_50;

// 0x4 bytes, as far as is known
struct S_0018E1C0
{
    f32 unk0; // 0
};

// For how long holding the jump button makes a jump higher.
// 0xc bytes, as far as is known
class PlayerJumpHoldTimer
{
public:
    PlayerJumpHoldTimer(s32 maxFrame); // 0018FD90
    void update(bool isHold); // 0018FD3C
    bool isExtending(); // 0032C7A8

    s32 mMaxFrame; // 0
    s32 mFrame; // 4
    bool mIsReleased; // 8
    u8 unk9[0x3];
};

// 0x30 bytes, as far as is known
struct S_C_003CE898_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0xc bytes, as far as is known
struct S_0018E36C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0018E36C_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_00258C50_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003CE898_50
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0018FD3C_4
{
    u8 unk0[0x4];
};

// What the player's falls and jumps of all kinds have in common: gravity, steering with the pad and turning around in the air.
// 0x58 bytes, as far as is known
class PlayerActionAir : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionAir, PlayerAction);
    PlayerActionAir(PlayerActionParts* parts, PlayerActionFlag_4* a2); // 00258C50
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 002592D8 v0C
    virtual void move(); // 00258CD0 v10
    virtual void setup(); // 00259168 v14
    virtual void end(); // 00258B14 v18
    virtual void updateFront(); // 0018DEE0 v1C
    virtual f32 getGravityAccel(); // 0032C584 v20
    virtual f32 getMaxFallSpeed(); // 0032C59C v24
    virtual f32 getBrakeRate(); // 0032C600 v28
    virtual const char* getFallAnimName(); // 0032C60C v2C
    void createJumpHoldTimer(s32 maxFrame); // 0018E198
    void applyGravity(f32* verticalSpeed, const sead::Vector3f& upDir); // 0018E1C0
    void accelerate(const sead::Vector3f& inputDir, const sead::Vector3f& horizontalVelocity, f32 inputRate); // 0018E36C
    void resetJumpHoldTimer(); // 0018FD78

    PlayerActionParts* mParts; // 4
    PlayerJumpHoldTimer* mJumpHoldTimer; // 8
    bool mIsIgnoreInput; // C
    u8 unkD[0x3];
    s32 mAccelFrame; // 10
    bool mIsTurned; // 14
    u8 unk15[0x3];
    s32 mIgnoreInputFrame; // 18
    sead::Vector3f mStartFront; // 1C
    sead::Vector3f mStartSide; // 28
    bool mIsInvalidTurn; // 34
    u8 unk35[0x7];
    bool mIsBrakeAtMaxFallSpeed; // 3C
    u8 unk3D[0x3];
    PlayerActionFlag_4* mFlag; // 40
    f32 mAccelRate; // 44
    bool mIsInvalidSideMove; // 48
    u8 unk49[0x3];
    f32 mSideSpeedRate; // 4C
    s32 mWallTouchNum; // 50
    bool mIsTouchWall; // 54
    bool mIsBrakeWithoutInput; // 55
    bool mIsInvalidBackMove; // 56
    bool mIsHoldJumpFromStart; // 57
};

// 0x4 bytes, as far as is known
class PlayerActionFlag_4
{
public:
    virtual void sf00_4() {} // v00
    virtual void off() = 0; // v04

};
