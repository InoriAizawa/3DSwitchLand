#include "Item/CoinCollect.hpp"
#include "Item/CoinCollectPool.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemPoolEntry.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

CoinCollect* ItemDirector::getCoinCollect(al::LiveActor* actor)
{
    ItemPoolEntry* entries;
    CoinCollectPool* coinCollectPool = mCoinCollectPool;
    s32 i = 0;
    s32 entryNum = coinCollectPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? coinCollectPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L11;
        }
        if ((u32)entryNum > (u32)i) {
            entries = coinCollectPool->mEntries[i];
            return (CoinCollect*)field<s32>(entries, 0xC);
        }
    }
L11:;
    entries = NULL;
    return (CoinCollect*)field<s32>(entries, 0xC);
}
