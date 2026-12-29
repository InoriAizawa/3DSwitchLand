#pragma once

#include "Types.hpp"

class SwingNeedleRoller;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class SwingNeedleRollerFunctor
{
public:
    virtual void call(); // 0039C57C v00
    virtual al::FunctorBase* clone(); // 0039C53C v04

    SwingNeedleRoller* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5D0C[];
