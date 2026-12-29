#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemPoolEntry;
class KinokoSuperFast;

// 0xa34 bytes, as far as is known
class KinokoSuperFastPool
{
public:
    s32 mItemNum; // 0
    s32 mMaxItemNum; // 4
    KinokoSuperFast** mItems; // 8
    u8 unkC[0x8];
    s32 mEntryNum; // 14
    s32 mMaxEntryNum; // 18
    ItemPoolEntry** mEntries; // 1C
    ItemPoolEntry* mFreeEntry; // 20
    u8 unk24[0xa04];
    sead::SafeString mItemName; // A28
    s32 mNextItemIndex; // A30
};
