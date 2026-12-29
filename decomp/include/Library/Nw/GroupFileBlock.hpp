#pragma once

#include "Library/Nw/GroupFileReader.hpp"
#include "Types.hpp"

struct S_00341D74;
struct S_00341DE0;
struct S_00341E44;

// 0x14 bytes, as far as is known
struct S_00341D74
{
    u8 unk0[0x4];
    S_00341D74* unk4; // 4
    u8 unk8[0x8];
    u16 unk10; // 10
    u8 unk12[0x2];
};

// 0x14 bytes, as far as is known
struct S_00341DE0
{
    u8 unk0[0x4];
    S_00341DE0* unk4; // 4
    nw::snd::internal::GroupFileInfoBlock unk8; // 8
    u8 unkC[0x4];
    u16 unk10; // 10
    u8 unk12[0x2];
};

// 0x14 bytes, as far as is known
struct S_00341E44
{
    u8 unk0[0x4];
    S_00341E44* unk4; // 4
    u8 unk8[0x8];
    u16 unk10; // 10
    u8 unk12[0x2];
};

namespace nw { namespace snd { namespace internal { void* getGroupFileBlock(nw::ut::BinaryFileHeader* groupFile); } } } // 00341D74
namespace nw { namespace snd { namespace internal { void* getGroupInfoBlock(nw::ut::BinaryFileHeader* groupFile); } } } // 00341DE0
namespace nw { namespace snd { namespace internal { void* getGroupExtraInfoBlock(nw::ut::BinaryFileHeader* groupFile); } } } // 00341E44
