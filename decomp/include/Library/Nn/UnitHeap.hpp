#pragma once

#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Types.hpp"

namespace nn { namespace fnd { class UnitHeap; } }
namespace nn { namespace fnd { class UnitHeapUnit; } }

// A heap whose blocks all have one size: each free one holds the address of the next.
// 0x3c bytes, as far as is known
class nn::fnd::UnitHeap
{
public:
    UnitHeap() {}
    UnitHeap(u32 unitSize, u32 start, u32 size, s32 alignment, s32 options); // 0028A8FC
    virtual void destruct(); // 0010A2F8 v00
    void initialize(u32 unitSize, u32 start, u32 size, s32 alignment, s32 options); // 0028A9AC
    void* alloc(); // 0028E014
    void free(void* memory); // 0023DECC

    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 mOptions; // 14
    u32 mUnitSize; // 18
    u32 mStart; // 1C
    u32 mSize; // 20
    nn::fnd::UnitHeapUnit* mFreeUnits; // 24
    s32 mAlignment; // 28
    nn::fnd::UnitHeapUnit* unk2C; // 2C
    nn::os::CriticalSection mLock; // 30
};
