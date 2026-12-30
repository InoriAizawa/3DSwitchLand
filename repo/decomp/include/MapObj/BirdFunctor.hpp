#pragma once

#include "Types.hpp"

class Bird;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class BirdFunctor
{
public:
    virtual void call(); // 0039C9F4 v00
    virtual al::FunctorBase* clone(); // 0039C9B4 v04

    Bird* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5DBC[];
