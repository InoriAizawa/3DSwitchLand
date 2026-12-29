#pragma once

#include "Types.hpp"

class SuperStar;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class SuperStarFunctor
{
public:
    virtual void call(); // 0039CE6C v00
    virtual al::FunctorBase* clone(); // 0039CE2C v04

    SuperStar* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
