#pragma once

#include "Types.hpp"

class NutLift;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class NutLiftFunctor
{
public:
    virtual void call(); // 0039CBFC v00
    virtual al::FunctorBase* clone(); // 0039CBBC v04

    NutLift* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
