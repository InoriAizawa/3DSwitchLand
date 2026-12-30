#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0027CA28;
struct S_0027CA60;
struct S_0027CA60_;
struct S_0027CAAC;
struct S_0027CAD4;
struct S_0027CB40;
struct S_0027CB40_;
struct S_0027CB5C;
struct S_0027CB5C_;
struct S_0027CB78;
struct S_0027CB78_0;
struct S_0027CBD0;
struct S_0027CBD0_;
struct S_0027CBD0__;
namespace sead { class Matrix33f; }

// 0x3c bytes, as far as is known
struct S_0027CA28
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    u8 unk14[0x4];
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    u8 unk28[0x4];
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
};

// 0x40 bytes, as far as is known
struct S_0027CA60_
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
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_0027CA60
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
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_0027CAAC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_0027CAD4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0xc bytes, as far as is known
struct S_0027CB40
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0027CB40_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0027CB5C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0027CB5C_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x24 bytes, as far as is known
struct S_0027CBD0_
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
struct S_0027CBD0__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0027CBD0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0027CB78
{
    S_0027CB78_0* unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_0027CB78_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

f32 normalizeVector(sead::Vector2f* vector); // 0027CB00
void multiplyComponents(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b); // 0027CB78
void transformVector(sead::Vector3f* out, sead::Matrix34f* matrix, sead::Vector3f* vector); // 0027CB94
void rotateVector(sead::Vector3f* out, sead::Matrix33f* matrix, sead::Vector3f* vector); // 0027CBD0
void rotateVector(sead::Vector3f* out, sead::Matrix34f* matrix, sead::Vector3f* vector); // 0027CC04
