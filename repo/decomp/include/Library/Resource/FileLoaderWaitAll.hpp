#pragma once

#include "Types.hpp"

struct S_001C4F04;

// 0xc bytes, as far as is known
struct S_001C4F04
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace al { void waitLoadDoneAllEntry(S_001C4F04* entries); } // 001C4F04
