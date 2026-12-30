#pragma once

#include "Item/IUseItemGathering.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ItemGathering;
class LifeTimer;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// A coin placed in a stage. It may be stuck to a moving collision, fall by its own weight, or stay only for a time as a part of a gathering.
// 0xa0 bytes
class Coin : public al::MapObjActor, public IUseItemGathering
{
public:
    Coin(const char* name); // 0027EEA8
    virtual void init(const al::ActorInitInfo& info); // 002D6734 v04
    virtual void initAfterPlacement(); // 002D6664 v08
    virtual void makeActorAppeared(); // 002D65FC v10
    virtual void kill(); // 002D67B8 v14
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002D6254 v34
    virtual bool isGot(); // 0036D97C v60
    virtual bool isTimeUp(); // v64
    virtual void setGathering(ItemGathering* gathering); // 002D65F4 v68
    void initPlaced(const al::ActorInitInfo& info); // 002D6380
    void setInitPose(const sead::Quatf& quat, const sead::Vector3f& trans); // 002D67BC
    void appearSwitchOn(); // 002D62F0
    static f32 getColliderRadius(); // 00136534

    ItemGathering* mGathering; // 64
    al::MtxConnector* mMtxConnector; // 68
    LifeTimer* mLifeTimer; // 6C
    sead::Quatf mInitialQuat; // 70
    bool mIsNoCollider; // 80
    bool mIsInWater; // 81
    u8 unk82[0x2];
    s32 mLifeTime; // 84
    sead::Vector3f mInitialTrans; // 88
    sead::Vector3f mClippingCenter; // 94
};
