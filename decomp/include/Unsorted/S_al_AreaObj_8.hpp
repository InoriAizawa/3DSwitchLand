#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x8 bytes, as far as is known
struct S_al_AreaObj_8
{
    u8 unk0[0x4];
    sead::Matrix34f* unk4; // 4
};
