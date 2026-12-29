#pragma once

#include "Types.hpp"

namespace sead { class TaskMgr; }
namespace sead { class TaskMgrPrepareDelegate; }
namespace sead { class Thread; }

// 0x10 bytes, as far as is known
class sead::TaskMgrPrepareDelegate
{
public:
    virtual void invoke(sead::Thread* thread, s32 message); // 0039AE54 v00

    sead::TaskMgr* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
