#pragma once

#include "Types.hpp"

namespace nn { namespace fs { class RomFsDirectoryInfo; } }

// Where the next directory beside this one is, and the first directory and the first file inside it.
// 0xc bytes, as far as is known
class nn::fs::RomFsDirectoryInfo
{
public:
    s32 mNext; // 0
    s32 mFirstDirectory; // 4
    s32 mFirstFile; // 8
};
