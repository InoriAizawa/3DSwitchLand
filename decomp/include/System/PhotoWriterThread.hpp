#pragma once

#include "Library/Nn/ExpHeap.hpp"
#include "Types.hpp"

namespace nn { namespace fnd { class ExpHeapAllocator; } }

// Lets the photo writer's JPEG library take its memory from a heap in the writer's work buffer.
// 0x5c bytes, as far as is known
class nn::fnd::ExpHeapAllocator
{
public:
    void free(void* memory); // 00283D68
    void* alloc(u32 size, s32 alignment); // 002D3FD4

    u8 unk0[0x4];
    nn::fnd::ExpHeap mHeap; // 4
};

void writePhotoOnThread(s32 a0); // 002D3FB8
void func_002D3FFC(); // 002D3FFC
void func_002D4000(); // 002D4000
namespace sead { namespace Endian { u8 noSwapU8(u8 value); } } // 002D4004
namespace sead { namespace Endian { u8 swapU8(u8 value); } } // 002D4008
namespace sead { namespace Endian { u16 noSwapU16(u16 value); } } // 002D400C
namespace sead { namespace Endian { u32 noSwapU32(u32 value); } } // 002D4010
namespace sead { namespace Endian { u64 noSwapU64(u64 value); } } // 002D4014
namespace sead { namespace Endian { u16 swapU16(u16 value); } } // 002D4018
namespace sead { namespace Endian { u32 swapU32(u32 value); } } // 002D4028
namespace sead { namespace Endian { u64 swapU64(u64 value); } } // 002D4030
