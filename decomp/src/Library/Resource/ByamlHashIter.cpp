#include "Library/Resource/ByamlHashIter.hpp"

#include "Types.hpp"

al::ByamlHashPair* al::ByamlHashIter::getPairByIndex(s32 index)
{
    if (index >= 0) {
        u32* data = mData;
        s32 v = data ? (s32)(*data >> 8) : 0;
        if (v > index) {
            if (data) data = &data[1];
            return (al::ByamlHashPair*)&data[index * 2];
        }
    }
    return NULL;
}

al::ByamlHashPair* al::ByamlHashIter::findPair(s32 keyIndex)
{
    s32 middle;
    u32* data = mData;
    s32 low = 0;
    if (!data) {
    } else {
        s32 high = *data >> 8;
        if (high > 0) {
            for (;;) {
                middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
                s32 diff = keyIndex - (data[middle * 2 + 1] & 0xFFFFFF);
                if (diff > 0) {
                    low = middle + 1;
                } else {
                    if (diff >= 0) break;
                    high = middle;
                    if (diff == 0) break;
                }
                if (high <= low) return NULL;
            }
            return (al::ByamlHashPair*)&data[middle * 2 + 1];
        }
    }
    return NULL;
}
