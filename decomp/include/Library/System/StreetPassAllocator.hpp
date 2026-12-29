#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace al { class StreetPassAllocator; }

// Gives the StreetPass library its memory from one of the game's heaps.
// 0x8 bytes, as far as is known
class al::StreetPassAllocator
{
public:
    virtual void* alloc(u32 size, s32 alignment); // 002933B8 v00
    virtual void free(void* ptr); // 001DCEDC v04

    sead::Heap* mHeap; // 4
};
