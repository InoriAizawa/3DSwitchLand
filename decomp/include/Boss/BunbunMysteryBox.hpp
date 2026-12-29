#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BunbunMysteryBox;
class BunbunMysteryBoxMoveParam;
class BunbunMysteryBoxNrvFireBallDown;
class BunbunMysteryBoxNrvPressDown;
class BunbunMysteryBoxNrvSpinAttack;
class BunbunMysteryBoxNrvTailDown;
class BunbunMysteryBoxNrvTired;
class BunbunMysteryBoxNrvWait;
class BunbunStateSpinAttack;
class ItemStateScale;
class ItemStateScaleParam;
struct S_C_003CB894_C4;
struct S_C_003CB894_CC;
struct S_C_003CB894_D0;
struct S_C_003CB894_D4;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003CB894_C4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CB894_CC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CB894_D0
{
    s32 unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_C_003CB894_D4
{
    u8 unk0[0xc];
    sead::Vector3f unkC; // C
};

// 0x10 bytes, as far as is known
class BunbunMysteryBoxMoveParam
{
public:
    f32 mMoveAccel; // 0
    f32 mGravity; // 4
    f32 mMoveFriction; // 8
    f32 mTurnSpeed; // C
};

// Boom Boom as an opponent in a mystery box: spins, gets tired, and is beaten with one hit.
// 0xdc bytes
class BunbunMysteryBox : public al::MapObjActor
{
public:
    BunbunMysteryBox(const sead::SafeString& name); // 00169454
    virtual void init(const al::ActorInitInfo& info); // 0016922C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0016907C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00168C8C v34
    virtual void control(); // 0026E74C v4C
    void exeDown(); // 002132A8

    BunbunStateSpinAttack* mStateSpinAttack; // 60
    sead::Matrix34f mSpinWallHitMtxs[2]; // 64
    s32 mFireBallDamageNum; // C4
    BunbunMysteryBoxMoveParam* mMoveParam; // C8
    s32* mWaitTime; // CC
    s32* mTiredTime; // D0
    ItemStateScale* mScaleState; // D4
    ItemStateScaleParam* mScaleParam; // D8
};

extern BunbunMysteryBoxNrvWait sBunbunMysteryBoxNrvWait;
extern BunbunMysteryBoxNrvSpinAttack sBunbunMysteryBoxNrvSpinAttack;
extern BunbunMysteryBoxNrvTired sBunbunMysteryBoxNrvTired;
extern BunbunMysteryBoxNrvPressDown sBunbunMysteryBoxNrvPressDown;
extern BunbunMysteryBoxNrvFireBallDown sBunbunMysteryBoxNrvFireBallDown;
extern BunbunMysteryBoxNrvTailDown sBunbunMysteryBoxNrvTailDown;
