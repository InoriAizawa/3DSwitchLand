#pragma once

#include "Types.hpp"

class PunpunStateShellAttackParam;
struct S_00272DF4;
struct S_C_003CF398_34;
struct S_C_003CF398_3C;

// 0x4 bytes, as far as is known
struct S_C_003CF398_3C
{
    S_00272DF4* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CF398_34
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
class PunpunStateShellAttackParam
{
public:
    s32* mAttackNum; // 0
    s32* mBrakeStep; // 4
    f32* mJumpHeight; // 8
    f32* mRiseSpeed; // C
    f32* mMoveSpeed; // 10
    s32* mAirWaitStep; // 14
    f32* mFallSpeed; // 18
    f32* mFallGravity; // 1C
    f32* mFallAirResistance; // 20
    s32* mLandWaitStep; // 24
    f32* mSpinSpeed; // 28
};
