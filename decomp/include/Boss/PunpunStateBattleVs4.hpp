#pragma once

#include "Boss/PunpunStateBattle.hpp"
#include "Types.hpp"

class Punpun;
class PunpunStateBattleVs4;
class PunpunStateBattleVs4NrvAirDie;
class PunpunStateBattleVs4NrvAirDiePressDown;
class PunpunStateBattleVs4NrvAirDown;
class PunpunStateBattleVs4NrvAirPressDown;
class PunpunStateBattleVs4NrvAttack;
class PunpunStateBattleVs4NrvDie;
class PunpunStateBattleVs4NrvDieHipDrop;
class PunpunStateBattleVs4NrvDiePressDown;
class PunpunStateBattleVs4NrvFireBallDown;
class PunpunStateBattleVs4NrvHipDropDown;
class PunpunStateBattleVs4NrvMove;
class PunpunStateBattleVs4NrvPressDown;
class PunpunStateBattleVs4NrvShellAttack;
class PunpunStateBattleVs4NrvTailDown;
class PunpunStateBattleVs4Param;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The names are those of the actor's own parameter file.
// 0x8 bytes, as far as is known
class PunpunStateBattleVs4Param
{
public:
    f32* mTurnDegreeMax; // 0
    f32* mBoomerangReach; // 4
};

// 0x44 bytes
class PunpunStateBattleVs4 : public PunpunStateBattle
{
public:
    PunpunStateBattleVs4(Punpun* punpun, const al::ActorInitInfo& info); // 00165A04
    virtual void kill(); // 001659C8 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00165694 v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00165334 v24
    virtual bool isDownByTrample(); // 003292E4 v28
    virtual bool isDownByHipDrop(); // 00329340 v2C
    virtual bool isDownInAir(); // 00329290 v30
    virtual bool isLookAtPlayer(); // 00329314 v3C

    PunpunStateBattleVs4Param* mBattleParam; // 40
};

extern PunpunStateBattleVs4NrvPressDown sPunpunStateBattleVs4NrvPressDown;
extern PunpunStateBattleVs4NrvHipDropDown sPunpunStateBattleVs4NrvHipDropDown;
extern PunpunStateBattleVs4NrvFireBallDown sPunpunStateBattleVs4NrvFireBallDown;
extern PunpunStateBattleVs4NrvTailDown sPunpunStateBattleVs4NrvTailDown;
extern PunpunStateBattleVs4NrvAirDown sPunpunStateBattleVs4NrvAirDown;
extern PunpunStateBattleVs4NrvAirPressDown sPunpunStateBattleVs4NrvAirPressDown;
extern PunpunStateBattleVs4NrvAirDie sPunpunStateBattleVs4NrvAirDie;
extern PunpunStateBattleVs4NrvAirDiePressDown sPunpunStateBattleVs4NrvAirDiePressDown;
extern PunpunStateBattleVs4NrvDiePressDown sPunpunStateBattleVs4NrvDiePressDown;
extern PunpunStateBattleVs4NrvDieHipDrop sPunpunStateBattleVs4NrvDieHipDrop;
extern PunpunStateBattleVs4NrvDie sPunpunStateBattleVs4NrvDie;
extern PunpunStateBattleVs4NrvShellAttack sPunpunStateBattleVs4NrvShellAttack;
extern PunpunStateBattleVs4NrvAttack sPunpunStateBattleVs4NrvAttack;
extern PunpunStateBattleVs4NrvMove sPunpunStateBattleVs4NrvMove;
