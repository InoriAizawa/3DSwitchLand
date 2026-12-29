#pragma once

#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Types.hpp"

namespace cfl { class Manager; }
namespace nn { namespace fnd { class ExpHeap; } }

// 0xe0 bytes, as far as is known
class cfl::Manager
{
public:
    nn::fnd::ExpHeap* mHeap; // 0
    cfl::ResourceInfo mResource; // 4
    bool mIsBusy; // C0
    bool mIsLargeIcon; // C1
    u8 unkC2[0x2];
    s32 mSuspendFlags; // C4
    CflResult mResult; // C8
    s32 mDetailResult; // CC
    CflResult mResultBeforeClose; // D0
    s32 mDetailResultBeforeClose; // D4
    s32 mAsyncCallback; // D8
    s32 mDrawEndCallback; // DC
};
