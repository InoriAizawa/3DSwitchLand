#pragma once

#include "Types.hpp"

class BlindCloud;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class BlindCloudFunctor
{
public:
    virtual void call(); // 0039B39C v00
    virtual al::FunctorBase* clone(); // 0039B35C v04

    BlindCloud* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5A4C[];
