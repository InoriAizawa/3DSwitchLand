#pragma once

#include "Types.hpp"

// The SD card, where the photos are kept.
// 0xc bytes, as far as is known
class PhotoArchiveSdmc
{
public:
    PhotoArchiveSdmc(); // 002FF67C
    virtual ~PhotoArchiveSdmc(); // 002FF6A0 v00
    virtual bool mount(); // 002FF5F8 v08
    virtual void unmount(); // 002FF64C v0C
    virtual bool isMounted(); // 003745C4 v10
    virtual s64 getFreeSize(); // 00374570 v14

    s32 unk4; // 4
    bool mIsMounted; // 8
    bool mIsSdmcInserted; // 9
    u8 unkA[0x2];
};
