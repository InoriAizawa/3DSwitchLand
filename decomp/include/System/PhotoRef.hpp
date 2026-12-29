#pragma once

#include "Types.hpp"

class PhotoArchiveCache;
class PhotoAttribute;
class PhotoIndexEntry;
class PhotoInfo;
class PhotoInfoEntry;

// One photo of an archive; mIndex is its place in both caches.
// 0xc bytes, as far as is known
class PhotoRef
{
public:
    virtual PhotoInfo* getConstInfo(); // 00374534 v00
    virtual PhotoInfo* getInfo(); // 002FF3BC v04
    virtual u8* getConstState(); // 00374558 v08
    virtual u8* getState(); // 002FF3C8 v0C
    PhotoIndexEntry* getIndexEntry(); // 0021D2B8
    PhotoInfoEntry* calcInfo(); // 0021D764
    void setAttribute(PhotoAttribute* attribute, s32 fileType); // 002FBD80

    PhotoArchiveCache* mCache; // 4
    s32 mIndex; // 8
};
