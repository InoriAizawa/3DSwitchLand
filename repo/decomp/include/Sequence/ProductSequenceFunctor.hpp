#pragma once

#include "Types.hpp"

class ProductSequence;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class ProductSequenceFunctor
{
public:
    virtual void call(); // 0039C09C v00
    virtual al::FunctorBase* clone(); // 0039C05C v04

    ProductSequence* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5C4C[];
