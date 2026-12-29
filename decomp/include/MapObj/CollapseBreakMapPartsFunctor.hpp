#pragma once

#include "Types.hpp"

class CollapseBreakMapParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class CollapseBreakMapPartsFunctor
{
public:
    virtual void call(); // 0039C924 v00
    virtual al::FunctorBase* clone(); // 0039C8E4 v04

    CollapseBreakMapParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
