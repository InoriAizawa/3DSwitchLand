#pragma once

#include "Types.hpp"

class DemoScene;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class DemoSceneFunctor
{
public:
    virtual void call(); // 0039CD34 v00
    virtual al::FunctorBase* clone(); // 0039CCF4 v04

    DemoScene* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
