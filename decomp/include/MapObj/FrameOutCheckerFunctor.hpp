#pragma once

#include "Types.hpp"

class FrameOutChecker;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class FrameOutCheckerFunctor
{
public:
    virtual void call(); // 0039BEFC v00
    virtual al::FunctorBase* clone(); // 0039BEBC v04

    FrameOutChecker* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5C0C[];
