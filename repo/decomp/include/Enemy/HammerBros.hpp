#pragma once

#include "Enemy/IUseEnemyCounter.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BrosStateAppear;
class BrosStateMove;
class BrosWeaponHolder;
class EnemyCounter;
class EnemyStateBlowDown;
class EnemyStatePressDown;
class HammerBrosHammer;
class HammerBrosParam;
class HammerBrosStateAttack;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0xa0 bytes
class HammerBros : public al::MapObjActor, public IUseEnemyCounter
{
public:
    HammerBros(const sead::SafeString& name); // 0011B52C
    virtual void init(const al::ActorInitInfo& info); // 0011AED0 v04
    virtual void initAfterPlacement(); // 0011AEB0 v08
    virtual void appear(); // 0011B4D4 v0C
    virtual void kill(); // 0011B4B8 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0011ADA4 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0011AC90 v34
    virtual void setEnemyCounter(EnemyCounter* counter); // 0011B524 v60
    virtual bool isEnemyDead(); // v64
    HammerBrosHammer* createHammer(const al::ActorInitInfo& info, const char* name, BrosWeaponHolder* holder, f32 reach); // 001354AC
    bool tryCountHammerCoin(); // 0011AEB4
    bool isDown(); // 00326480

    HammerBrosParam* mParam; // 64
    HammerBrosStateAttack* mAttackState; // 68
    BrosStateAppear* mAppearState; // 6C
    BrosStateMove* mMoveState; // 70
    EnemyStateBlowDown* mBlowDownState; // 74
    EnemyStateBlowDown* mPressDownBlowState; // 78
    EnemyStatePressDown* mHipDropDownState; // 7C
    BrosWeaponHolder* mHammerHolder; // 80
    EnemyCounter* mEnemyCounter; // 84
    sead::Vector3f unk88; // 88
    f32 unk94; // 94
    bool mIsDropTimer; // 98
    u8 unk99[0x3];
    s32 mHammerCoinNum; // 9C
};
