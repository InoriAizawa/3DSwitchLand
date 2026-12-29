#pragma once

#include "Item/IUseItemGathering.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinCharger;
class CoinRingNrvAppear;
class CoinRingNrvChargeCoin;
class CoinRingNrvTimeUp;
class CoinRingNrvWait;
class CoinRingNrvWaitTimer;
class CollapseBreakMapPartsNrvBreak;
class ItemGathering;
class LifeTimer;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A ring that gives five coins to a player who jumps through it; with a switch it appears for a while only.
// 0xb0 bytes
class CoinRing : public al::MapObjActor, public IUseItemGathering
{
public:
    CoinRing(const sead::SafeString& name); // 00314D4C
    virtual void init(const al::ActorInitInfo& info); // 00314C28 v04
    virtual void appear(); // 00314D24 v0C
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00314A88 v34
    virtual void setGathering(ItemGathering* gathering); // 00314C20 v60
    virtual bool isGot(); // v64
    virtual bool isTimeUp(); // v68

    ItemGathering* mGathering; // 64
    CoinCharger* mCoinCharger; // 68
    LifeTimer* mLifeTimer; // 6C
    sead::Matrix34f mShadowMtx; // 70
    sead::Vector3f mClippingTrans; // A0
    bool mIsFixedCoinCounter; // AC
    u8 unkAD[0x3];
};

extern CoinRingNrvAppear sCoinRingNrvAppear;
extern CoinRingNrvWait sCoinRingNrvWait;
extern CoinRingNrvWaitTimer sCoinRingNrvWaitTimer;
extern CoinRingNrvChargeCoin sCoinRingNrvChargeCoin;
extern CoinRingNrvTimeUp sCoinRingNrvTimeUp;
extern CollapseBreakMapPartsNrvBreak sCollapseBreakMapPartsNrvBreak;
