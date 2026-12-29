#pragma once

#include "Library/Layout/LayoutActor.hpp"

namespace al { class LayoutInitInfo; }

// 0x30 bytes
class CounterCoin : public al::LayoutActor
{
public:
    CounterCoin(al::LayoutInitInfo* a1); // 0012B948
    virtual void appear(); // 0012B928 v04
    void startAppear(); // 0012B91C
    bool isEnd(); // 00326814
    void end(); // 002556FC
    bool isFlash(); // 00212C2C

};
