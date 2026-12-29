#pragma once

#include "Types.hpp"

class PlayerBoomerangParam;
struct S_C_003CB000_60_0;
struct S_C_003CB000_68_28;
struct S_C_003CB000_68_2C;
struct S_C_003CB000_68_38;
struct S_C_003CB000_68_44;
struct S_C_003CB000_68_C;
struct S_C_003CB000_84;
struct S_C_003CB000_88;

// 0x74 bytes, as far as is known
struct S_C_003CB000_60_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x54];
    s32 unk70; // 70
};

// 0x4 bytes, as far as is known
struct S_C_003CB000_84
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CB000_68_28
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CB000_68_C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CB000_88
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CB000_68_38
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CB000_68_44
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CB000_68_2C
{
    s32 unk0; // 0
};

// The names are those of the actor's own parameter file.
// 0x48 bytes, as far as is known
class PlayerBoomerangParam
{
public:
    f32* mThrowHeight; // 0
    f32* mBrakePower; // 4
    f32* mReturnPower; // 8
    s32* mStopStep; // C
    f32* mSpeed; // 10
    f32* mReach; // 14
    f32* mGravity; // 18
    f32* mMaxFallSpeed; // 1C
    f32* mAbovePlayerHeight; // 20
    f32* mTurnDegreeMax; // 24
    s32* mLoseSightStep1; // 28
    s32* mLoseSightStep2; // 2C
    s32* mLoseSightStep3; // 30
    f32* mReflectRate; // 34
    s32* mBurnStep; // 38
    f32* mBurnAirResistance; // 3C
    f32* mBurnSlowDown; // 40
    s32* mBreakIntervalStep; // 44
};
