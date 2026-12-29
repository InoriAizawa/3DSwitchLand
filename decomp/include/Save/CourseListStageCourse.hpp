#pragma once

#include "Types.hpp"

struct S_003295E8_0;
struct S_003295E8_0_0;
struct S_003295E8_0_0_0;
struct S_003295E8_0_0_0_0;
struct S_003295E8_0_0_0_0_0;

// 0x4 bytes, as far as is known
struct S_003295E8_0_0
{
    S_003295E8_0_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003295E8_0_0_0
{
    S_003295E8_0_0_0_0* unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003295E8_0_0_0_0
{
    S_003295E8_0_0_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003295E8_0_0_0_0_0
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003295E8_0
{
    S_003295E8_0_0* unk0; // 0
    s32 unk4; // 4
};

s32 getStageCourseNum(); // 003295D0
const char* getCourseMiniatureName(s32 unused, s32 serialIndex); // 00329670
