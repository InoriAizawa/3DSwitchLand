#include "Library/Sead/FaderTaskCreatedDelegate.hpp"

#include "Library/Sead/FaderTaskBase.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::FaderTaskCreatedDelegate::invoke(sead::TaskBase* task)
{
    sead::FaderTaskBase* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return;
        }
        pcall<void>(object, &mFunction, (s32)task);
    }
}
