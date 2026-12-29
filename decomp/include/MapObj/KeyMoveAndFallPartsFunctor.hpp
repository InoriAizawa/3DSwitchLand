#pragma once

#include "Types.hpp"

class KeyMoveAndFallParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class KeyMoveAndFallPartsFunctor
{
public:
    virtual void call(); // 0039C6B4 v00
    virtual al::FunctorBase* clone(); // 0039C674 v04

    KeyMoveAndFallParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
