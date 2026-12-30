#pragma once

#include "Types.hpp"

class RotateMapParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class RotateMapPartsFunctor
{
public:
    virtual void call(); // 0039BDC4 v00
    virtual al::FunctorBase* clone(); // 0039BD84 v04

    RotateMapParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5BDC[];
