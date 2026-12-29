#include "Library/Thread/AsyncFunctorThreadDelegate.hpp"

#include "Library/Sead/Thread.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::AsyncFunctorThreadDelegate::invoke(sead::Thread* thread, s32 message)
{
    al::AsyncFunctorThread* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return;
        }
        pcall<void>(object, &mFunction, (s32)thread, message);
    }
}
