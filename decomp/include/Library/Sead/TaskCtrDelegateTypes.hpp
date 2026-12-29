#pragma once

#include "Types.hpp"

namespace sead { class TaskCtr; }
namespace sead { class TaskCtrDelegate; }

// 0x10 bytes, as far as is known
class sead::TaskCtrDelegate
{
public:
    virtual void invoke(); // 0039AB84 v00

    sead::TaskCtr* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
