#include "Library/Sead/FaderTaskDelegate.hpp"

#include "Library/Sead/FaderTaskBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::FaderTaskDelegate::invoke()
{
    sead::FaderTaskBase* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return;
        }
        pcall<void>(object, &mFunction);
    }
}
