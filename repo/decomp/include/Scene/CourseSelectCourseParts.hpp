#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CourseMiniatureNrvReaction;
class KinopioHousePresentData;
class MysteryBoxData;
struct S_0019BB80_0;
struct S_0019BB80_68;
struct S_0019BB80_68_0;
struct S_0019BB80_6C;
struct S_0019BB80_6C_0;
struct S_0019BB80_70;
struct S_0019BB80_70_0;
struct S_00216EF8_0;
struct S_00216EF8_0_0;
struct S_00216EF8_0_0_0;
struct S_00216EF8_0_0_0_0;
struct S_00216EF8_0_0_0_0_0;
struct S_00216F2C;
struct S_00315A70;

// 0x1c bytes, as far as is known
struct S_0019BB80_70_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_0019BB80_68_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_0019BB80_6C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 unk18; // 18
};

// 0x14 bytes, as far as is known
struct S_0019BB80_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00216EF8_0
{
    S_00216EF8_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00216EF8_0_0
{
    S_00216EF8_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00216EF8_0_0_0
{
    S_00216EF8_0_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00216EF8_0_0_0_0
{
    S_00216EF8_0_0_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00216EF8_0_0_0_0_0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00216F2C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0019BB80_70
{
    S_0019BB80_70_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0019BB80_68
{
    S_0019BB80_68_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0019BB80_6C
{
    S_0019BB80_6C_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00315A70
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

bool isCourseCleared(s32 serialIndex); // 0025B8D8
MysteryBoxData* getMysteryBox(s32 serialIndex); // 0025B918
KinopioHousePresentData* getKinopioHousePresent(s32 serialIndex); // 0025B950

extern CourseMiniatureNrvReaction sCourseMiniatureNrvReaction;
extern sead::Vector3f sCourseMiniatureOffset;
extern sead::Vector3f sSignboardMiniatureOffset;
extern sead::Vector3f sCourseMiiIconOffset;
