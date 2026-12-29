#pragma once

#include "Types.hpp"

class WooGanSand;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class WooGanSandFunctor
{
public:
    virtual void call(); // 0039B6DC v00
    virtual al::FunctorBase* clone(); // 0039B69C v04

    WooGanSand* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5ACC[];
