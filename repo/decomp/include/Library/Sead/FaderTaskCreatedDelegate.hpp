#pragma once

#include "Types.hpp"

namespace sead { class FaderTaskBase; }
namespace sead { class FaderTaskCreatedDelegate; }
namespace sead { class TaskBase; }

// Tells the fader that the task it waits for has been made.
// 0x10 bytes, as far as is known
class sead::FaderTaskCreatedDelegate
{
public:
    virtual void invoke(sead::TaskBase* task); // 0039ACF4 v00

    sead::FaderTaskBase* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
