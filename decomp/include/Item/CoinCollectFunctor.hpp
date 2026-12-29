#pragma once

#include "Types.hpp"

class CoinCollect;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class CoinCollectFunctor
{
public:
    virtual void call(); // 0039B744 v00
    virtual al::FunctorBase* clone(); // 0039B704 v04

    CoinCollect* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5ADC[];
