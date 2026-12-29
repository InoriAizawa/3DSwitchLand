#pragma once

#include "Library/Nn/RomFsArchive.hpp"
#include "Types.hpp"

// 0x918 bytes, as far as is known
struct S_003E2E48_4_3E4_0
{
    u8 unk0[0x800];
    nn::fs::RomFsArchive unk800; // 800
};
