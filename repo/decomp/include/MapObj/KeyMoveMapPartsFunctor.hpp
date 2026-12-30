#pragma once

#include "Types.hpp"

class KeyMoveMapParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class KeyMoveMapPartsFunctor
{
public:
    virtual void call(); // 0039BFCC v00
    virtual al::FunctorBase* clone(); // 0039BF8C v04

    KeyMoveMapParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5C2C[];
