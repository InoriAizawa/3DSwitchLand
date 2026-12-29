#pragma once

#include "Types.hpp"

struct S_001ECA58;
struct S_001ECA58_;

// 0x8 bytes, as far as is known
struct S_001ECA58
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001ECA58_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

namespace nn { namespace fs { s32 getTwlPhotoSize(s64* outTotalSize, s64* outFreeSize); } } // 001ECA58
namespace nn { namespace fs { s32 mountArchive(const char* archiveName, s32 archiveId); } } // 001ECA60
namespace nn { namespace fs { s32 getArchiveSize(s64* outTotalSize, s64* outFreeSize, s32 mediaType); } } // 0023E748
