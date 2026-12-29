#pragma once

#include "Item/IUseCoinObserver.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Types.hpp"

class CoinPopUpGatheringObserver;
class CoinPopUpGatheringObserverNrvStandBy;
struct S_C_003D0FB4_68;
namespace al { class ActorInitInfo; }

// 0x4 bytes, as far as is known
struct S_C_003D0FB4_68
{
    u8 unk0[0x4];
};

// Counts the coins of one group that Mario gets: when all are taken it plays the complete sound; when one of them disappears first, the group is lost.
// 0x78 bytes
class CoinPopUpGatheringObserver : public al::MapObjActor, public IUseCoinObserver
{
public:
    CoinPopUpGatheringObserver(s32 coinNum); // 001B88B0
    virtual void init(const al::ActorInitInfo& info); // 001B8830 v04
    virtual void onGetCoin(); // v60
    virtual void onDisappearCoin(); // v64

    s32 mCoinNum; // 64
    s32 mGetCoinNum; // 68
    s32 unk6C; // 6C
    s32 unk70; // 70
    s32 unk74; // 74
};

extern CoinPopUpGatheringObserverNrvStandBy sCoinPopUpGatheringObserverNrvStandBy;
