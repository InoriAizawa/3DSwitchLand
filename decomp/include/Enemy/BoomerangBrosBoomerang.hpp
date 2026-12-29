#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class BoomerangBros;
class BoomerangBrosBoomerang;
class BoomerangBrosBoomerangNrvBrake;
class BoomerangBrosBoomerangNrvHold;
class BoomerangBrosBoomerangNrvMove;
class BoomerangBrosBoomerangNrvReturn;
class BoomerangBrosBoomerangNrvStop;
class BoomerangBrosBoomerangParam;
class BrosWeaponHolder;
struct S_001A1DBC;
struct S_001A1DBC_0;
struct S_C_003D019C_60_0;
struct S_C_003D019C_68_4;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x8 bytes, as far as is known
struct S_001A1DBC_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x6c bytes, as far as is known
struct S_C_003D019C_60_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x4c];
    s32 unk68; // 68
};

// 0x4 bytes, as far as is known
struct S_C_003D019C_68_4
{
    s32 unk0; // 0
};

// 0x70 bytes, as far as is known
struct S_001A1DBC
{
    S_001A1DBC_0* unk0; // 0
    u8 unk4[0x68];
    s32 unk6C; // 6C
};

// 0x8 bytes, as far as is known
class BoomerangBrosBoomerangParam
{
public:
    f32* mBrake; // 0
    s32* mStopTime; // 4
};

// It flies out, stops in the air for a moment and comes back.
// 0x9c bytes
class BoomerangBrosBoomerang : public al::LiveActor, public IThrowObj
{
public:
    BoomerangBrosBoomerang(BoomerangBros* host, const char* name, f32 reach); // 001A1DBC
    virtual void init(const al::ActorInitInfo& info); // 001A1C40 v04
    virtual void appear(); // 001A1D40 v0C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001A1B14 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001A1720 v34
    virtual s32 vf60() { return 0; } // never called: not in the game, v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // 001A1A6C v64
    virtual bool isThrown(); // 0032DD68 v68
    virtual bool isEnableThrow() { return true; } // 00327AB8, v6C
    virtual void startHold(); // 001A1D9C v70
    virtual void vf74() {} // 00148A58, v74
    virtual void vf78() {} // 00148A50, v78

    BoomerangBros* mHost; // 64
    BoomerangBrosBoomerangParam* mParam; // 68
    BrosWeaponHolder* mHolder; // 6C
    BoomerangBros* mCoinHost; // 70
    sead::Vector3f mMoveDir; // 74
    f32 mSpeed; // 80
    s32 mMoveTime; // 84
    f32 mColliderRadius; // 88
    f32 mReach; // 8C
    s32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
};

extern BoomerangBrosBoomerangNrvHold sBoomerangBrosBoomerangNrvHold;
extern BoomerangBrosBoomerangNrvMove sBoomerangBrosBoomerangNrvMove;
extern BoomerangBrosBoomerangNrvBrake sBoomerangBrosBoomerangNrvBrake;
extern BoomerangBrosBoomerangNrvStop sBoomerangBrosBoomerangNrvStop;
extern BoomerangBrosBoomerangNrvReturn sBoomerangBrosBoomerangNrvReturn;
