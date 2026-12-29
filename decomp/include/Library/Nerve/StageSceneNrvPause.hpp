#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CounterTimeLimitNrvStop;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class StageSceneNrvPause : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00124240 v00

};

extern CounterTimeLimitNrvStop sCounterTimeLimitNrvStop;
