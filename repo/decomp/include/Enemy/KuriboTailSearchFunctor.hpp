#pragma once

#include "Types.hpp"

class KuriboTailSearch;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class KuriboTailSearchFunctor
{
public:
    virtual void call(); // 0039C1D4 v00
    virtual al::FunctorBase* clone(); // 0039C194 v04

    KuriboTailSearch* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5C7C[];
