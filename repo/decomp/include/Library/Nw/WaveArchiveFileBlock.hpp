#pragma once

#include "Types.hpp"

struct S_0033EEB8;
struct S_0033EEEC;
struct S_0033EEEC_;
struct S_0033EF18;

// 0x22 bytes, as far as is known
struct S_0033EEB8
{
    u8 unk0[0x14];
    u16 unk14; // 14
    u8 unk16[0xa];
    u16 unk20; // 20
};

// 0x8 bytes, as far as is known
struct S_0033EEEC_
{
    u8 unk0[0x8];
};

// 0x22 bytes, as far as is known
struct S_0033EEEC
{
    u8 unk0[0x14];
    u16 unk14; // 14
    u8 unk16[0xa];
    u16 unk20; // 20
};

// 0x22 bytes, as far as is known
struct S_0033EF18
{
    u8 unk0[0x14];
    u16 unk14; // 14
    u8 unk16[0xa];
    u16 unk20; // 20
};

namespace nw { namespace snd { namespace internal { void* getWaveArchiveFileBlock(void* waveArchiveFile); } } } // 0033EEB8
namespace nw { namespace snd { namespace internal { void* getWaveArchiveInfoBlock(void* waveArchiveFile); } } } // 0033EEEC
namespace nw { namespace snd { namespace internal { s32 getWaveArchiveInfoBlockOffset(void* waveArchiveFile); } } } // 0033EF18
