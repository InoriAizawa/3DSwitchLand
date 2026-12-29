#pragma once

#include "Types.hpp"

class EffectObjSwitch;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class EffectObjSwitchFunctor
{
public:
    virtual void call(); // 0039BE94 v00
    virtual al::FunctorBase* clone(); // 0039BE54 v04

    EffectObjSwitch* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5BFC[];
