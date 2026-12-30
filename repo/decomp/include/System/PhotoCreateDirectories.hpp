#pragma once

#include "System/PhotoError.hpp"
#include "Types.hpp"

class PhotoAllocator;
struct S_0021B4A0_0;

// 0x4 bytes, as far as is known
struct S_0021B4A0_0
{
    s32* unk0; // 0
};

namespace rp { PhotoError createPhotoDirectories(s32 archiveType, const char16* path, PhotoAllocator* allocator); } // 0021B4A0
