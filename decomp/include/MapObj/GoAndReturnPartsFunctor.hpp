#pragma once

#include "Types.hpp"

class GoAndReturnParts;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class GoAndReturnPartsFunctor
{
public:
    virtual void call(); // 0039C16C v00
    virtual al::FunctorBase* clone(); // 0039C12C v04

    GoAndReturnParts* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
