#pragma once

#include "Types.hpp"

class FugumannenGenerator;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class FugumannenGeneratorFunctor
{
public:
    virtual void call(); // 0039C5E4 v00
    virtual al::FunctorBase* clone(); // 0039C5A4 v04

    FugumannenGenerator* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
