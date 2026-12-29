#pragma once

#include "Types.hpp"

class NeedleFloor;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class NeedleFloorFunctor
{
public:
    virtual void call(); // 0039B8E4 v00
    virtual al::FunctorBase* clone(); // 0039B8A4 v04

    NeedleFloor* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
