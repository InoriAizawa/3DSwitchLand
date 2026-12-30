#pragma once

#include "Types.hpp"

struct S_001EE0BC;
struct S_0023E420;
struct S_0023E674;
struct S_0023E674_0;

// 0x8 bytes, as far as is known
struct S_0023E420
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001EE0BC
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0023E674_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0023E674
{
    S_0023E674_0* unk0; // 0
};

namespace nn { namespace fs { bool IsSdmcInserted(); } } // 001EC99C
namespace nn { namespace fs { s32 ipcIsSdmcInserted(s32* session, bool* outIsInserted); } } // 001EE0BC
namespace nn { namespace fs { s32 MountSdmc(const char* archiveName); } } // 001EE548
namespace nn { namespace fs { s32 ipcOpenArchive(s32* session, s32* outArchive, s32 archiveId, s32 pathType, void* path, s32 pathSize); } } // 0023E420
namespace nn { namespace fs { s32 getUserSession(); } } // 0023E530
namespace nn { namespace fs { s32 openSaveDataArchive(void** archive, s32 archiveId); } } // 0023E674
namespace nn { namespace fs { s32 GetSdmcSize(s64* outTotalSize, s64* outFreeSize); } } // 0023E740

extern s32 sFsUserSession;
