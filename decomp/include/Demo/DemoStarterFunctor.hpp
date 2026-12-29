#pragma once

#include "Types.hpp"

class DemoStarter;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class DemoStarterFunctor
{
public:
    virtual void call(); // 0039B7AC v00
    virtual al::FunctorBase* clone(); // 0039B76C v04

    DemoStarter* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5AEC[];
