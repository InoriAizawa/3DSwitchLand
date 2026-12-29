#pragma once

#include "Types.hpp"

struct S_002BFAC0;
struct S_002BFAC0_;
struct S_002BFE14_4;
namespace nw { namespace snd { namespace internal { class SequenceFileHeader; } } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x8 bytes, as far as is known
struct S_002BFAC0
{
    u8 unk0[0x4];
    nw::snd::internal::SequenceFileHeader* unk4; // 4
};

// 0x20 bytes, as far as is known
struct S_002BFAC0_
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
    u8 unk18[0x4];
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_002BFE14_4
{
    S_002BFE14_4* unk0; // 0
};

extern nw::ut::internal::RuntimeTypeInfo sSequenceSoundTypeInfo;
