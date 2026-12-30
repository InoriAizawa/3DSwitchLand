#pragma once

#include "Types.hpp"

// What the compiler's exception handling keeps for each thread.
// 0x20 bytes, as far as is known
class ExceptionGlobals
{
public:
    u32 mUncaughtNum; // 0
    void* mUnexpectedHandler; // 4
    void* mTerminateHandler; // 8
    bool mIsTerminateCalled; // C
    u8 unkD[0x3];
    void* mCallHook; // 10
    void* mCaughtExceptions; // 14
    void* mPropagatingExceptions; // 18
    u8* mEmergencyBuffer; // 1C
};
