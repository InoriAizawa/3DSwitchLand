#pragma once

#include "Types.hpp"

class SwingLift;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class SwingLiftFunctor
{
public:
    virtual void call(); // 0039CED4 v00
    virtual al::FunctorBase* clone(); // 0039CE94 v04

    SwingLift* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
