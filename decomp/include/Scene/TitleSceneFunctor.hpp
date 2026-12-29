#pragma once

#include "Types.hpp"

class TitleScene;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class TitleSceneFunctor
{
public:
    virtual void call(); // 0039B674 v00
    virtual al::FunctorBase* clone(); // 0039B634 v04

    TitleScene* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5ABC[];
