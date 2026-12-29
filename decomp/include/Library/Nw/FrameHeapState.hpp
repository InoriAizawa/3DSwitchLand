#pragma once

#include "Types.hpp"

namespace nw { namespace ut { class FrameHeapState; } }

// 0x10 bytes, as far as is known
class nw::ut::FrameHeapState
{
public:
    s32 mTag; // 0
    void* mHead; // 4
    void* mTail; // 8
    nw::ut::FrameHeapState* mPrevious; // C
};
