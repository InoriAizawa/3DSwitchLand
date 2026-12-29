#pragma once

#include "Types.hpp"

struct S_0014C104_8;
namespace cfl { class StoreData; }

// 0xc bytes, as far as is known
struct S_0014C104_8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u16* unk8; // 8
};

void updateCourseRecords(u16* bestTimes, cfl::StoreData* mii); // 0014C0E0
