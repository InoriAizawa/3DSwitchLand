#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace al { class LayoutAllocator; }

// 0x8 bytes
class al::LayoutAllocator
{
public:
    LayoutAllocator(sead::Heap* heap); // 0027B348
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void* alloc(s32 size, s32 alignment); // 002DA90C v08
    virtual void free(void* ptr); // 00255670 v0C

    sead::Heap* mHeap; // 4
};
