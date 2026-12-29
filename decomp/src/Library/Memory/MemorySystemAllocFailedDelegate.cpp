#include "Library/Memory/MemorySystemAllocFailedDelegate.hpp"

#include "Library/Sead/AllocFailedCallbackArg.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void al::MemorySystemAllocFailedDelegate::invoke(sead::AllocFailedCallbackArg* arg)
{
    al::MemorySystem* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return;
        }
        pcall<void>(object, &mFunction, (s32)arg);
    }
}
