#pragma once

#include "Types.hpp"

class Utsubo;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class UtsuboFunctor
{
public:
    virtual void call(); // 0039CB94 v00
    virtual al::FunctorBase* clone(); // 0039CB54 v04

    Utsubo* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
