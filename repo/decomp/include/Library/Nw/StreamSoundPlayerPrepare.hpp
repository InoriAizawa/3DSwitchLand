#pragma once

#include "Types.hpp"

struct S_002C44D8_94;
struct S_002C4880_E20;
struct S_002C48B8_E18;
namespace nw { namespace snd { namespace internal { class StreamDataInfo; } } }

// 0x4 bytes, as far as is known
struct S_002C44D8_94
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_002C48B8_E18
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1f44 bytes, as far as is known
struct S_002C4880_E20
{
    u8 unk0[0x1f40];
    f32 unk1F40; // 1F40
};

// 0x38 bytes, as far as is known
class nw::snd::internal::StreamDataInfo
{
public:
    u8 mFormat; // 0
    bool mIsLoop; // 1
    u8 mChannelCount; // 2
    u8 unk3[0x1];
    s32 mSampleRate; // 4
    s32 mLoopStart; // 8
    s32 mLoopEnd; // C
    s32 mBlockCount; // 10
    s32 mBlockSize; // 14
    s32 mBlockSampleCount; // 18
    s32 mLastBlockSize; // 1C
    s32 mLastBlockSampleCount; // 20
    s32 mLastBlockPaddedSize; // 24
    u8 unk28[0xc];
    s32 mDataOffset; // 34
};
