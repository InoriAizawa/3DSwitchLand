#pragma once

#include "Library/Nn/CecMessageSize.hpp"
#include "Types.hpp"

namespace nn { namespace fnd { class ExpHeap; } }

// A heap whose blocks can be any size. This one has no lock of its own.
// 0x58 bytes, as far as is known
class nn::fnd::ExpHeap
{
public:
    virtual ~ExpHeap(); // 00392A3C v00
    void finalizeHead(); // 00283E48
    void* alloc(u32 size, s32 alignment, s32 groupId, s32 mode, bool usesMarginOfAlignment); // 00289EF4
    void finalize(); // 001F3318
    void initialize(s32 address, s32 size, s32 options); // 002806C8
    void free(void* memory); // 00283D70

    u8 unk4[0x14];
    nn::fnd::ExpHeapHead mHead; // 18
    s32 mAllocCount; // 54
};
