#pragma once

#include "Types.hpp"

class RailMoveMapParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class RailMoveMapPartsFunctor
{
public:
    virtual void call(); // 0039C23C v00
    virtual al::FunctorBase* clone(); // 0039C1FC v04

    RailMoveMapParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5C8C[];
