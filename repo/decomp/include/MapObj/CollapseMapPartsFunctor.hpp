#pragma once

#include "Types.hpp"

class CollapseMapParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class CollapseMapPartsFunctor
{
public:
    virtual void call(); // 0039C104 v00
    virtual al::FunctorBase* clone(); // 0039C0C4 v04

    CollapseMapParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
