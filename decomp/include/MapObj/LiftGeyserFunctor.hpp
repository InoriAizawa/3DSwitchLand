#pragma once

#include "Types.hpp"

class LiftGeyser;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class LiftGeyserFunctor
{
public:
    virtual void call(); // 0039B404 v00
    virtual al::FunctorBase* clone(); // 0039B3C4 v04

    LiftGeyser* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5A5C[];
