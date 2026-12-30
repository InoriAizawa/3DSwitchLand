#pragma once

#include "Types.hpp"

class PunpunBoomerangParam;
struct S_C_003CB218_60_0;
struct S_C_003CB218_68_4;

// 0x6c bytes, as far as is known
struct S_C_003CB218_60_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x4c];
    s32 unk68; // 68
};

// 0x4 bytes, as far as is known
struct S_C_003CB218_68_4
{
    s32 unk0; // 0
};

// The names are those of the actor's own parameter file.
// 0x10 bytes, as far as is known
class PunpunBoomerangParam
{
public:
    f32* mBrakeStrength; // 0
    s32* mStopStep; // 4
    f32* mReflectRate; // 8
    f32* mReachMin; // C
};
