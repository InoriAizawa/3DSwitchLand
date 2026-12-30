#pragma once

#include "Types.hpp"

struct S_001ECBE0;
struct S_001ECBE0_;
struct S_001ECBE0__;

// 0x8 bytes, as far as is known
struct S_001ECBE0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001ECBE0_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001ECBE0__
{
    s32 unk0; // 0
};

namespace nn { namespace fs { s32 getContentArchiveWorkSize(s32 mediaType, s32 unused, u32 programIdLow, u32 programIdHigh, s32 contentIndex, s32 maxFileNum, s32 maxDirectoryNum); } } // 001ECBC8
namespace nn { namespace fs { s32 getSharedExtSaveDataSize(s64* outTotalBlockNum, s64* outFreeBlockNum, s32* outBlockSize, s32 id); } } // 001ECBE0
