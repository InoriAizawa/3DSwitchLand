#pragma once

#include "Boss/BunbunStateBattleBase.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Bunbun;
class BunbunBattleParam;
class BunbunStateKouraAttack;
class BunbunStateSpinAttack;
namespace al { class HitSensor; }
namespace al { class JointLookAtController; }
namespace al { class LiveActorGroup; }

// One round of the second fight against a Bunbun, whose shell leaves a track behind.
// 0x34 bytes
class BunbunStateBattleVs2 : public BunbunStateBattleBase
{
public:
    BunbunStateBattleVs2(Bunbun* bunbun, al::LiveActorGroup* shellTracks, sead::Matrix34f* wallHitMtx1, sead::Matrix34f* wallHitMtx2, const char* roundName); // 00158550
    virtual void control(); // 00158498 v1C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00158264 v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00157DF0 v24
    virtual bool isDiePressDown(); // 003287BC v28
    virtual bool isLifeZero(); // 003287A8 v2C
    virtual bool isKouraAttack(); // 003287C8 v30
    void damage(u32 msg); // 00261DDC
    void exeDown(); // 0021353C

    u8 unk10[0x4];
    s32 mLife; // 14
    s32 mFireBallDamageCount; // 18
    BunbunStateSpinAttack* mStateSpinAttack; // 1C
    BunbunStateKouraAttack* mStateKouraAttack; // 20
    BunbunBattleParam* mParam; // 24
    bool mIsSecondRound; // 28
    u8 unk29[0x3];
    al::JointLookAtController* mJointLookAtController; // 2C
    al::LiveActorGroup* mShellTracks; // 30
};
