#pragma once

#include "Types.hpp"

struct S_002C4E58;
struct S_002C4E58_;
struct S_002C4E58__;

// 0x4 bytes, as far as is known
struct S_002C4E58__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002C4E58
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002C4E58_
{
    s32 unk0; // 0
};

namespace nw { namespace snd { namespace internal { namespace driver { s32 getSampleFormat(s32 streamFormat); } } } } // 00228F08
namespace nw { namespace snd { namespace internal { u32 getSampleByByte(u32 byteNum, s32 format); } } } // 002C1A84
