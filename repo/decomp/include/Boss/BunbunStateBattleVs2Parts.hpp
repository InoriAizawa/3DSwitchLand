#pragma once

#include "Types.hpp"

class BunbunStateBattleVs2NrvDie;
class BunbunStateBattleVs2NrvDiePressDown;
class BunbunStateBattleVs2NrvFireBallDown;
class BunbunStateBattleVs2NrvKouraAttack;
class BunbunStateBattleVs2NrvPressDown;
class BunbunStateBattleVs2NrvRecover;
class BunbunStateBattleVs2NrvRecoverSign;
class BunbunStateBattleVs2NrvSpinAttack;
class BunbunStateBattleVs2NrvTailDown;
class BunbunStateBattleVs2NrvTired;
class BunbunStateBattleVs2NrvWait;
struct S_00158550_10;
struct S_00158550_10_0;
struct S_00158550_10_0_0;

// 0x4 bytes, as far as is known
struct S_00158550_10
{
    S_00158550_10_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_00158550_10_0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00158550_10_0
{
    S_00158550_10_0_0* unk0; // 0
};

extern BunbunStateBattleVs2NrvWait sBunbunStateBattleVs2NrvWait;
extern BunbunStateBattleVs2NrvSpinAttack sBunbunStateBattleVs2NrvSpinAttack;
extern BunbunStateBattleVs2NrvTired sBunbunStateBattleVs2NrvTired;
extern BunbunStateBattleVs2NrvRecoverSign sBunbunStateBattleVs2NrvRecoverSign;
extern BunbunStateBattleVs2NrvRecover sBunbunStateBattleVs2NrvRecover;
extern BunbunStateBattleVs2NrvPressDown sBunbunStateBattleVs2NrvPressDown;
extern BunbunStateBattleVs2NrvFireBallDown sBunbunStateBattleVs2NrvFireBallDown;
extern BunbunStateBattleVs2NrvTailDown sBunbunStateBattleVs2NrvTailDown;
extern BunbunStateBattleVs2NrvKouraAttack sBunbunStateBattleVs2NrvKouraAttack;
extern BunbunStateBattleVs2NrvDie sBunbunStateBattleVs2NrvDie;
extern BunbunStateBattleVs2NrvDiePressDown sBunbunStateBattleVs2NrvDiePressDown;
