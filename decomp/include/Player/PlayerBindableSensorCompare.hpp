#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerBindableSensor;
struct S_0039AC78;
struct S_0039AC78_;

// 0x8 bytes, as far as is known
struct S_0039AC78
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0039AC78_
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

void constructMatrix34f(sead::Matrix34f* mtx); // 0039AC74
namespace rp { s32 comparePlayerBindableSensor(PlayerBindableSensor* a, PlayerBindableSensor* b); } // 0039AC78
