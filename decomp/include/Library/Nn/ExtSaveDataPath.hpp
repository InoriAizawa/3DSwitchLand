#pragma once

#include "Types.hpp"

namespace nn { namespace fs { class ExtSaveDataPath; } }

// 0xc bytes, as far as is known
class nn::fs::ExtSaveDataPath
{
public:
    u8 mMediaType; // 0
    u8 unk1[0x3];
    s32 mIdLow; // 4
    s32 mIdHigh; // 8
};
