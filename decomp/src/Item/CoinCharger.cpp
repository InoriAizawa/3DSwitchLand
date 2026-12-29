#include "Item/CoinCharger.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/GameCountUp.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CoinChargerNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern u8 data_003C9E98[];
extern u8 data_003C9ED4[];
extern u8 data_003C9EE8[];

CoinCharger::CoinCharger(const al::LayoutInitInfo& info)
{
    mGameCountUp = NULL;
    mCoinNum = 0;
    mAddedCoinNum = 0;
    mAudioKeeper = NULL;
    initNerve(&sCoinChargerNrvWait, 0);
    void* gameCountUp_ = operator new(64);
    if (gameCountUp_) {
        new (gameCountUp_) GameCountUp(info);
        field<s32>(gameCountUp_, 0x8) = (s32)data_003C9EE8;
        field<s32>(gameCountUp_, 0x4) = (s32)data_003C9ED4;
        field<s32>(gameCountUp_, 0x0) = (s32)data_003C9E98;
    }
    mGameCountUp = (GameCountUp*)gameCountUp_;
    mAudioKeeper = al::createAudioKeeper("CoinCharger", 4);
}
