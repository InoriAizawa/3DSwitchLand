#pragma once

#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Types.hpp"

struct S_0023D69C_14;
struct S_0023D7B0;
struct S_0023D7B0_0;
namespace nn { namespace os { class AddressSpaceManager; } }
namespace nn { namespace os { class SharedMemoryBlock; } }

// 0x4 bytes, as far as is known
struct S_0023D7B0
{
    S_0023D7B0_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0023D7B0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Hands out addresses where memory blocks can be mapped; the blocks form a ring.
// 0x18 bytes, as far as is known
class nn::os::AddressSpaceManager
{
public:
    void initialize(u32 start, u32 size); // 00292260
    void free(nn::os::SharedMemoryBlock* block); // 0023D69C
    u32 allocate(nn::os::SharedMemoryBlock* block, s32 size, s32 gap); // 00288A44

    u32 mStart; // 0
    u32 mEnd; // 4
    nn::os::SharedMemoryBlock* mBlocks; // 8
    nn::os::CriticalSection mLock; // C
};

// 0x4 bytes, as far as is known
struct S_0023D69C_14
{
    u8 unk0[0x4];
};

namespace nn { namespace fs { s32 getFileSize(s64* outSize, void* file); } } // 0023D7B0
