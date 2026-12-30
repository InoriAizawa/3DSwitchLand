#pragma once

#include "Types.hpp"

namespace al { class FileLoaderThread; }
namespace al { class FileLoaderThreadDelegate; }
namespace sead { class Thread; }

// 0x10 bytes, as far as is known
class al::FileLoaderThreadDelegate
{
public:
    virtual void invoke(sead::Thread* thread, s32 message); // 0039AD4C v00

    al::FileLoaderThread* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
