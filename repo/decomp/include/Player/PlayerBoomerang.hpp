#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerBoomerangParam;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The boomerang of Boomerang Mario: it flies its reach, brakes, stops and comes back, also through the enemies it hits; it breaks when it lost its host too often.
// 0xc8 bytes
class PlayerBoomerang : public al::LiveActor, public IThrowObj
{
public:
    PlayerBoomerang(); // 00161B6C
    virtual void init(const al::ActorInitInfo& info); // 00161688 v04
    virtual void appear(); // 001619B8 v0C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00160E6C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0016066C v34
    virtual void control(); // 00161A70 v4C
    virtual s32 vf60() { return 0; } // never called: not in the game, v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // 00160768 v64
    virtual s32 vf68(); // 00327AC0 v68
    virtual bool isEnableThrow() { return true; } // 00327AB8, v6C
    virtual void catchByHost(); // 00161A08 v70
    virtual void vf74() {} // 00148A58, v74
    virtual void vf78() {} // 00148A50, v78
    void reflectSensor(al::HitSensor* self, al::HitSensor* other); // 00161508
    void hideNearCamera(f32 distance); // 001E7D40
    bool isFlying(); // 0025E700
    void exeBrake(); // 00161120
    void exeStop(); // 00160D34
    void exeReturn(); // 00160A98
    void exeLoseSight(); // 00160C14
    bool reflectWall(); // 0016129C
    bool breakAtWall(); // 00160994
    bool isNearHost(); // 00328C24
    bool isWallAhead(); // 00328CD8
    void addGravityAbovePlayer(); // 0025E5E0
    bool tryBreak(); // 00161AF4
    void throwByHost(al::LiveActor* host); // 0016145C

    al::LiveActor* mHost; // 64
    PlayerBoomerangParam* mParam; // 68
    sead::Vector3f mMoveDir; // 6C
    f32 mThrowSpeed; // 78
    s32 mSpinStep; // 7C
    f32 mReturnSpeed; // 80
    s32 mLoseSightCount; // 84
    s32 mHitCount; // 88
    s32 mReflectTimer; // 8C
    sead::Matrix34f mWallHitEffectMtx; // 90
    f32 mColliderRadius; // C0
    bool mIsReflectedBySensor; // C4
    u8 unkC5[0x3];
};
