#pragma once

#include "Types.hpp"

class PatanBox;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class PatanBoxFunctor
{
public:
    virtual void call(); // 0039CCCC v00
    virtual al::FunctorBase* clone(); // 0039CC8C v04

    PatanBox* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
