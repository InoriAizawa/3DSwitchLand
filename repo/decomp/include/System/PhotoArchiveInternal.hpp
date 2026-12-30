#pragma once

#include "Types.hpp"

// The photos in the console's own memory.
// 0xc bytes, as far as is known
class PhotoArchiveInternal
{
public:
    PhotoArchiveInternal(); // 002FFA3C
    virtual void vf00(); // 002FFA5C v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool mount(); // 002FF9BC v08
    virtual void unmount(); // 002FFA04 v0C
    virtual bool isMounted(); // 003746E4 v10
    bool getSize(s64* outTotalBlockNum, s64* outFreeBlockNum, s32* outBlockSize); // 00374688

    s32 unk4; // 4
    bool mIsMounted; // 8
    u8 unk9[0x3];
};
