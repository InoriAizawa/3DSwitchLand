#pragma once

#include "Types.hpp"

class KoopaCollapseStep;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class KoopaCollapseStepFunctor
{
public:
    virtual void call(); // 0039C444 v00
    virtual al::FunctorBase* clone(); // 0039C404 v04

    KoopaCollapseStep* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5CDC[];
