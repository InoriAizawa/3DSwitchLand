#pragma once

#include "Types.hpp"

class StageScene;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class StageSceneFunctor
{
public:
    virtual void call(); // 0039B5A4 v00
    virtual al::FunctorBase* clone(); // 0039B564 v04

    StageScene* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
