#pragma once

#include "Types.hpp"

namespace al { class SaveDataHeader; }

// What each save file starts with: a CRC-32 of what follows it, the format's version and the size.
// 0xc bytes, as far as is known
class al::SaveDataHeader
{
public:
    u32 calcChecksum(); // 002F348C

    u32 mChecksum; // 0
    u32 mVersion; // 4
    u32 mSize; // 8
};

namespace al { s32 checkSaveDataFormat(); } // 001D196C
namespace al { s32 mountSaveData(); } // 001D198C
namespace al { s32 commitSaveData(); } // 001D199C
namespace al { s32 unmountSaveData(); } // 001D19AC
namespace nn { namespace fs { s32 MountSaveData(const char* archiveName); } } // 001EC77C
namespace nn { namespace fs { s32 CommitSaveData(const char* archiveName); } } // 001EC7F4
namespace nn { namespace fs { s32 getSaveDataFormatInfo(s32* maxFileNum, s32* maxDirectoryNum, bool* isDuplicateAll); } } // 001ECAA8

extern u8 data_003D9428[];
extern u8 data_003DA1B4[];
extern void* sSaveDataArchive;
