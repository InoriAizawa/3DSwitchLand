#pragma once

#include "Types.hpp"

class ButtonHoldNrvDisable;
class ButtonHoldNrvPush;
class ButtonHoldNrvPushByCode;
class ButtonHoldNrvWait;
struct S_001960E8_18;
struct S_001960E8_18_0;
struct S_001960E8_1C;
struct S_001960E8_1C_0;

// 0x8 bytes, as far as is known
struct S_001960E8_1C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_001960E8_18_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001960E8_1C
{
    S_001960E8_1C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001960E8_18
{
    S_001960E8_18_0* unk0; // 0
};

extern ButtonHoldNrvWait sButtonHoldNrvWait;
extern ButtonHoldNrvPush sButtonHoldNrvPush;
extern ButtonHoldNrvPushByCode sButtonHoldNrvPushByCode;
extern ButtonHoldNrvDisable sButtonHoldNrvDisable;
