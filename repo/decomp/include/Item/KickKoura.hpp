#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// An empty shell that slides away when it is kicked.
// 0xc8 bytes
class KickKoura : public al::MapObjActor
{
public:
    KickKoura(const sead::SafeString& name); // 0027ABEC
    virtual void init(const al::ActorInitInfo& info); // 0031CD7C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0031C800 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031C2D8 v34
    virtual void control(); // 0031CE48 v4C
    void startReaction(u32 msg, al::HitSensor* self, al::HitSensor* other); // 0031CB7C
    void startMove(u32 msg, al::HitSensor* other, al::HitSensor* self, bool isPlayerKick); // 0031D38C
    void appearRotate(const sead::Vector3f& trans, const sead::Quatf& quat, f32 rotateSpeed); // 0031CD20
    void exeWait(); // 0031D244

    sead::Matrix34f mHitWallMtx; // 60
    sead::Quatf mBaseQuat; // 90
    sead::Vector3f mKickDir; // A0
    f32 mAngle; // AC
    f32 mRotateSpeed; // B0
    s32 mAttackNum; // B4
    s32 unkB8; // B8
    s32 mReactionNum; // BC
    s32 mOutOfViewStep; // C0
    s32 mKickWaitTimer; // C4
};
