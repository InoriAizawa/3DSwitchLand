#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_00288398_8;

// 0xc bytes, as far as is known
struct S_00288398_8
{
    s32 unk0; // 0
    s32 unk4; // 4
    const char* unk8; // 8
};

void nngxAddCmdlist(void* buffer, s32 size, bool isCopy); // 0028827C
void* __aeabi_vec_dtor(void* array, void* destructor, s32 elementSize, s32 num); // 0028835C
