#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class HeapMgr; }

// The virtual functions of sead::HeapMgr.
// 0x18 bytes, as far as is known
class sead::HeapMgr
{
public:
    virtual void vf00(); // 002F1850 v00
    sead::Heap* setCurrentHeap(sead::Heap* heap); // 002932E4
    sead::Heap* findContainHeap(void* memory); // 0028E8F0
    void* setAllocFailedCallback(void* callback); // 00104E70
    void initialize(u32 size); // 00104E48

    u8 unk4[0x10];
    void* mAllocFailedCallback; // 14
};
