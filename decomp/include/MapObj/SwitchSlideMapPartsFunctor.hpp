#pragma once

#include "Types.hpp"

class SwitchSlideMapParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class SwitchSlideMapPartsFunctor
{
public:
    virtual void call(); // 0039C784 v00
    virtual al::FunctorBase* clone(); // 0039C744 v04

    SwitchSlideMapParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
