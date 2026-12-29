#include "Library/Nn/FsFindArchive.hpp"

#include "Library/Nn/ArchiveEntry.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern bool sIsLatencyEmulationRandom;
extern s32 sEmulatedLatency;

// Waits as long as a game card would take, in milliseconds.
void nn::fs::emulateLatency(bool isRead)
{
    s32 v4;
    s32 milliseconds = !isRead ? 0x17C : 0x64;
    s32 randomMilliseconds = 0;
    if (milliseconds != 0 && sIsLatencyEmulationEnabled) {
        if (sIsLatencyEmulationRandom) {
            s32 tick = ::svc<0x28, 0x0>(v4);
            if ((tick & 16) != 0) randomMilliseconds = (u32)milliseconds / (u32)((tick & 0xF) + 1);
        }
        s32 shiftedMilliseconds = sEmulatedLatency + randomMilliseconds << 16;
        if ((s32)((u32)shiftedMilliseconds >> 16) != 0) nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)((u32)shiftedMilliseconds >> 16))), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)((u32)shiftedMilliseconds >> 16))) >> 32));
    }
}

// Looks up what stands before the colon of the path.
void* nn::fs::findArchive(const char16* path)
{
    s32 shiftedHigh;
    s32 nameHigh;
    s32 archive;
    char16 letter;
    s32 wantedNameLow = 0;
    s32 readLow = wantedNameLow;
    s32 readHigh = wantedNameLow;
    s32 letterNum = wantedNameLow;
    for (;;) {
        letter = path[letterNum];
        if (letter == 0x3A) break;
        shiftedHigh = readHigh << 8 | (u32)readLow >> 0x18;
        letterNum++;
        readLow = (s8)letter | readLow << 8;
        readHigh = shiftedHigh | (s8)letter >> 0x1F;
        if (letterNum < 8) continue;
        nameHigh = wantedNameLow;
    L16:;
        s32 v7 = wantedNameLow;
        if (nameHigh != 0 || v7 != 0) {
            s32 index = 0;
            for (;;) {
                s32 v9 = wantedNameLow;
                nn::fs::ArchiveEntry* archiveEntry = &sArchiveEntries[index];
                u32 nameLow = archiveEntry->mNameLow;
                if (nameHigh == (s32)archiveEntry->mNameHigh && v9 == (s32)nameLow) break;
                s32 nextNameLow = field<s32>(archiveEntry, 0x10);
                s32 v12 = wantedNameLow;
                if (nameHigh == field<s32>(archiveEntry, 0x14) && v12 == nextNameLow) {
                    archive = ((s32*)&data_003F71C0)[index * 4];
                    return (void*)archive;
                }
                index += 2;
                if (index >= 32) goto L30;
            }
            archive = ((s32*)&data_003F71B0)[index * 4];
            return (void*)archive;
        }
    L30:;
        archive = 0;
        return (void*)archive;
    }
    nameHigh = readHigh;
    wantedNameLow = readLow;
    goto L16;
}
