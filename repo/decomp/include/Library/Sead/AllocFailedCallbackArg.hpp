#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class AllocFailedCallbackArg; }

// What a heap tells the callback about memory it could not give.
// 0x14 bytes, as far as is known
class sead::AllocFailedCallbackArg
{
public:
    sead::Heap* mHeap; // 0
    u32 mRequestSize; // 4
    s32 mRequestAlignment; // 8
    u32 mAllocSize; // C
    s32 mAllocAlignment; // 10
};
