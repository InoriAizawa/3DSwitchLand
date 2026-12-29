#pragma once

#include "Types.hpp"

class KinokoPoison;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class KinokoPoisonFunctor
{
public:
    virtual void call(); // 0039B9B4 v00
    virtual al::FunctorBase* clone(); // 0039B974 v04

    KinokoPoison* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5B3C[];
