#pragma once

#include "Types.hpp"

class BunbunNrvAfterDie;
class BunbunNrvBattle1st;
class BunbunNrvBattle2nd;
class BunbunNrvDemo;
class BunbunNrvDemoAppear;
class BunbunNrvDie;
class BunbunNrvDiePressDown;
class BunbunNrvWaitPuppet;

// 0xe4 bytes, as far as is known
struct S_003037E4
{
    u8 unk0[0x68];
    s32 unk68; // 68
    s32 unk6C; // 6C
    u8 unk70[0x70];
    u8 unkE0; // E0
    u8 unkE1; // E1
    u8 unkE2[0x2];
};

extern BunbunNrvWaitPuppet sBunbunNrvWaitPuppet;
extern BunbunNrvDemoAppear sBunbunNrvDemoAppear;
extern BunbunNrvDemo sBunbunNrvDemo;
extern BunbunNrvBattle1st sBunbunNrvBattle1st;
extern BunbunNrvBattle2nd sBunbunNrvBattle2nd;
extern BunbunNrvDie sBunbunNrvDie;
extern BunbunNrvDiePressDown sBunbunNrvDiePressDown;
extern BunbunNrvAfterDie sBunbunNrvAfterDie;
