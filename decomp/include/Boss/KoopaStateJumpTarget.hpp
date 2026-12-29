#pragma once

#include "Types.hpp"

class KoopaStateJumpParam;
struct S_0014D2B4_10_0;
struct S_0014D2B4_10_4;
struct S_0014D2B4_10_C;
struct S_0014D2B4_1C;

// 0x4 bytes, as far as is known
struct S_0014D2B4_10_0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0014D2B4_10_4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0014D2B4_10_C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0014D2B4_1C
{
    u8 unk0[0x4];
};

// The jump's numbers, from the actor's parameter file.
// 0x28 bytes, as far as is known
class KoopaStateJumpParam
{
public:
    s32* mFarJumpStep; // 0
    s32* mNearJumpStep; // 4
    f32* mNearJumpOffset; // 8
    s32* mAroundJumpStep; // C
    f32* mAroundJumpOffset; // 10
    s32* mTakeOffStep; // 14
    f32* mTurnDegree; // 18
    u8 unk1C[0x4];
    s32* mOpeningJumpNumFirstArea; // 20
    s32* mOpeningJumpNumOtherArea; // 24
};
