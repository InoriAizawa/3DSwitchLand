#pragma once

#include "Types.hpp"

namespace al { class AreaObj; }
namespace al { class AreaObjFunctor; }
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class al::AreaObjFunctor
{
public:
    virtual void call(); // 0039CFA4 v00
    virtual al::FunctorBase* clone(); // 0039CF64 v04

    al::AreaObj* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
