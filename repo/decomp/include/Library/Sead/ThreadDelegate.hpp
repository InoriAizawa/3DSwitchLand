#pragma once

#include "Types.hpp"

namespace sead { class ThreadDelegate; }

// 0x10 bytes, as far as is known
class sead::ThreadDelegate
{
public:
    s32* unk0; // 0
    void* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
