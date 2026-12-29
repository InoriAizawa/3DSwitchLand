#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemPoolEntry;
class SuperLeafSpecial;

// 0xa3c bytes, as far as is known
class SuperLeafSpecialPool
{
public:
    s32 mItemNum; // 0
    s32 mMaxItemNum; // 4
    SuperLeafSpecial** mItems; // 8
    u8 unkC[0x10];
    s32 mEntryNum; // 1C
    s32 mMaxEntryNum; // 20
    ItemPoolEntry** mEntries; // 24
    ItemPoolEntry* mFreeEntry; // 28
    u8 unk2C[0xa04];
    sead::SafeString mItemName; // A30
    s32 mNextItemIndex; // A38
};
