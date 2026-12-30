#pragma once

#include "Types.hpp"

class Burner;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class BurnerFunctor
{
public:
    virtual void call(); // 0039CB2C v00
    virtual al::FunctorBase* clone(); // 0039CAEC v04

    Burner* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
