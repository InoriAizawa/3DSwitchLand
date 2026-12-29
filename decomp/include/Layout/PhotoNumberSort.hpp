#pragma once

#include "Types.hpp"

struct S_003A0334;
struct S_003A0658;

// 0x4 bytes, as far as is known
struct S_003A0334
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003A0658
{
    s32 unk0; // 0
};

namespace rp { void introSortPhotoFileNumbers(u32* begin, u32* end, s32 depth); } // 003A0334
namespace rp { void introSortPhotoDirectoryNumbers(s32* begin, s32* end, s32 depth); } // 003A0658
