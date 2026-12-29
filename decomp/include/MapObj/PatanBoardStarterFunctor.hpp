#pragma once

#include "Types.hpp"

class PatanBoardStarter;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class PatanBoardStarterFunctor
{
public:
    virtual void call(); // 0039C4AC v00
    virtual al::FunctorBase* clone(); // 0039C46C v04

    PatanBoardStarter* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
