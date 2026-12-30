#pragma once

#include "Types.hpp"

struct S_003287D4;
struct S_003287D4_50;
struct S_003287D4_50_28;
struct S_003287D4_50_28_1C;
struct S_003287D4_50_28_1C_0;
namespace al { class CameraTicket; }

// 0x2c bytes, as far as is known
struct S_003287D4_50
{
    u8 unk0[0x28];
    S_003287D4_50_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_003287D4_50_28_1C
{
    S_003287D4_50_28_1C_0* unk0; // 0
};

// 0x4c bytes, as far as is known
struct S_003287D4_50_28_1C_0
{
    u8 unk0[0x48];
    f32 unk48; // 48
};

// 0x2c bytes, as far as is known
struct S_003287D4_50_28
{
    u8 unk0[0x1c];
    S_003287D4_50_28_1C* unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
};

// 0x54 bytes, as far as is known
struct S_003287D4
{
    u8 unk0[0x50];
    S_003287D4_50* unk50; // 50
};

namespace rp { bool isEndDemoAnimCamera(al::CameraTicket* ticket); } // 003287F8
