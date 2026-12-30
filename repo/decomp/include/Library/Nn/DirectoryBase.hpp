#pragma once

#include "Types.hpp"

namespace nn { namespace fs { class DirectoryBase; } }

// 0x4 bytes, as far as is known
class nn::fs::DirectoryBase
{
public:
    s32 tryOpen(const char16* path); // 00245334

    s32 mDirectory; // 0
};
