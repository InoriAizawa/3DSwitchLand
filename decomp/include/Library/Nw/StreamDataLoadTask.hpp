#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/TaskManagerExecute.hpp"
#include "Types.hpp"

struct S_C_003D8F88_18;
struct S_C_003D8F88_1C;
struct S_C_003D8F88_1C_0;
namespace nw { namespace snd { namespace internal { namespace driver { class StreamDataLoadTask; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundPlayer; } } } }

// 0x44 bytes, as far as is known
struct S_C_003D8F88_1C_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x87 bytes, as far as is known
struct S_C_003D8F88_18
{
    u8 unk0[0x86];
    u8 unk86; // 86
};

// 0x4 bytes, as far as is known
struct S_C_003D8F88_1C
{
    S_C_003D8F88_1C_0* unk0; // 0
};

// Fills one block of a stream's ring buffer, in the task thread.
// 0x68 bytes, as far as is known
class nw::snd::internal::driver::StreamDataLoadTask : public nw::snd::internal::Task
{
public:
    StreamDataLoadTask(); // 002C52FC
    virtual void execute(); // 002C52DC v08
    bool loadBlocks(); // 002C5180

    nw::snd::internal::driver::StreamSoundPlayer* mPlayer; // 18
    S_C_003D8F88_1C* mStream; // 1C
    void* mBuffers[8]; // 20
    s32 mChannelCount; // 40
    s32 mFilePosition; // 44
    s32 mBlockSize; // 48
    s32 mBufferBlockIndex; // 4C
    s32 mSampleCount; // 50
    s32 mBufferBlockSize; // 54
    s32 mBlockIndex; // 58
    bool mIsLoopStart; // 5C
    bool mIsLastBlock; // 5D
    u8 unk5E[0x2];
    nw::ut::internal::LinkListNode mPlayerLink; // 60
};

namespace nn { namespace dsp { s32 invalidateDataCache(void* address, s32 size); } } // 001F2D4C

extern u8 sStreamLoadBuffer[16384];
