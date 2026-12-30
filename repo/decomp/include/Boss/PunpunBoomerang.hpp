#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class Punpun;
class PunpunBoomerangParam;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// Pom Pom's boomerang: flies out, brakes, stops, and comes back. Three of them can give a coin when they are destroyed.
// 0xd0 bytes
class PunpunBoomerang : public al::LiveActor, public IThrowObj
{
public:
    PunpunBoomerang(Punpun* punpun, const char* name, f32 reach); // 001664F8
    virtual void init(const al::ActorInitInfo& info); // 001662DC v04
    virtual void appear(); // 0016641C v0C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0016620C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00165EF4 v34
    virtual bool isEnableThrow() { return true; } // 00376FBC for its second parent, v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // 00166130 v64
    virtual bool isThrown(); // 003293C0 v68
    virtual bool isCatchable(); // 00329370 v6C
    virtual void startCatch(); // 00166490 v70
    virtual void breakBoomerang(); // 001664B0 v74
    virtual void vf78() {} // 00148A50, v78

    al::LiveActor* mHost; // 64
    PunpunBoomerangParam* mParam; // 68
    Punpun* mPunpun; // 6C
    sead::PtrArrayImpl* mBoomerangs; // 70
    sead::Vector3f mMoveDir; // 74
    f32 mSpeed; // 80
    s32 mFlyStep; // 84
    f32 mColliderRadius; // 88
    f32 mReach; // 8C
    u8 unk90[0xc];
    s32 mReflectTimer; // 9C
    sead::Matrix34f mWallHitEffectMtx; // A0
};
