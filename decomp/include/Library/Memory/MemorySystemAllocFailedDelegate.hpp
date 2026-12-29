#pragma once

#include "Types.hpp"

namespace al { class MemorySystem; }
namespace al { class MemorySystemAllocFailedDelegate; }
namespace sead { class AllocFailedCallbackArg; }

// 0x10 bytes, as far as is known
class al::MemorySystemAllocFailedDelegate
{
public:
    virtual void invoke(sead::AllocFailedCallbackArg* arg); // 0039AC9C v00

    al::MemorySystem* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
