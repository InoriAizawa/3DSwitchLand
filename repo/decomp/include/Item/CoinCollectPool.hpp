#pragma once

#include "Types.hpp"

class CoinCollect;
class ItemPoolEntry;

// 0xa38 bytes, as far as is known
class CoinCollectPool
{
public:
    s32 mItemNum; // 0
    s32 mMaxItemNum; // 4
    CoinCollect** mItems; // 8
    u8 unkC[0xc];
    s32 mEntryNum; // 18
    s32 mMaxEntryNum; // 1C
    ItemPoolEntry** mEntries; // 20
    ItemPoolEntry* mFreeEntry; // 24
    u8 unk28[0xa10];
};
