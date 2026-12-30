#pragma once

#include "Types.hpp"

namespace al { class FunctorBase; }
namespace al { class LiveActor; }
namespace al { class LiveActorFunctor; }

// 0x10 bytes, as far as is known
class al::LiveActorFunctor
{
public:
    virtual void call(); // 0039D00C v00
    virtual al::FunctorBase* clone(); // 0039CFCC v04

    al::LiveActor* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
