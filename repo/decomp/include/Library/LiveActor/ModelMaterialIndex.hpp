#pragma once

#include "Types.hpp"

struct S_001D29E0;
struct S_001D29E0_;
struct S_001D29E0__0;
struct S_001D29E0__0_8;
struct S_001D29E0__0_8_170;
struct S_001D29E0__0_8_8;
namespace al { class ModelKeeper; }

// 0xc bytes, as far as is known
struct S_001D29E0__0
{
    u8 unk0[0x8];
    S_001D29E0__0_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001D29E0_
{
    S_001D29E0__0* unk0; // 0
};

// 0x178 bytes, as far as is known
struct S_001D29E0__0_8
{
    u8 unk0[0x8];
    S_001D29E0__0_8_8* unk8; // 8
    u8 unkC[0x164];
    S_001D29E0__0_8_170* unk170; // 170
    s32 unk174; // 174
};

// 0x28 bytes, as far as is known
struct S_001D29E0__0_8_170
{
    s32 unk0; // 0
    u8 unk4[0x18];
    s32 unk1C; // 1C
    u8 unk20[0x4];
    u8 unk24; // 24
    u8 unk25[0x3];
};

// 0xbc bytes, as far as is known
struct S_001D29E0__0_8_8
{
    u8 unk0[0xb4];
    s32 unkB4; // B4
    s32 unkB8; // B8
};

// 0xc4 bytes, as far as is known
struct S_001D29E0
{
    s32 unk0; // 0
    u8 unk4[0xbc];
    s32 unkC0; // C0
};

namespace al { s32 findModelMaterialIndex(al::ModelKeeper* modelKeeper, const char* materialName); } // 001D29E0
