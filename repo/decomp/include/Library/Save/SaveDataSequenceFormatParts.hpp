#pragma once

#include "Types.hpp"

struct S_001EE044;
struct S_001EE044_;

// 0x8 bytes, as far as is known
struct S_001EE044
{
    S_001EE044* unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001EE044_
{
    s32 unk0; // 0
};

namespace nn { namespace fs { s32 FormatSaveData(s32 maxFileNum, s32 maxDirectoryNum, bool isDuplicateAll); } } // 001EC914
namespace nn { namespace fs { s32 ipcFormatSaveData(s32 session, s32 archiveId, s32 pathType, void* path, u32 pathSize, u32 blockNum, s32 maxDirectoryNum, s32 maxFileNum, s32 directoryBucketNum, s32 fileBucketNum, bool isDuplicateAll); } } // 001EE044
namespace nn { namespace fs { s32 calcHashBucketNum(s32 entryNum); } } // 0023E564
