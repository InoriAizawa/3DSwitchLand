#pragma once

#include "Types.hpp"

class SwingSpike;
namespace al { class FunctorBase; }

// Made by SwingSpike::init.
// 0x10 bytes, as far as is known
class SwingSpikeFunctor
{
public:
    virtual void call(); // 0039B60C v00
    virtual al::FunctorBase* clone(); // 0039B5CC v04

    SwingSpike* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5AAC[];
