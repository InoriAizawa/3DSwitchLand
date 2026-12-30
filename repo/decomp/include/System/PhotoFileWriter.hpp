#pragma once

#include "System/PhotoError.hpp"
#include "Types.hpp"

class PhotoAllocator;

// Writes a whole file; what it could not finish is deleted.
// 0x10 bytes, as far as is known
class PhotoFileWriter
{
public:
    PhotoFileWriter(PhotoAllocator* allocator); // 002FA024
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool write(s32 archiveType, const char16* path, void* data, u32 size); // 0021B238 v08

    PhotoAllocator* mAllocator; // 4
    PhotoError mError; // 8
    u8 unk9[0x3];
    s32 mResult; // C
};
