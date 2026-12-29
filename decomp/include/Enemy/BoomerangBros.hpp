#pragma once

#include "Enemy/IUseEnemyCounter.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BoomerangBros;
class BoomerangBrosNrvAppear;
class BoomerangBrosNrvAttack;
class BoomerangBrosNrvBlowDown;
class BoomerangBrosNrvDead;
class BoomerangBrosNrvHipDropDown;
class BoomerangBrosNrvJump;
class BoomerangBrosNrvPressDown;
class BoomerangBrosNrvPressDownBlow;
class BoomerangBrosNrvWait;
class BoomerangBrosParam;
class BoomerangBrosStateAttack;
class BrosStateAppear;
class BrosStateMove;
class BrosWeaponHolder;
class EnemyCounter;
class EnemyStateBlowDown;
struct S_0013FCCC_64;
struct S_0013FCCC_64_0;
struct S_0013FCCC_64_0_0;
struct S_0027D178;
struct S_0027D1D4;
struct S_C_003C7BA8_68;
struct S_C_003C7BA8_68_0;
struct S_C_003C7BA8_6C;
struct S_C_003C7BA8_A0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class MtxConnector; }

// 0x18 bytes, as far as is known
struct S_C_003C7BA8_68_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0013FCCC_64
{
    S_0013FCCC_64_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0013FCCC_64_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0027D178
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0027D1D4
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003C7BA8_68
{
    S_C_003C7BA8_68_0* unk0; // 0
    u8 unk4[0x4];
    u8 unk8; // 8
    u8 unk9[0x3];
};

// 0x8 bytes, as far as is known
class BoomerangBrosParam
{
public:
    f32* mBoomerangReach; // 0
    f32* mAppearHeight; // 4
};

// 0x2e bytes, as far as is known
struct S_C_003C7BA8_6C
{
    u8 unk0[0x2d];
    u8 unk2D; // 2D
};

// 0x4 bytes, as far as is known
struct S_C_003C7BA8_A0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0013FCCC_64_0
{
    S_0013FCCC_64_0_0* unk0; // 0
};

// The Hammer Bro's brother with two boomerangs.
// 0xa4 bytes
class BoomerangBros : public al::MapObjActor, public IUseEnemyCounter
{
public:
    BoomerangBros(const sead::SafeString& name); // 0013FCD4
    virtual void init(const al::ActorInitInfo& info); // 0013F470 v04
    virtual void initAfterPlacement(); // 0013F2B8 v08
    virtual void appear(); // 0013FBD8 v0C
    virtual void kill(); // 0013FBBC v14
    virtual void makeActorDead(); // 0027D244 v18
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0013F158 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0013F028 v34
    virtual void control(); // 0013FC28 v4C
    virtual void vf60(EnemyCounter* a1); // 0013FCCC v60
    virtual bool isEnemyDead(); // v64
    al::LiveActor* createBoomerang(const al::ActorInitInfo& info, const char* name, BrosWeaponHolder* holder, f32 reach); // 00179AD0
    void die(bool isPressDown); // 0013F368
    bool tryCountBoomerangCoin(); // 00252AD8

    BoomerangBrosParam* mParam; // 64
    BoomerangBrosStateAttack* mAttackState; // 68
    BrosStateAppear* mAppearState; // 6C
    BrosStateMove* mMoveState; // 70
    EnemyStateBlowDown* mBlowDownState; // 74
    EnemyStateBlowDown* mPressDownBlowState; // 78
    s32 unk7C; // 7C
    BrosWeaponHolder* mBoomerangHolder; // 80
    EnemyCounter* mEnemyCounter; // 84
    al::MtxConnector* mMtxConnector; // 88
    sead::Vector3f mConnectedTrans; // 8C
    f32 unk98; // 98
    u8 unk9C; // 9C
    bool mIsDropTimer; // 9D
    u8 unk9E[0x2];
    s32 mBoomerangCoinNum; // A0
};

namespace al { bool tryGetArg2(s32* arg, const al::ActorInitInfo& info); } // 0027D178
namespace al { bool tryGetArg1(s32* arg, const al::ActorInitInfo& info); } // 0027D1D4
namespace al { bool tryGetArg0(f32* arg, const al::ActorInitInfo& info); } // 0027D230

extern BoomerangBrosNrvAppear sBoomerangBrosNrvAppear;
extern BoomerangBrosNrvWait sBoomerangBrosNrvWait;
extern BoomerangBrosNrvJump sBoomerangBrosNrvJump;
extern BoomerangBrosNrvAttack sBoomerangBrosNrvAttack;
extern BoomerangBrosNrvPressDown sBoomerangBrosNrvPressDown;
extern BoomerangBrosNrvPressDownBlow sBoomerangBrosNrvPressDownBlow;
extern BoomerangBrosNrvBlowDown sBoomerangBrosNrvBlowDown;
extern BoomerangBrosNrvHipDropDown sBoomerangBrosNrvHipDropDown;
extern BoomerangBrosNrvDead sBoomerangBrosNrvDead;
