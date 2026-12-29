#pragma once

#include "Types.hpp"

struct S_001F32E4;
namespace nn { namespace fnd { class ExpHeapHead; } }
namespace nn { namespace fnd { class ExpHeapInfo; } }
namespace nn { namespace fnd { class ExpMemBlock; } }
namespace nn { namespace fnd { class MemRegion; } }

// A piece of memory that goes back to the heap.
// 0x8 bytes, as far as is known
class nn::fnd::MemRegion
{
public:
    nn::fnd::ExpMemBlock* mStart; // 0
    s32 mEnd; // 4
};

// What stands in front of each block; the signature is "FR" for a free one and "UD" for a used one.
// 0x10 bytes, as far as is known
class nn::fnd::ExpMemBlock
{
public:
    u16 mSignature; // 0
    u16 mAttribute; // 2
    u32 mSize; // 4
    nn::fnd::ExpMemBlock* mPrev; // 8
    nn::fnd::ExpMemBlock* mNext; // C
};

// 0x18 bytes, as far as is known
class nn::fnd::ExpHeapInfo
{
public:
    static void* allocUsedBlockFromFreeBlock(nn::fnd::ExpHeapInfo* info, nn::fnd::ExpMemBlock* freeBlock, void* memory, u32 size, s32 direction); // 0010A608
    bool recycleRegion(nn::fnd::MemRegion* region); // 001F3438

    nn::fnd::ExpMemBlock* mFreeHead; // 0
    nn::fnd::ExpMemBlock* mFreeTail; // 4
    nn::fnd::ExpMemBlock* mUsedHead; // 8
    nn::fnd::ExpMemBlock* mUsedTail; // C
    u16 mGroupId; // 10
    u16 mFeature; // 12
    bool mUsesMarginOfAlignment; // 14
    u8 unk15[0x3];
};

// 0xc bytes, as far as is known
struct S_001F32E4
{
    u16 unk0; // 0
    u8 unk2[0x2];
    u8 unk4; // 4
    u8 unk5[0x3];
    u16 unk8; // 8
    u8 unkA[0x2];
};

namespace nn { namespace dsp { s32 recvData(s32 index, u16* data); } } // 001F32E4
namespace nn { namespace fnd { nn::fnd::ExpHeapHead* createExpHeap(nn::fnd::ExpHeapHead* head, s32 address, s32 size, s32 options); } } // 001F3344
namespace nn { namespace fnd { void freeToExpHeap(nn::fnd::ExpHeapHead* heap, void* memory); } } // 001F33D8
namespace nn { namespace fnd { bool isValidDate(s32 year, s32 month, s32 day); } } // 001F3758
