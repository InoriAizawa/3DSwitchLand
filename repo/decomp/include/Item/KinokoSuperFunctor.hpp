#pragma once

#include "Types.hpp"

class KinokoSuper;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class KinokoSuperFunctor
{
public:
    virtual void call(); // 0039B87C v00
    virtual al::FunctorBase* clone(); // 0039B83C v04

    KinokoSuper* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5B0C[];
