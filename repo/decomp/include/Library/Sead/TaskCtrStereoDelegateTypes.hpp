#pragma once

#include "Types.hpp"

namespace sead { class TaskCtrStereo; }
namespace sead { class TaskCtrStereoDelegate; }

// 0x10 bytes, as far as is known
class sead::TaskCtrStereoDelegate
{
public:
    virtual void invoke(); // 0039AC24 v00

    sead::TaskCtrStereo* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
