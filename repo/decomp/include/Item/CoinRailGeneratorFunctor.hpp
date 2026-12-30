#pragma once

#include "Types.hpp"

class CoinRailGenerator;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class CoinRailGeneratorFunctor
{
public:
    virtual void call(); // 0039C30C v00
    virtual al::FunctorBase* clone(); // 0039C2CC v04

    CoinRailGenerator* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
