#pragma once

#include "Types.hpp"

class GororiGenerator;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class GororiGeneratorFunctor
{
public:
    virtual void call(); // 0039BF64 v00
    virtual al::FunctorBase* clone(); // 0039BF24 v04

    GororiGenerator* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5C1C[];
