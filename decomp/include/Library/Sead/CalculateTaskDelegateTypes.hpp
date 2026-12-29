#pragma once

#include "Types.hpp"

namespace sead { class CalculateTask; }
namespace sead { class CalculateTaskDelegate; }

// 0x10 bytes, as far as is known
class sead::CalculateTaskDelegate
{
public:
    virtual void invoke(); // 0039AAE4 v00

    sead::CalculateTask* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
