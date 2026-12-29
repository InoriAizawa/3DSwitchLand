#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class BlockStateCoinRandom10NrvWait;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x24 bytes
class BlockStateCoinRandom10 : public al::NerveStateBase
{
public:
    BlockStateCoinRandom10(al::LiveActor* actor); // 001A6610
    virtual void init(); // 001A65E4 v0C
    virtual void appear(); // 001A65F4 v10
    bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001A64D0
    void appearCoin(); // 001A639C

    al::LiveActor* mActor; // C
    s32 mTimer; // 10
    s32 mCoinNum; // 14
    s32 mMaxCoinNum; // 18
    s32 mHitInterval; // 1C
    s32 unk20; // 20
};

extern BlockStateCoinRandom10NrvWait sBlockStateCoinRandom10NrvWait;
