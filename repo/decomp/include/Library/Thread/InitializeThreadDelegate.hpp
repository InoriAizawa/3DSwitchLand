#pragma once

#include "Types.hpp"

namespace al { class InitializeThread; }
namespace al { class InitializeThreadDelegate; }
namespace sead { class Thread; }

// 0x10 bytes, as far as is known
class al::InitializeThreadDelegate
{
public:
    virtual void invoke(sead::Thread* thread, s32 message); // 0039ADA4 v00

    al::InitializeThread* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
