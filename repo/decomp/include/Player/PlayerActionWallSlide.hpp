#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerActionWallJump.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerFrontWall;
class PlayerActionParts;
class PlayerActionWallSlide;
struct S_00171F10_;
struct S_0017533C_0;
struct S_C_003CC474_28;

// 0xc bytes, as far as is known
struct S_00171F10_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_0017533C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003CC474_28
{
    u8 unk0[0x4];
};

// The player clings to a wall for a moment, then slides down along it.
// 0x30 bytes, as far as is known
class PlayerActionWallSlide : public PlayerAction, public PlayerActionWallSlide_4
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionWallSlide, PlayerAction);
    PlayerActionWallSlide(PlayerActionParts* parts, IUsePlayerFrontWall* frontWall); // 0017533C
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 00174E08 v0C
    virtual void move(); // 00175030 v10
    virtual void setup(); // 00174E1C v14
    virtual void end(); // 001752A8 v18
    virtual void calcJumpDir(sead::Vector3f* outDir); // 00329CEC v1C
    void moveSide(); // 00174C28

    PlayerActionParts* mParts; // 8
    sead::Vector3f mWallNormal; // C
    bool mIsWallKeep; // 18
    u8 unk19[0x3];
    sead::Vector3f mReflectedFront; // 1C
    u32 mFrame; // 28
    IUsePlayerFrontWall* mFrontWall; // 2C
};
