#pragma once

#include "Types.hpp"

class ClockMapParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class ClockMapPartsFunctor
{
public:
    virtual void call(); // 0039BB54 v00
    virtual al::FunctorBase* clone(); // 0039BB14 v04

    ClockMapParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
