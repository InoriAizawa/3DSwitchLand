#pragma once

#include "Types.hpp"

class BombHeiTailNrvBlowDown;
class BombHeiTailNrvExplosion;
class BombHeiTailNrvFall;
class BombHeiTailNrvFireBallHit;
class BombHeiTailNrvLand;
class BombHeiTailNrvLaunchFall;
class BombHeiTailNrvRailFall;
class BombHeiTailNrvWait;

// 0x4 bytes, as far as is known
struct S_00193530_7C
{
    u8 unk0[0x4];
};

extern BombHeiTailNrvLaunchFall sBombHeiTailNrvLaunchFall;
extern BombHeiTailNrvRailFall sBombHeiTailNrvRailFall;
extern BombHeiTailNrvFall sBombHeiTailNrvFall;
extern BombHeiTailNrvLand sBombHeiTailNrvLand;
extern BombHeiTailNrvExplosion sBombHeiTailNrvExplosion;
extern BombHeiTailNrvFireBallHit sBombHeiTailNrvFireBallHit;
extern BombHeiTailNrvBlowDown sBombHeiTailNrvBlowDown;
extern BombHeiTailNrvWait sBombHeiTailNrvWait;
