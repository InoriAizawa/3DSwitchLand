#pragma once

#include "Types.hpp"

class BombHeiTailGenerator;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class BombHeiTailGeneratorFunctor
{
public:
    virtual void call(); // 0039C854 v00
    virtual al::FunctorBase* clone(); // 0039C814 v04

    BombHeiTailGenerator* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5D7C[];
