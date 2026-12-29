#pragma once

#include "Types.hpp"

class CameraShaker;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class CameraShakerFunctor
{
public:
    virtual void call(); // 0039B94C v00
    virtual al::FunctorBase* clone(); // 0039B90C v04

    CameraShaker* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5B2C[];
