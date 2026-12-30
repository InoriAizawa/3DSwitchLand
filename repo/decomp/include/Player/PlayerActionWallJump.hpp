#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerActionWallJump;
class PlayerActionWallSlide_4;
class PlayerJumpHeight;
class PlayerWallTouchInfo;
struct S_00197EE8__8;

// 0x6c bytes, as far as is known
struct S_00197EE8__8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC[0x60];
};

// 0x4 bytes, as far as is known
class PlayerActionWallSlide_4
{
public:
    virtual void calcJumpDir(sead::Vector3f* outDir) = 0; // v00

};

// The jump off a wall.
// 0x64 bytes, as far as is known
class PlayerActionWallJump : public PlayerActionAir
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionWallJump, PlayerActionAir);
    PlayerActionWallJump(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerActionWallSlide_4* wallSlide, PlayerWallTouchInfo* wallTouchInfo, PlayerJumpHeight* jumpHeight); // 00197EE8
    virtual void move(); // 00197E04 v10
    virtual void setup(); // 00197C7C v14
    virtual void end(); // 00197EB8 v18
    virtual f32 getGravityAccel(); // 0032D6C4 v20

    PlayerActionWallSlide_4* mWallSlide; // 58
    PlayerWallTouchInfo* mWallTouchInfo; // 5C
    PlayerJumpHeight* mJumpHeight; // 60
};
