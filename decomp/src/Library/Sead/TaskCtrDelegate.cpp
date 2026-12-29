#include "Library/Sead/TaskCtrDelegateTypes.hpp"
#include "Library/Sead/TaskCtrTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::TaskCtrDelegate::invoke()
{
    sead::TaskCtr* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return;
        }
        pcall<void>(object, &mFunction);
    }
}
