#pragma once

#include "Types.hpp"

struct S_001F2A24;

// 0x8 bytes, as far as is known
struct S_001F2A24
{
    s32 unk0; // 0
    s32 unk4; // 4
};

namespace nn { namespace cfg { s32 ipcGetTransferableId(s32 uniqueId, s32* outId); } } // 001F2A24
namespace nn { namespace cfg { s32 ipcGetRegion(u8* outRegion); } } // 001F2A70

extern s32 sCfgSession;
