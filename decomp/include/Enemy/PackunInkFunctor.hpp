#pragma once

#include "Types.hpp"

class PackunInk;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class PackunInkFunctor
{
public:
    virtual void call(); // 0039CD9C v00
    virtual al::FunctorBase* clone(); // 0039CD5C v04

    PackunInk* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
