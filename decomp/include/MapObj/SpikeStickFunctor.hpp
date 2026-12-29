#pragma once

#include "Types.hpp"

class SpikeStick;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class SpikeStickFunctor
{
public:
    virtual void call(); // 0039B53C v00
    virtual al::FunctorBase* clone(); // 0039B4FC v04

    SpikeStick* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5A8C[];
