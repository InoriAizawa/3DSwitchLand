#include "Raw.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Types.hpp"

void MetMiiList::copyFile(s32 fromFileIndex, s32 toFileIndex)
{
    s32 miiIndex = 0;
    s32 v2 = miiIndex;
    do {
        s32 mii = (s32)((u8*)this + miiIndex * 3);
        s32 nextMii = (s32)((u8*)this + miiIndex * 3 + 0x3);
        field<u8>(mii, toFileIndex + 0x8) = field<u8>(mii, fromFileIndex + 0x8);
        v2 += 2;
        miiIndex += 2;
        field<u8>(nextMii, toFileIndex + 0x8) = field<u8>(nextMii, fromFileIndex + 0x8);
    } while (v2 < 128);
}

void MetMiiList::clearFile(s32 fileIndex)
{
    s32 v = 0;
    s32 v2 = v;
    s32 v3 = v;
    do {
        s32 v4 = (s32)((u8*)this + v * 3 + fileIndex + 0x3);
        v2 += 2;
        mMetCounts[v * 3 + fileIndex] = v3;
        v += 2;
        field<u8>(v4, 0x8) = v3;
    } while (v2 < 128);
}
