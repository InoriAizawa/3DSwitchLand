#pragma once

#include "Player/Triangle.hpp"
#include "Types.hpp"

struct S_001EAA2C;
namespace al { class BgmLineDirector; }

// 0x458 bytes, as far as is known
struct S_003BAE30
{
    S_001EAA2C* unk0; // 0
    u8 unk4[0x4];
    al::BgmLineDirector* unk8; // 8
    u8 unkC[0x8];
    f32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C[0x10];
    s8 unk2C; // 2C
    u8 unk2D[0x3];
    u8 unk30; // 30
    u8 unk31[0x7];
    al::Triangle unk38; // 38
    u8 unk94[0x3c4];
};
