#pragma once

#include "Types.hpp"

class PunpunStateMoveParam;
struct S_00272DF4;
struct S_C_003CB2E4_14;
struct S_C_003CB2E4_1C;

// 0x4 bytes, as far as is known
struct S_C_003CB2E4_14
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CB2E4_1C
{
    S_00272DF4* unk0; // 0
};

// 0xc bytes, as far as is known
class PunpunStateMoveParam
{
public:
    f32* mJumpHeight; // 0
    f32* mJumpSpeed; // 4
    f32* mTurnSpeed; // 8
};
