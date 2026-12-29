#pragma once

#include "Types.hpp"

namespace nn { namespace fs { class ArchiveEntry; } }

// A mounted archive; its name, up to 8 letters, is one 64-bit number.
// 0x10 bytes, as far as is known
class nn::fs::ArchiveEntry
{
public:
    u32 mNameLow; // 0
    u32 mNameHigh; // 4
    void* mArchive; // 8
    u8 unkC[0x4];
};
