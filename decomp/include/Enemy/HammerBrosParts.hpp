#pragma once

#include "Types.hpp"

class HammerBrosNrvAppear;
class HammerBrosNrvAttack;
class HammerBrosNrvBlowDown;
class HammerBrosNrvDead;
class HammerBrosNrvHipDropDown;
class HammerBrosNrvMove;
class HammerBrosNrvMoveFar;
class HammerBrosNrvPressDown;
class HammerBrosNrvPressDownBlow;

// 0x8 bytes, as far as is known
struct S_001354AC_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

extern HammerBrosNrvAppear sHammerBrosNrvAppear;
extern HammerBrosNrvMove sHammerBrosNrvMove;
extern HammerBrosNrvMoveFar sHammerBrosNrvMoveFar;
extern HammerBrosNrvAttack sHammerBrosNrvAttack;
extern HammerBrosNrvPressDown sHammerBrosNrvPressDown;
extern HammerBrosNrvPressDownBlow sHammerBrosNrvPressDownBlow;
extern HammerBrosNrvBlowDown sHammerBrosNrvBlowDown;
extern HammerBrosNrvHipDropDown sHammerBrosNrvHipDropDown;
extern HammerBrosNrvDead sHammerBrosNrvDead;
