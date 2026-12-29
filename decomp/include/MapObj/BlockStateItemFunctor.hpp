#pragma once

#include "Types.hpp"

class BlockStateItem;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class BlockStateItemFunctor
{
public:
    virtual void call(); // 0039BCF4 v00
    virtual al::FunctorBase* clone(); // 0039BCB4 v04

    BlockStateItem* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
