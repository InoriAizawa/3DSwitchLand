#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_00249610;

// 0x40 bytes, as far as is known
struct S_00249610
{
    u8 unk0[0x10];
    sead::Matrix34f unk10; // 10
};

void insertionSortList(sead::ListImpl* list, s32 offset, void* compare); // 00249624
