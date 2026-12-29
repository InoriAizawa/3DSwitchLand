#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemPoolEntry;
class KickKoura;

// 0xa38 bytes, as far as is known
class KickKouraPool
{
public:
    s32 mItemNum; // 0
    s32 mMaxItemNum; // 4
    KickKoura** mItems; // 8
    u8 unkC[0xc];
    s32 mEntryNum; // 18
    s32 mMaxEntryNum; // 1C
    ItemPoolEntry** mEntries; // 20
    ItemPoolEntry* mFreeEntry; // 24
    u8 unk28[0xa04];
    sead::SafeString mItemName; // A2C
    s32 mNextItemIndex; // A34
};
