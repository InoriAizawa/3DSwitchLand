#pragma once

#include "Types.hpp"

class VisibleSwitchMapParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class VisibleSwitchMapPartsFunctor
{
public:
    virtual void call(); // 0039C98C v00
    virtual al::FunctorBase* clone(); // 0039C94C v04

    VisibleSwitchMapParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5DAC[];
