#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0027C190;
struct S_0027C190_;
struct S_0027C1B0;
struct S_0027C1B0_;
namespace sead { class Matrix33f; }

// 0x24 bytes, as far as is known
struct S_0027C190
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
};

// 0xc bytes, as far as is known
struct S_0027C190_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x30 bytes, as far as is known
struct S_0027C1B0_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_0027C1B0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

void makeMatrix(sead::Matrix34f* out, sead::Matrix33f* rotation, sead::Vector3f* translation); // 0027C190
namespace sead { void copyMatrix(sead::Matrix34f* out, sead::Matrix34f* matrix); } // 0027C1B0
