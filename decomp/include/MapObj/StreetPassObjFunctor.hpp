#pragma once

#include "Types.hpp"

class StreetPassObj;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class StreetPassObjFunctor
{
public:
    virtual void call(); // 0039BC24 v00
    virtual al::FunctorBase* clone(); // 0039BBE4 v04

    StreetPassObj* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5B9C[];
