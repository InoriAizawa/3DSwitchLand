#pragma once

#include "Types.hpp"

class SwingMapParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class SwingMapPartsFunctor
{
public:
    virtual void call(); // 0039BC8C v00
    virtual al::FunctorBase* clone(); // 0039BC4C v04

    SwingMapParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5BAC[];
