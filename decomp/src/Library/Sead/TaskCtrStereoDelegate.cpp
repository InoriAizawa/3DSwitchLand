#include "Library/Sead/TaskCtrStereoDelegateTypes.hpp"
#include "Library/Sead/TaskCtrStereoTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::TaskCtrStereoDelegate::invoke()
{
    sead::TaskCtrStereo* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return;
        }
        pcall<void>(object, &mFunction);
    }
}
