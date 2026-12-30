#pragma once

#include "Types.hpp"

class BrosStateMoveParam;
struct S_00272DF4;
struct S_C_003C7C58_14;
struct S_C_003C7C58_1C;

// 0x4 bytes, as far as is known
struct S_C_003C7C58_1C
{
    S_00272DF4* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C7C58_14
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
class BrosStateMoveParam
{
public:
    f32* mMaxHeight; // 0
    f32* mSpeed; // 4
    f32* mTurnSpeed; // 8
};
