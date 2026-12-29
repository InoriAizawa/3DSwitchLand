#pragma once

#include "Types.hpp"

class LiftGeyserStep;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class LiftGeyserStepFunctor
{
public:
    virtual void call(); // 0039BD5C v00
    virtual al::FunctorBase* clone(); // 0039BD1C v04

    LiftGeyserStep* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5BCC[];
