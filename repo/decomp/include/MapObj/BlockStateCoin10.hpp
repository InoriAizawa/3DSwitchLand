#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class BlockStateCoin10NrvWait;
namespace al { class FunctorBase; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// A block that gives a coin per hit, up to ten and only for a while after the first.
// 0x24 bytes
class BlockStateCoin10 : public al::NerveStateBase
{
public:
    BlockStateCoin10(al::LiveActor* actor); // 0017864C
    virtual void init(); // 00178620 v0C
    virtual void appear(); // 00178630 v10
    void setAppearFunctor(const al::FunctorBase& functor); // 00178600
    bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001784D0

    al::LiveActor* mActor; // C
    s32 mTimer; // 10
    s32 mCoinNum; // 14
    s32 mMaxCoinNum; // 18
    s32 mHitInterval; // 1C
    al::FunctorBase* mAppearFunctor; // 20
};

extern BlockStateCoin10NrvWait sBlockStateCoin10NrvWait;
