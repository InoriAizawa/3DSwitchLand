#pragma once

#include "Types.hpp"

class Coin;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class CoinFunctor
{
public:
    virtual void call(); // 0039CA5C v00
    virtual al::FunctorBase* clone(); // 0039CA1C v04

    Coin* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5DCC[];
