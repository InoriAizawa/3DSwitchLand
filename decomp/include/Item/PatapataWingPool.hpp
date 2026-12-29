#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemPoolEntry;
class PatapataWing;

// 0xa30 bytes, as far as is known
class PatapataWingPool
{
public:
    s32 mItemNum; // 0
    s32 mMaxItemNum; // 4
    PatapataWing** mItems; // 8
    u8 unkC[0x4];
    s32 mEntryNum; // 10
    s32 mMaxEntryNum; // 14
    ItemPoolEntry** mEntries; // 18
    ItemPoolEntry* mFreeEntry; // 1C
    u8 unk20[0xa04];
    sead::SafeString mItemName; // A24
    s32 mNextItemIndex; // A2C
};
