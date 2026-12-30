#include "Library/Nn/FsRegisterArchive.hpp"

#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/ArchiveEntry.hpp"
#include "Library/Nn/FsFindArchive.hpp"
#include "Library/Nn/Gxlow.hpp"
#include "Library/Nn/UnitHeap.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

s32 nn::fs::registerArchive(const char* name, void* archive)
{
    s32 nameWords[2];
    s32 nameBuffer[2];
    s8 v12;
    s32 v13;
    s32 nameWordLow;
    s32 nameWordHigh;
    s32 v4;
    s32 v5;
    s32 j;
    s32 letter;
    nn::fs::ArchiveEntry* archiveEntry;
    s32 i = 0;
    s32 v = i;
    for (;;) {
        letter = (s8)name[i];
        if (letter == 0 || letter == 0x3A) break;
        field<u8>(nameBuffer, i) = letter;
        i++;
        if (i < 8) continue;
        nn::dbg::breakAsPanic();
        v4 = v;
        v5 = v;
        j = 0;
        do {
            s8 v6 = field<s8>(j, 0x28E000);
            if (v6 == 0x3A) {
                nameWordLow = v4;
                nameWordHigh = v5;
                goto L37;
            }
            s32 v9 = v5 << 8 | (u32)v4 >> 0x18;
            j++;
            v4 = v6 | v4 << 8;
            v5 = v9 | v6 >> 0x1F;
        } while (j < 8);
        nameWordLow = v;
        nameWordHigh = v;
    L37:;
        s32 v14 = nameWordLow;
        if (nameWordHigh == 0 && v14 == 0) return (s32)(s32)0xE0E046BC;
        s32 entryIndex = 0;
        for (;;) {
            archiveEntry = &sArchiveEntries[entryIndex];
            if (!archiveEntry->mArchive) break;
            u32 nameLow = archiveEntry->mNameLow;
            s32 v15 = nameWordLow;
            if ((s32)archiveEntry->mNameHigh == nameWordHigh && (s32)nameLow == v15) return (s32)(s32)0xC82044B4;
            entryIndex++;
            if (entryIndex >= 32) return (s32)(s32)0xD8604659;
        }
        nn::fs::ArchiveEntry* archiveEntry2 = &sArchiveEntries[entryIndex];
        archiveEntry2->mNameLow = nameWordLow;
        archiveEntry2->mNameHigh = nameWordHigh;
        archiveEntry->mArchive = archive;
        return 0;
    }
    field<u8>(nameBuffer, i) = 0x3A;
    s32 v10 = v;
    s32 v11 = v;
    s32 k = 0;
    for (;;) {
        v12 = field<s8>(nameBuffer, k);
        if (v12 == 0x3A) break;
        v13 = v11 << 8 | (u32)v10 >> 0x18;
        k++;
        v10 = v12 | v10 << 8;
        v11 = v13 | v12 >> 0x1F;
        if (k < 8) continue;
        field<s32>(nameWords, 0x0) = v;
        field<s32>(nameWords, 0x4) = v;
    L1E:;
        nameWordLow = field<s32>(nameWords, 0x0);
        nameWordHigh = field<s32>(nameWords, 0x4);
        goto L37;
    }
    field<s32>(nameWords, 0x0) = v10;
    field<s32>(nameWords, 0x4) = v11;
    goto L1E;
}

void* nn::fnd::UnitHeap::alloc()
{
    s32 isStoreFailed;
    s32 oldCounter;
    s32 isUnlockStoreFailed;
    s32 v14;
    s32 v15;
    s32 heap = (s32)this;
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 counter = ldrex((s32)&mLock);
            if (counter <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            isStoreFailed = strex(-counter, (s32)&mLock);
        } while (isStoreFailed != 0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImplWithoutBarrier();
        }
    }
    mLock.mLockCount++;
    s32* unit_ = (s32*)field<s32>(heap, 0x24);
    if (unit_) {
        field<s32>(heap, 0x24) = *unit_;
        field<s32>(heap, 0x2C)++;
        s32 heapFlags = field<s32>(heap, 0x14);
        heap += 0x14;
        s32 unitSize = field<s32>(heap, 0x4);
        if ((heapFlags & 1) != 0) fillWords(unit_, (s32*)((u8*)unit_ + unitSize), 0);
    }
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            oldCounter = ldrex((s32)&mLock);
            isUnlockStoreFailed = strex(-oldCounter, (s32)&mLock);
        } while (isUnlockStoreFailed != 0);
        if (-oldCounter > 1) v14 = ::svc<0x22, 0x3f>(v15, sAddressArbiter, (s32)&mLock, 0, 1, heap, 0);
    }
    return unit_;
}

s32 nn::fs::ipcOpenFileDirectly(s32* session, s32* file, s32 transaction, s32 archiveId, s32 archivePathType, void* archivePath, u32 archivePathSize, s32 filePathType, void* filePath, u32 filePathSize, s32 openFlags, s32 attributes)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8030204;
    field<s32>(tls(), 0x84) = transaction;
    field<s32>(tls(), 0x88) = archiveId;
    field<s32>(tls(), 0x8C) = archivePathType;
    field<s32>(tls(), 0x90) = archivePathSize;
    field<s32>(tls(), 0x94) = filePathType;
    field<s32>(tls(), 0x98) = filePathSize;
    field<s32>(tls(), 0x9C) = openFlags;
    field<u8>(tls(), 0xA0) = attributes;
    field<u8>(tls(), 0xA1) = (u32)(attributes << 16) >> 0x18;
    field<u8>(tls(), 0xA2) = (u32)(attributes << 8) >> 0x18;
    field<u8>(tls(), 0xA3) = (u32)attributes >> 0x18;
    field<s32>(tls(), 0xA4) = 0x800 | archivePathSize << 0xE | 2;
    field<s32>(tls(), 0xA8) = (s32)archivePath;
    field<s32>(tls(), 0xAC) = 0 | filePathSize << 0xE | 2;
    field<s32>(tls(), 0xB0) = (s32)filePath;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *file = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 sead::BufferedSafeString::format(const char* format, ...)
{
    const char* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    va_list args;
    va_start(args, format);
    s32 length = vsnprintf(stringTop, bufferSize, format, args);
    va_end(args);
    if (length < 0 || length >= bufferSize) {
        length = bufferSize - 1;
        ((char*)stringTop)[bufferSize - 1] = 0;
    }
    return length;
}
