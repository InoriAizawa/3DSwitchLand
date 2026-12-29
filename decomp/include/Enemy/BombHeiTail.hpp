#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BombHeiTailGenerator;
class EnemyStateBlowDown;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A lit bomb with a tail; it blows up when its time is over, and blinks from 90 frames before that.
// 0x98 bytes
class BombHeiTail : public al::MapObjActor
{
public:
    BombHeiTail(const sead::SafeString& a1); // 0012A638
    virtual void init(const al::ActorInitInfo& info); // 0012A30C v04
    virtual void appear(); // 0012A44C v0C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0012A084 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012980C v34
    virtual void control(); // 0012A4E4 v4C
    bool receiveMsgKick(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00129E20
    void exeReaction(); // 00129A8C
    void updateVelocity(); // 002713E0
    bool launch(f32 targetX, f32 targetY, f32 targetZ); // 0012A1D0

    EnemyStateBlowDown* mStateBlowDown; // 60
    s32 mTimer; // 64
    s32 mLifeTime; // 68
    f32 mRotateSpeed; // 6C
    f32 mMoveSpeed; // 70
    sead::Vector3f mClippingCenter; // 74
    BombHeiTailGenerator* mGenerator; // 80
    sead::Vector3f mLaunchTarget; // 84
    u8 unk90[0x8];
};
