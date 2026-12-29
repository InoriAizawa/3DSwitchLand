#pragma once

#include "Types.hpp"

class BlockDragon;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class BlockDragonFunctor
{
public:
    virtual void call(); // 0039C7EC v00
    virtual al::FunctorBase* clone(); // 0039C7AC v04

    BlockDragon* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5D6C[];
