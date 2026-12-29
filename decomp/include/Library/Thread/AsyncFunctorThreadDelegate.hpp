#pragma once

#include "Types.hpp"

namespace al { class AsyncFunctorThread; }
namespace al { class AsyncFunctorThreadDelegate; }
namespace sead { class Thread; }

// 0x10 bytes, as far as is known
class al::AsyncFunctorThreadDelegate
{
public:
    virtual void invoke(sead::Thread* thread, s32 message); // 0039ADFC v00

    al::AsyncFunctorThread* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
