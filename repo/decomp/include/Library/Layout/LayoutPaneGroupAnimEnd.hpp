#pragma once

#include "Types.hpp"

struct S_00332A74;
struct S_00332A74_0;
namespace al { class LayoutActor; }

// 0xc bytes, as far as is known
struct S_00332A74_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00332A74
{
    S_00332A74_0* unk0; // 0
};

namespace al { bool isPaneGroupAnimEnd(al::LayoutActor* layout, const char* groupName, s32 index); } // 00332A40
