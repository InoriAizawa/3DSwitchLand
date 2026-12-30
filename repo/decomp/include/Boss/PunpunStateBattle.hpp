#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class Punpun;
class PunpunStateAttack;
class PunpunStateBattleParam;
class PunpunStateMove;
class PunpunStateShellAttack;
namespace al { class HitSensor; }
namespace al { class Nerve; }

// The fight against Pom Pom: attack, shell attack and move in turn. Head and eyes follow the player; the fifth fire ball or reflected boomerang costs it a life.
// 0x40 bytes, as far as is known
class PunpunStateBattle : public al::NerveStateBase
{
public:
    PunpunStateBattle(const char* name, Punpun* punpun); // 0025D4E4
    virtual void kill(); // 0025D68C v14
    virtual void control(); // 00176284 v1C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00176280 v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001760F0 v24
    virtual bool isDownByTrample() = 0; // v28
    virtual bool isDownByHipDrop() = 0; // v2C
    virtual bool isDownInAir() = 0; // v30
    virtual bool isDownByDeathArea(); // 0032AEC0 v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual bool isLookAtPlayer(); // 0032AEB8 v3C
    void returnToDefaultCamera(); // 001537F0
    void updateHead(); // 001760F8
    void updateEye(); // 00176304
    void reactFireBall(u32 msg); // 0025DA08
    void reactTrample(); // 0025DB64
    void updateDamage(al::Nerve* nextNerve); // 0025897C
    void updateShellAttack(al::Nerve* nextNerve); // 002133C8
    void enableAllPoints(); // 00199388

    Punpun* mPunpun; // C
    PunpunStateAttack* mStateAttack; // 10
    PunpunStateShellAttack* mStateShellAttack; // 14
    PunpunStateMove* mStateMove; // 18
    s32 mFireBallHitCount; // 1C
    PunpunStateBattleParam* mParam; // 20
    f32 mHeadDegree; // 24
    sead::Vector3f mEyeOffset; // 28
    sead::Vector3f mPlayerGroundPos; // 34
};
