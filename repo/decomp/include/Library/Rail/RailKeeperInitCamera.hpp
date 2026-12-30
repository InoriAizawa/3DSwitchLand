#pragma once

#include "Types.hpp"

struct S_001BCAC4;
struct S_001BCAC4_;
struct S_001BCAE0;
namespace al { class SoundProperty; }

// 0x4 bytes, as far as is known
struct S_001BCAC4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001BCAC4_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001BCAE0
{
    s32 unk0; // 0
};

// How often one sound may play at the same time or within some frames.
// 0x14 bytes, as far as is known
class al::SoundProperty
{
public:
    SoundProperty(); // 001BCAFC

    s32 mSoundId; // 0
    s32 mBitFlag; // 4
    s32 mLimitPlayingNum; // 8
    s32 mLimitFrameFrame; // C
    s32 mLimitFramePlayingNum; // 10
};

s32 comparePointers(u32* a, u32* b); // 001BCAC4
s32 compareValues(u32* a, u32* b); // 001BCAE0
