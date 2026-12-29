#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001DF5B4_0;
struct S_001DF5B4_10;
struct S_001DF5B4_14;
struct S_001DF5B4_14_0;
struct S_001DF5B4_C;

// 0xc bytes, as far as is known
struct S_001DF5B4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001DF5B4_10
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_001DF5B4_14_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_001DF5B4_C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001DF5B4_14
{
    S_001DF5B4_14_0* unk0; // 0
};

namespace al { void popSoundHeapLevel(const sead::SafeString& name); } // 001DF59C
namespace al { bool tryPushSoundHeapLevel(const sead::SafeString& name); } // 001DF5E0
namespace al { bool tryPopSoundHeapLevel(const sead::SafeString& name); } // 001DF6E0
