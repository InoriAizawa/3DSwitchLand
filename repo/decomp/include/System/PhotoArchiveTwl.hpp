#pragma once

#include "Types.hpp"

// The photos in the console's own memory, shared with the Nintendo DSi software.
// 0xc bytes, as far as is known
class PhotoArchiveTwl
{
public:
    PhotoArchiveTwl(); // 002FFBEC
    virtual ~PhotoArchiveTwl(); // 002FFC0C v00
    virtual bool mount(); // 002FFB70 v08
    virtual void unmount(); // 002FFBB4 v0C
    virtual bool isMounted(); // 00374738 v10
    virtual s64 getFreeSize(); // 003746EC v14

    s32 unk4; // 4
    bool mIsMounted; // 8
    u8 unk9[0x3];
};
