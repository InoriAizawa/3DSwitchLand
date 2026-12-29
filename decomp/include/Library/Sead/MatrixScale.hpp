#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00221B54;
struct S_00221B54_;
struct S_00221BA8;
struct S_00221BA8_;

// 0xc bytes, as far as is known
struct S_00221B54_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00221BA8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00221BA8_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x30 bytes, as far as is known
struct S_00221B54
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    s32 unk2C; // 2C
};

void makeScaleTranslationMatrix(sead::Matrix34f* out, sead::Vector3f* scale, sead::Vector3f* translation); // 00221B54
void makeSrtMatrix(sead::Matrix34f* out, sead::Vector3f* scale, sead::Vector3f* rotation, sead::Vector3f* translation); // 00221BA8
