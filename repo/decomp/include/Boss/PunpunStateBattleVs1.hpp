#pragma once

#include "Boss/PunpunStateBattle.hpp"
#include "Types.hpp"

class Punpun;
class PunpunStateBattleVs1;
class PunpunStateBattleVs1NrvAirDie;
class PunpunStateBattleVs1NrvAirDiePressDown;
class PunpunStateBattleVs1NrvAirDown;
class PunpunStateBattleVs1NrvAirPressDown;
class PunpunStateBattleVs1NrvAttack;
class PunpunStateBattleVs1NrvDie;
class PunpunStateBattleVs1NrvDieHipDrop;
class PunpunStateBattleVs1NrvDiePressDown;
class PunpunStateBattleVs1NrvFireBallDown;
class PunpunStateBattleVs1NrvHipDropDown;
class PunpunStateBattleVs1NrvMove;
class PunpunStateBattleVs1NrvPressDown;
class PunpunStateBattleVs1NrvShellAttack;
class PunpunStateBattleVs1NrvTailDown;
class PunpunStateBattleVs1Param;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The names are those of the actor's own parameter file.
// 0x8 bytes, as far as is known
class PunpunStateBattleVs1Param
{
public:
    f32* mTurnDegreeMax; // 0
    f32* mBoomerangReach; // 4
};

// The first fight, with one boomerang.
// 0x44 bytes
class PunpunStateBattleVs1 : public PunpunStateBattle
{
public:
    PunpunStateBattleVs1(Punpun* punpun, const al::ActorInitInfo& info); // 00164284
    virtual void kill(); // 00164248 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00163F40 v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00163BE8 v24
    virtual bool isDownByTrample(); // 003290F4 v28
    virtual bool isDownByHipDrop(); // 00329150 v2C
    virtual bool isDownInAir(); // 003290A0 v30
    virtual bool isLookAtPlayer(); // 00329124 v3C

    PunpunStateBattleVs1Param* mBattleParam; // 40
};

extern u8 data_003CFE4C[];
extern u8 data_003CFE78[];
extern u8 data_003D05EC[];
extern u8 data_003D0A28[];
extern u8 data_003D0D1C[];
extern u8 data_003D148C[];
extern u8 data_003D1604[];
extern PunpunStateBattleVs1NrvPressDown sPunpunStateBattleVs1NrvPressDown;
extern PunpunStateBattleVs1NrvHipDropDown sPunpunStateBattleVs1NrvHipDropDown;
extern PunpunStateBattleVs1NrvFireBallDown sPunpunStateBattleVs1NrvFireBallDown;
extern PunpunStateBattleVs1NrvTailDown sPunpunStateBattleVs1NrvTailDown;
extern PunpunStateBattleVs1NrvAirDown sPunpunStateBattleVs1NrvAirDown;
extern PunpunStateBattleVs1NrvAirPressDown sPunpunStateBattleVs1NrvAirPressDown;
extern PunpunStateBattleVs1NrvAirDie sPunpunStateBattleVs1NrvAirDie;
extern PunpunStateBattleVs1NrvAirDiePressDown sPunpunStateBattleVs1NrvAirDiePressDown;
extern PunpunStateBattleVs1NrvDiePressDown sPunpunStateBattleVs1NrvDiePressDown;
extern PunpunStateBattleVs1NrvDieHipDrop sPunpunStateBattleVs1NrvDieHipDrop;
extern PunpunStateBattleVs1NrvDie sPunpunStateBattleVs1NrvDie;
extern PunpunStateBattleVs1NrvShellAttack sPunpunStateBattleVs1NrvShellAttack;
extern PunpunStateBattleVs1NrvAttack sPunpunStateBattleVs1NrvAttack;
extern PunpunStateBattleVs1NrvMove sPunpunStateBattleVs1NrvMove;
