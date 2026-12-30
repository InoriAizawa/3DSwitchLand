#pragma once

#include "Types.hpp"

class SamboHead;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class SamboHeadFunctor
{
public:
    virtual void call(); // 0039CE04 v00
    virtual al::FunctorBase* clone(); // 0039CDC4 v04

    SamboHead* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
