#pragma once

#include "Types.hpp"

class PukupukuGenerator;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class PukupukuGeneratorFunctor
{
public:
    virtual void call(); // 0039C514 v00
    virtual al::FunctorBase* clone(); // 0039C4D4 v04

    PukupukuGenerator* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5CFC[];
