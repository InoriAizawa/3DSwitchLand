#pragma once

#include "Types.hpp"

class BoomerangBros;
namespace al { class FunctorBase; }

// Made by BoomerangBros::init.
// 0x10 bytes, as far as is known
class BoomerangBrosFunctor
{
public:
    virtual void call(); // 0039BAEC v00
    virtual al::FunctorBase* clone(); // 0039BAAC v04

    BoomerangBros* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5B6C[];
