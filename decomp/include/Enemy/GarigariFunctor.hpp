#pragma once

#include "Types.hpp"

class Garigari;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class GarigariFunctor
{
public:
    virtual void call(); // 0039CC64 v00
    virtual al::FunctorBase* clone(); // 0039CC24 v04

    Garigari* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
