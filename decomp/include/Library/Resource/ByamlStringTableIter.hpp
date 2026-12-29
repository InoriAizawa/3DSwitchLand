#pragma once

#include "Types.hpp"

struct S_0028B374;
struct S_0028B510_0;

// 0x4 bytes, as far as is known
struct S_0028B374
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0028B510_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

void nngxMoveCommandbufferPointer(s32 size); // 0028B35C
namespace nn { namespace fnd { void convertDaysToDate(s32* year, s32* month, s32* day, s32 days); } } // 0028B374
