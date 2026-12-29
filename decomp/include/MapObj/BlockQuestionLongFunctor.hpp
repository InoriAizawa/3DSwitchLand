#pragma once

#include "Types.hpp"

class BlockQuestionLong;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class BlockQuestionLongFunctor
{
public:
    virtual void call(); // 0039C2A4 v00
    virtual al::FunctorBase* clone(); // 0039C264 v04

    BlockQuestionLong* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
