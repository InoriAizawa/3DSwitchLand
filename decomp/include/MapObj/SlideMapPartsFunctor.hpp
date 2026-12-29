#pragma once

#include "Types.hpp"

class SlideMapParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class SlideMapPartsFunctor
{
public:
    virtual void call(); // 0039BBBC v00
    virtual al::FunctorBase* clone(); // 0039BB7C v04

    SlideMapParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5B8C[];
