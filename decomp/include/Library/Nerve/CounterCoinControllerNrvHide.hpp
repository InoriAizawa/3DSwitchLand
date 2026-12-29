#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CounterCoinControllerNrvCount;
class CounterCoinControllerNrvShow;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CounterCoinControllerNrvHide : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00369BA8 v00

};

extern CounterCoinControllerNrvCount sCounterCoinControllerNrvCount;
extern CounterCoinControllerNrvShow sCounterCoinControllerNrvShow;
extern CounterCoinControllerNrvHide sCounterCoinControllerNrvHide;
