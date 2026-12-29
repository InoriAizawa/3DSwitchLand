#include "Library/Sead/TaskMgrPrepareDelegate.hpp"

#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/Thread.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::TaskMgrPrepareDelegate::invoke(sead::Thread* thread, s32 message)
{
    sead::TaskMgr* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return;
        }
        pcall<void>(object, &mFunction, (s32)thread, message);
    }
}
