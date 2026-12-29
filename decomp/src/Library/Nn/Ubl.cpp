#include "Library/Nn/Ubl.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/S_003D7C0C.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/Applet.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/GlobalList.hpp"
#include "Library/Nn/ListEntry.hpp"
#include "Library/Nw/RomFileStream.hpp"
#include "Library/Rail/RailRiderIsReachedStart.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "Types.hpp"
#include "Unsorted/nn__fs__FileOutputStream.hpp"

extern const char16* sUblLocalListPath;
extern s32 sUblLocalListSize;
extern const char16* sUblGlobalListPath;
extern nn::ubl::GlobalList sUblGlobalList;
extern u8 data_004241E8[];

// Mounts the shared extra data with the block lists and reads both lists; makes an empty local list if there is none.
s32 nn::ubl::initialize()
{
    s32 b48[2];
    nn::fs::FileInputStream stream;
    s32 readSize;
    s32 error;
    s32 entryIndex;
    s32 i;
    s32** p;
    if (sIsUblInitialized) return (s32)(s32)0xD820EBF9;
    nn::fs::Initialize();
    nn::cfg::initialize();
    stream.mFile.mFile = 0;
    stream.mFile.mPositionLow = 0;
    stream.mFile.mPositionHigh = 0;
    stream.mFile.mSizeLow = 0;
    stream.mFile.mSizeHigh = 0;
    S_003D7C0C* s_003D7C0C = data_003D7C0C;
    field<s32>(&stream, 0x0) = (s32)s_003D7C0C;
    field<s32>(&stream, field<s32>(s_003D7C0C, -0x30)) = data_003D7C18;
    s32 mountResult = nn::fs::mountSharedExtSaveData(sUblArchiveName) & (s32)0x80000000;
    if (mountResult >= 0) {
        nn::fnd::IAllocator* iAllocator = nn::init::getAllocator();
        const char16* sUblLocalListPath2 = sUblLocalListPath;
        nn::fnd::IAllocator* allocator = iAllocator;
        s32 listState = 1;
        stream.mFile.mSizeLow = 0;
        stream.mFile.mSizeHigh = 0;
        stream.mFile.mPositionLow = 0;
        stream.mFile.mPositionHigh = 0;
        if ((stream.mFile.tryOpen(sUblLocalListPath2, listState) >> 0x1F) + 1 == 0) {
            listState = 2;
        } else {
            s32 sizeResult = stream.mFile.tryGetSize((s64*)b48);
            if ((s32)((u32)sizeResult >> 0x1F) != 0) nn::err::throwFatalResult(sizeResult);
            s32 sizeLow = field<s32>(b48, 0x0);
            s32 sizeHigh = field<s32>(b48, 0x4);
            if (sizeHigh == 0) {
                if (sizeLow != 0x2EE0) {
                    if ((stream.mFile.mFile & ~1) == 0) goto L5A;
                } else {
                    s32 readResult = stream.mFile.tryRead(&readSize, (void*)sUblLocalList, sizeLow) >> 0x1F;
                    if (readResult + 1 != 0) {
                        listState = 0;
                        if ((stream.mFile.mFile & ~1) == 0) goto L5A;
                    } else if ((stream.mFile.mFile & ~1) == 0) {
                        goto L5A;
                    }
                }
            } else if ((stream.mFile.mFile & ~1) == 0) {
                goto L5A;
            }
            nn::fs::closeFile((void*)(stream.mFile.mFile & ~1));
            stream.mFile.mFile = 0;
        L5A:;
            if (listState == 0) goto L89;
        }
        entryIndex = 0;
        i = 0x1F4;
        p = &sSdCardEvent;
        do {
            i--;
            nn::ubl::ListEntry* listEntry = &sUblLocalList[entryIndex];
            entryIndex += 2;
            listEntry->mIdLow = 0;
            listEntry->mIdHigh = 0;
            p[3] = (s32*)7;
            field<s32>(listEntry, 0xC) = 0;
            field<s32>(listEntry, 0x10) = 0;
            p[6] = (s32*)7;
            p = &p[6];
        } while (i != 0);
        readSize = 0x3E8;
        if (listState == 2) {
            field<s32>(b48, 0x4) = (s32)sUblLocalListPath;
            s32 sUblLocalListSize2 = sUblLocalListSize;
            nn::fs::checkInitialized();
            s32 createResult = nn::fs::createFile((const char16*)field<s32>(b48, 0x4), 0, sUblLocalListSize2, sUblLocalListSize2 >> 0x1F);
            if ((s32)((u32)createResult >> 0x1F) != 0) nn::err::throwFatalResult(createResult);
            s32 writeResult = nn::ubl::writeLocalList() & (s32)0x80000000;
            if (writeResult < 0) {
                error = (s32)(s32)0xF8A0EBEA;
                if ((stream.mFile.mFile & ~1) != 0) goto L27;
                return error;
            }
        }
    L89:;
        const char16* sUblGlobalListPath2 = sUblGlobalListPath;
        s32 hasGlobalList = 0;
        stream.mFile.mSizeLow = 0;
        stream.mFile.mSizeHigh = 0;
        stream.mFile.mPositionLow = 0;
        stream.mFile.mPositionHigh = 0;
        if ((stream.mFile.tryOpen(sUblGlobalListPath2, 1) >> 0x1F) + 1 != 0) {
            s32 globalSizeResult = stream.mFile.tryGetSize((s64*)b48);
            if ((s32)((u32)globalSizeResult >> 0x1F) != 0) nn::err::throwFatalResult(globalSizeResult);
            s32 globalSizeHigh = field<s32>(b48, 0x4);
            s32 globalSizeLow = field<s32>(b48, 0x0);
            s32 v36 = (s32)((join(globalSizeHigh, 0) + join(-1, 0) + join(((u32)globalSizeLow >= 128), 0)) >> 32);
            s32 v37 = globalSizeHigh - (((u32)globalSizeLow >= 128) ^ 1);
            if (v37 < 0) {
                if ((stream.mFile.mFile & ~1) == 0) goto LF5;
            } else {
                s32 headResult = stream.mFile.tryRead(&readSize, (void*)&sUblGlobalList, 128) >> 0x1F;
                if (headResult + 1 == 0) {
                    if ((stream.mFile.mFile & ~1) == 0) goto LF5;
                } else {
                    u32 firstNum = sUblGlobalList.mFirstNum;
                    hasGlobalList = 1;
                    if ((s32)firstNum == 0) {
                        sUblGlobalFirstEntries = NULL;
                    } else {
                        if (firstNum > 0x1F4) firstNum = 0x1F4;
                        sUblGlobalList.mFirstNum = firstNum;
                        s32 firstSize = firstNum * 0xC;
                        void* firstEntries = (void*)vcall<s32>(allocator, 0x0, firstSize, 4);
                        sUblGlobalFirstEntries = (nn::ubl::ListEntry*)firstEntries;
                        if (!firstEntries) {
                            sUblGlobalList.mFirstNum = 0;
                        } else if ((stream.mFile.tryRead(&readSize, firstEntries, firstSize) & (s32)0x80000000) < 0) {
                            vcall<void>(allocator, 0x4, (s32)sUblGlobalFirstEntries);
                            sUblGlobalList.mFirstNum = 0;
                            sUblGlobalFirstEntries = NULL;
                        }
                    }
                    u32 secondNum = sUblGlobalList.mSecondNum;
                    u32 v45 = secondNum;
                    if ((s32)v45 == 0) {
                        sUblGlobalSecondEntries = NULL;
                        if ((stream.mFile.mFile & ~1) == 0) goto LF5;
                    } else {
                        if (secondNum > 0x1DB0) secondNum = 0x1DB0;
                        sUblGlobalList.mSecondNum = secondNum;
                        s32 secondSize = secondNum * 0xC;
                        void* secondEntries = (void*)vcall<s32>(allocator, 0x0, secondSize, 4);
                        sUblGlobalSecondEntries = (nn::ubl::ListEntry*)secondEntries;
                        if (!secondEntries) {
                            sUblGlobalList.mSecondNum = 0;
                            if ((stream.mFile.mFile & ~1) == 0) goto LF5;
                        } else {
                            s32 secondResult = stream.mFile.tryRead(&readSize, secondEntries, secondSize) & (s32)0x80000000;
                            if (secondResult >= 0) {
                                if ((stream.mFile.mFile & ~1) == 0) goto LF5;
                            } else {
                                vcall<void>(allocator, 0x4, (s32)sUblGlobalSecondEntries);
                                sUblGlobalList.mSecondNum = 0;
                                sUblGlobalSecondEntries = NULL;
                                if ((stream.mFile.mFile & ~1) == 0) goto LF5;
                            }
                        }
                    }
                }
            }
            nn::fs::closeFile((void*)(stream.mFile.mFile & ~1));
            stream.mFile.mFile = 0;
        LF5:;
            s32 v54 = hasGlobalList;
            if (v54 != 0) goto L100;
        }
        sUblGlobalList.mMagic = 0x10110811;
        sUblGlobalList.mSecondNum = 0;
        sUblGlobalList.mFirstNum = 0;
        __aeabi_memclr((void*)data_004241E8, 0x74);
        sUblGlobalFirstEntries = NULL;
        sUblGlobalSecondEntries = NULL;
    L100:;
        sIsUblInitialized = true;
        if ((stream.mFile.mFile & ~1) != 0) {
            nn::fs::closeFile((void*)(stream.mFile.mFile & ~1));
            stream.mFile.mFile = 0;
        }
        return 0;
    }
    error = (s32)(s32)0xF960EBFF;
    if ((stream.mFile.mFile & ~1) == 0) return error;
L27:;
    nn::fs::closeFile((void*)(stream.mFile.mFile & ~1));
    stream.mFile.mFile = 0;
    return error;
}

