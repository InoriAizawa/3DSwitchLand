#pragma once

#include "Types.hpp"

class NeedleTrap;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class NeedleTrapFunctor
{
public:
    virtual void call(); // 0039B46C v00
    virtual al::FunctorBase* clone(); // 0039B42C v04

    NeedleTrap* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5A6C[];
