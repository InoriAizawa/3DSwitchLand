#pragma once

#include "Types.hpp"

struct S_001D376C;
struct S_001D3888_8;
struct S_001D3888_8_20;
namespace al { class BgmLineDirector; }

// 0xc bytes, as far as is known
struct S_001D376C
{
    u8 unk0[0x8];
    al::BgmLineDirector* unk8; // 8
};

// 0x24 bytes, as far as is known
struct S_001D3888_8
{
    u8 unk0[0x20];
    S_001D3888_8_20* unk20; // 20
};

// 0x11 bytes, as far as is known
struct S_001D3888_8_20
{
    u8 unk0[0x10];
    s8 unk10; // 10
};