// Writes the console's own list of blocked users back to its file.
s32 nn::ubl::writeLocalList()
{
    s32 writtenSize;
    nn::fs::FileOutputStream stream;
    stream.mFile.mFile = 0;
    stream.mFile.mPositionLow = 0;
    stream.mFile.mPositionHigh = 0;
    stream.mFile.mSizeLow = 0;
    stream.mFile.mSizeHigh = 0;
    s32 v = data_003D7C7C;
    field<s32>(&stream, 0x0) = v;
    field<s32>(&stream, field<s32>(v, -0x30)) = data_003D7C88;
    const char16* sUblLocalListPath2 = sUblLocalListPath;
    stream.mFile.mSizeLow = 0;
    stream.mFile.mSizeHigh = 0;
    stream.mFile.mPositionLow = 0;
    stream.mFile.mPositionHigh = 0;
    s32 openResult = stream.mFile.tryOpen(sUblLocalListPath2, 2);
    s32 result = openResult;
    if ((openResult >> 0x1F) + 1 == 0) {
        if ((stream.mFile.mFile & ~1) == 0) return result;
    } else {
        result = stream.mFile.tryWrite(&writtenSize, (void*)sUblLocalList, 0x2EE0, true);
        s32 file = stream.mFile.mFile & ~1;
        if (file == 0) {
            if ((stream.mFile.mFile & ~1) == 0) return result;
        } else {
            nn::fs::closeFile((void*)(stream.mFile.mFile & ~1));
            stream.mFile.mFile = 0;
            if ((stream.mFile.mFile & ~1) == 0) return result;
        }
    }
    nn::fs::closeFile((void*)(stream.mFile.mFile & ~1));
    stream.mFile.mFile = 0;
    return result;
}
