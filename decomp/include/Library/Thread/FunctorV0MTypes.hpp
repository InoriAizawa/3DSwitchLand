#pragma once

#include "Types.hpp"

namespace al { class FunctorBase; }
namespace al { class FunctorV0M; }

// 0x10 bytes, as far as is known
class al::FunctorV0M
{
public:
    virtual void call(); // 0039B334 v00
    virtual al::FunctorBase* clone(); // 0039B2F4 v04

    void* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
