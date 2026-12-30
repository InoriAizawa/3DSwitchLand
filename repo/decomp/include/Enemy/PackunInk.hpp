#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class PackunInk;
class PackunInkBulletNrvFly;
class PackunInkBulletNrvFlyToTarget;
class PackunInkNrvAttackSign;
class PackunInkNrvBlowDown;
class PackunInkNrvPressDown;
class PackunTrace;
struct S_0015F898_0;
struct S_0015F98C_;
struct S_C_003D512C_60;
struct S_C_003D512C_98;
struct S_C_003D512C_98_0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActorGroup; }

// 0x10 bytes, as far as is known
struct S_0015F898_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_0015F98C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_C_003D512C_60
{
    s32* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003D512C_98
{
    S_C_003D512C_98_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003D512C_98_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// A piranha plant that shoots ink in an arc, at a fixed angle or at the point it is linked to.
// 0xa0 bytes
class PackunInk : public al::MapObjActor
{
public:
    PackunInk(const sead::SafeString& name); // 00320A58
    virtual void init(const al::ActorInitInfo& info); // 00320418 v04
    virtual void kill(); // 003207C4 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00320390 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003202A8 v34
    void startByStageSwitch(); // 00320814

    al::LiveActorGroup* mBulletGroup; // 60
    f32 mBulletSpeed; // 64
    sead::Vector3f mShootDir; // 68
    s32 mInkStep; // 74
    bool mIsShootToTarget; // 78
    u8 unk79[0x3];
    sead::Vector3f mTargetTrans; // 7C
    s32 mTargetStep; // 88
    s32 mWaitStep; // 8C
    f32 mJumpHeight; // 90
    bool mIsUseTrace; // 94
    u8 unk95[0x3];
    PackunTrace* mTrace; // 98
    EnemyStateBlowDown* mBlowDownState; // 9C
};

extern u8 data_003D5E4C[];
extern PackunInkNrvAttackSign sPackunInkNrvAttackSign;
extern PackunInkNrvPressDown sPackunInkNrvPressDown;
extern PackunInkNrvBlowDown sPackunInkNrvBlowDown;
extern PackunInkBulletNrvFly sPackunInkBulletNrvFly;
extern PackunInkBulletNrvFlyToTarget sPackunInkBulletNrvFlyToTarget;
