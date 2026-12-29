#pragma once

#include "Library/Nw/GroupFileReader.hpp"
#include "Types.hpp"

struct S_00341C64;
struct S_00341CD0;

// 0x14 bytes, as far as is known
struct S_00341C64
{
    u8 unk0[0x4];
    S_00341C64* unk4; // 4
    u8 unk8[0x8];
    u16 unk10; // 10
    u8 unk12[0x2];
};

// 0x14 bytes, as far as is known
struct S_00341CD0
{
    u8 unk0[0x4];
    S_00341CD0* unk4; // 4
    nw::ut::BinaryFileHeader unk8; // 8
};

namespace nw { namespace snd { namespace internal { void* getWaveDataBlock(nw::ut::BinaryFileHeader* waveFile); } } } // 00341C64
namespace nw { namespace snd { namespace internal { void* getWaveInfoBlock(nw::ut::BinaryFileHeader* waveFile); } } } // 00341CD0
