#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class ViewFrustum; }

// 0x78 bytes
class KoopaFire : public al::MapObjActor
{
public:
    KoopaFire(const sead::SafeString& name); // 0031F668
    virtual void init(const al::ActorInitInfo& info); // 0031F248 v04
    virtual void appear(); // 0031F308 v0C
    virtual void kill(); // 0031F2F0 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0031F084 v30
    void setNear(); // 0031F12C
    void setLong(); // 0031F13C
    void setBreakOnce(); // 0031F150
    void shoot(const sead::Vector3f& trans, const sead::Vector3f& velocity, s32 lifeTime, f32 scaleRate, const char* effectName); // 0031F168

    s32 mTime; // 60
    s32 mLifeTime; // 64
    s32 mHitPlayerTimer; // 68
    s32 mHitEnemyTimer; // 6C
    bool mIsLong; // 70
    bool mIsCheckBreak; // 71
    bool mIsBreakOnce; // 72
    bool mIsKillOnCollide; // 73
    al::ViewFrustum* mViewFrustum; // 74
};
