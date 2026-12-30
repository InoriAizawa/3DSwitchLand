#include "Library/Sead/CalculateTaskDelegateTypes.hpp"
#include "Library/Sead/CalculateTaskTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::CalculateTaskDelegate::invoke()
{
    sead::CalculateTask* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return;
        }
        pcall<void>(object, &mFunction);
    }
}
