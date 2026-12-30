#pragma once

#include "Types.hpp"

class Luigi;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class LuigiFunctor
{
public:
    virtual void call(); // 0039CAC4 v00
    virtual al::FunctorBase* clone(); // 0039CA84 v04

    Luigi* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
