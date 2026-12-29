#pragma once

#include "Types.hpp"

class TitleSecondLoader;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class TitleSecondLoaderFunctor
{
public:
    virtual void call(); // 0039BE2C v00
    virtual al::FunctorBase* clone(); // 0039BDEC v04

    TitleSecondLoader* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5BEC[];
