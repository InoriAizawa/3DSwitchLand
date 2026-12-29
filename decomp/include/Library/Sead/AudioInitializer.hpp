#pragma once

#include "Library/Sead/AudioInitializerBase.hpp"
#include "Types.hpp"

class C_003D7778;
struct S_002BBAC0;
namespace nw { namespace snd { namespace internal { namespace driver { class StreamBufferPool; } } } }

// 0x8 bytes, as far as is known
struct S_002BBAC0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Buffers of one size for the channels of the streams; one bit says for each whether it is in use.
// 0x18 bytes, as far as is known
class nw::snd::internal::driver::StreamBufferPool
{
public:
    void* alloc(); // 002C4368
    void free(void* block); // 00228EC0
    void finalize(); // 002C441C
    void setup(void* buffer, u32 size, s32 blockCount); // 002C4324

    void* mBuffer; // 0
    u32 mBufferSize; // 4
    u32 mBlockSize; // 8
    s32 mBlockCount; // C
    s32 mAllocCount; // 10
    u8 mAllocFlags[4]; // 14
};

// 0x24 bytes, as far as is known
class C_003D7778 : public sead::AudioInitializer
{
public:
};
