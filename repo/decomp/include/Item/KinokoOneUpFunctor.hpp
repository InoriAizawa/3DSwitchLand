#pragma once

#include "Types.hpp"

class KinokoOneUp;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class KinokoOneUpFunctor
{
public:
    virtual void call(); // 0039B814 v00
    virtual al::FunctorBase* clone(); // 0039B7D4 v04

    KinokoOneUp* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5AFC[];
