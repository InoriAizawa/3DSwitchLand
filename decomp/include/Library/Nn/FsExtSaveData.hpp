#pragma once

#include "Types.hpp"

struct S_001EDD3C;
struct S_001EDD3C_;
struct S_001EDD3C_0;
namespace nn { namespace fnd { class UnitHeap; } }
namespace nn { namespace fs { class ExtSaveDataPath; } }

// 0x10 bytes, as far as is known
struct S_001EDD3C_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001EDD3C
{
    S_001EDD3C_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001EDD3C_
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

namespace nn { namespace fs { s32 openSharedExtSaveData(void** outArchive, nn::fs::ExtSaveDataPath* path); } } // 001EDD3C

extern nn::fnd::UnitHeap sServerArchiveHeap;
