#pragma once

#include "Item/IUseItemPose.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class CoinRedStarter_60;
class LifeTimer;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// One of the red coins that a CoinRedStarter makes appear for a limited time.
// 0x90 bytes
class CoinRed : public al::MapObjActor, public IUseItemPose
{
public:
    CoinRed(CoinRedStarter_60* starter); // 00310354
    virtual void init(const al::ActorInitInfo& info); // 003101D4 v04
    virtual void initAfterPlacement(); // 00310100 v08
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00310014 v34
    virtual void control(); // 00310320 v4C
    virtual sead::Quatf& getItemQuat(); // v60
    virtual sead::Vector3f& getItemTrans(); // v64
    virtual bool isGot(); // 00375630 v68
    virtual bool isTimeUp(); // 00375624 v6C
    void start(s32 time); // 003100AC

    CoinRedStarter_60* mStarter; // 64
    al::MtxConnector* mMtxConnector; // 68
    LifeTimer* mLifeTimer; // 6C
    sead::Quatf mInitQuat; // 70
    sead::Vector3f mInitTrans; // 80
    bool mIsInWater; // 8C
    u8 unk8D[0x3];
};
