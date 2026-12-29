#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0028E014_38;

// 0x4 bytes, as far as is known
struct S_0028E014_38
{
    u8 unk0[0x4];
};

namespace nn { namespace fs { s32 registerArchive(const char* name, void* archive); } } // 0028DE98
namespace nn { namespace fs { s32 ipcOpenFileDirectly(s32* session, s32* file, s32 transaction, s32 archiveId, s32 archivePathType, void* archivePath, u32 archivePathSize, s32 filePathType, void* filePath, u32 filePathSize, s32 openFlags, s32 attributes); } } // 0028E124
