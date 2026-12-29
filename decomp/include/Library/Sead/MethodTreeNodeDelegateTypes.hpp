#pragma once

#include "Types.hpp"

namespace sead { class MethodTreeNodeDelegate; }

// A function of an object to call; mFunction and mFunctionAdjustment are the compiler's pointer to a member function.
// 0x10 bytes, as far as is known
class sead::MethodTreeNodeDelegate
{
public:
    virtual void invoke(); // 0039ABD4 v00

    void* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
