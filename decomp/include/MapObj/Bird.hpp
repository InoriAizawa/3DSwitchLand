#pragma once

#include "Item/ItemType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BirdNrvGroundWait;
class BirdNrvGroundWaitAction;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x98 bytes
class Bird : public al::MapObjActor
{
public:
    Bird(const sead::SafeString& a1); // 002D61C8
    virtual void init(const al::ActorInitInfo& info); // 002D6070 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002D5F6C v34
    void startFlyWait(); // 002D6064

    sead::Quatf mInitialQuat; // 60
    sead::Vector3f mInitialTrans; // 70
    sead::Vector3f mFlyDir; // 7C
    f32 mRotateDegree; // 88
    f32 mStartDegree; // 8C
    f32 mEndDegree; // 90
    ItemType mItemType; // 94
};

extern BirdNrvGroundWait sBirdNrvGroundWait;
extern BirdNrvGroundWaitAction sBirdNrvGroundWaitAction;
