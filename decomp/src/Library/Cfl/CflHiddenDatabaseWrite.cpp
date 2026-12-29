#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseLoad.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/CflWrap.hpp"
#include "Library/Cfl/FileFunctionTable.hpp"
#include "Library/Cfl/HiddenEntry.hpp"
#include "Library/Cfl/HiddenMiiData.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void cfl::stepCreateDirectory(cfl::FileAccessor* file)
{
    s32 callResult;
    s32 state;
    for (;;) {
        state = file->mState;
        if (state != 0) break;
        file->mPosition = 0;
        file->mState = 1;
        s32 slashIndex = cfl::getStringLength(&file->mPath[0]) - 1;
        if (slashIndex > 0) {
            while (file->mPath[slashIndex] != 0x2F) {
                slashIndex--;
                if (slashIndex <= 0) goto L18;
            }
            file->mPosition = slashIndex;
            file->mPath[slashIndex] = 0;
        }
    L18:;
        if (!file->mFunctions->mCreateDirectory) {
            callResult = 3;
        } else {
            callResult = vcall<s32>(file, 0x28, (s32)file->mPath);
        }
        file->mResult = (CflResult)callResult;
        if (callResult != 0xA) continue;
        return;
    }
    if (state != 1) return;
    s32 position = file->mPosition;
    if (position != 0) file->mPath[position] = 0x2F;
    CflResult result = file->mResult;
    if (result == cCflResult_Busy) return;
    s32 detailResult = file->mDetailResult;
    cfl::getManager()->mIsBusy = false;
    cfl::Manager* manager = cfl::getManager();
    CflResult result2 = manager->mResult;
    if (result2 == cCflResult_Success || result2 == cCflResult_Busy) {
        cfl::getManager()->mResult = result;
        cfl::getManager()->mDetailResult = detailResult;
    }
    s32 callback = file->mCallback;
    if (callback == 0) return;
    ((void (*)(s32, s32))callback)((s32)file, file->mDetailResult);
}

// Gives each Mii its place in the list, in place of the oldest one when the list is full, and writes them.
void cfl::writeHiddenMiis(cfl::FileAccessor* file)
{
    cfl::HiddenDatabase* hiddenDatabase = sCflHiddenDatabase;
    u32* hiddenList = &sCflDatabase->mHiddenMagic;
    void* entryIndices = cfl::allocate(0x100, 32);
    s32 i = 0;
    if (hiddenDatabase->mRegisterNum > 0) {
        do {
            s32 emptyIndex = -1;
            cfl::HiddenMiiData* hiddenMiiData = &hiddenDatabase->mRegisterData[i];
            for (s32 j = 0; j < 0xBB8; j++) {
                bool isEmpty = cfl::isCreateIDEmpty((cfl::CreateID*)((u8*)hiddenList + j * 14 + 0x8));
                if (isEmpty) {
                    emptyIndex = j;
                    break;
                }
            }
            s32 entryIndex = (s16)emptyIndex;
            s32 sameIndex = -1;
            for (s32 k = 0; k < 0xBB8; k++) {
                bool isSame = cfl::isCreateIDEqual((cfl::CreateID*)((u8*)hiddenList + k * 14 + 0x8), &hiddenMiiData->mCreateID);
                if (isSame) {
                    sameIndex = k;
                    break;
                }
            }
            s32 foundIndex = (s16)sameIndex;
            if (foundIndex < 0) {
                if (entryIndex >= 0) {
                    void* newEntry = (u8*)hiddenList + entryIndex * 14 + 0x8;
                    __aeabi_memclr(newEntry, 0xE);
                    field<u16>(newEntry, 0xA) |= 0x7FFF;
                    field<u16>(newEntry, 0xC) |= 0x7FFF;
                    s16 tailIndex = field<s16>(hiddenList, 0x6);
                    if (tailIndex != -1) {
                        s32 tailEntry = (s32)((u8*)hiddenList + tailIndex * 14 + 0x8);
                        field<u16>(tailEntry, 0xA) = entryIndex & ~0x8000 | field<u16>(tailEntry, 0xA) & 0x8000;
                        s32 v14 = field<s16>(hiddenList, 0x6);
                        u16 v15 = field<u16>(newEntry, 0xC);
                        if (v14 == -1) v14 = 0x7FFF;
                        field<u16>(newEntry, 0xC) = v15 & 0x8000 | v14 & ~0x8000;
                        field<u16>(hiddenList, 0x6) = entryIndex;
                        field<u16>(newEntry, 0xA) |= 0x7FFF;
                    } else {
                        field<u16>(hiddenList, 0x4) = entryIndex;
                        field<u16>(hiddenList, 0x6) = entryIndex;
                        field<u16>(newEntry, 0xC) |= 0x7FFF;
                        field<u16>(newEntry, 0xA) |= 0x7FFF;
                    }
                    memcpy(newEntry, &hiddenMiiData->mCreateID, 0xA);
                    field<u16>(newEntry, 0xA) = field<u16>(newEntry, 0xA) & ~0x8000 | 0x8000 & hiddenMiiData->mPersonal << 0xF;
                } else {
                    s16 headIndex = field<s16>(hiddenList, 0x4);
                    s32 v19 = -1;
                    void* oldestEntry = (u8*)hiddenList + headIndex * 14 + 0x8;
                    if ((u32)headIndex < 0xBB8) {
                        u16 oldestNext = field<u16>(oldestEntry, 0xA);
                        s32 v21 = field<s16>(hiddenList, 0x6);
                        s32 newHeadIndex = -0x20000 == oldestNext << 0x11 ? -1 : oldestNext & ~0x8000;
                        field<u16>(hiddenList, 0x4) = newHeadIndex;
                        s32 newHeadEntry = (s32)((u8*)hiddenList + newHeadIndex * 14);
                        field<u16>(hiddenList, 0x6) = headIndex;
                        s32 lastEntry = (s32)((u8*)hiddenList + v21 * 14 + 0x8);
                        field<u16>(newHeadEntry, 0x14) |= 0x7FFF;
                        field<u16>(lastEntry, 0xA) = (headIndex == -1 ? 0x7FFF : headIndex) & ~0x8000 | field<u16>(lastEntry, 0xA) & 0x8000;
                        __aeabi_memclr(oldestEntry, 0xE);
                        u16 v27 = field<u16>(oldestEntry, 0xA);
                        if (v21 == -1) v21 = 0x7FFF;
                        field<u16>(oldestEntry, 0xA) = v27 | 0x7FFF;
                        s32 v28 = field<u16>(oldestEntry, 0xC) | 0x7FFF;
                        field<u16>(oldestEntry, 0xC) = v28;
                        field<u16>(oldestEntry, 0xC) = v21 & ~0x8000 | (u16)v28 & 0x8000;
                        field<u16>(oldestEntry, 0xA) |= 0x7FFF;
                        memcpy(oldestEntry, &hiddenMiiData->mCreateID, 0xA);
                        field<u16>(oldestEntry, 0xA) = field<u16>(oldestEntry, 0xA) & ~0x8000 | 0x8000 & hiddenMiiData->mPersonal << 0xF;
                        v19 = headIndex;
                    }
                    entryIndex = (s16)v19;
                }
            } else {
                entryIndex = foundIndex;
                s32 v31 = field<u8>(hiddenDatabase, 0x2A02);
                s32 v32 = 0;
                if (v31 != v32) {
                    v31 = entryIndex;
                    v32 = 0xBB8;
                }
                if ((u32)v31 < (u32)v32) {
                    cfl::CreateID* createID = (cfl::CreateID*)((u8*)hiddenList + entryIndex * 14 + 0x8);
                    bool v33 = cfl::isCreateIDEmpty(createID);
                    if (!v33 && field<s16>(hiddenList, 0x6) != entryIndex) {
                        u16 prevLink = field<u16>(createID, 0xC);
                        s32 prevIndex = -0x20000 == prevLink << 0x11 ? -1 : prevLink & ~0x8000;
                        if (prevIndex != -1) {
                            s32 prevEntry = (s32)((u8*)hiddenList + (-0x20000 == prevLink << 0x11 ? -1 : prevLink & ~0x8000) * 14 + 0x8);
                            u16 v38 = field<u16>(createID, 0xA);
                            u16 v39 = field<u16>(prevEntry, 0xA);
                            s32 v40 = -0x20000 == v38 << 0x11 ? -1 : v38 & ~0x8000;
                            if (v40 == -1) v40 = 0x7FFF;
                            field<u16>(prevEntry, 0xA) = v40 & ~0x8000 | v39 & 0x8000;
                        }
                        u16 nextLink = field<u16>(createID, 0xA);
                        s32 nextIndex = -0x20000 == nextLink << 0x11 ? -1 : nextLink & ~0x8000;
                        if (nextIndex != -1) {
                            s32 nextEntry = (s32)((u8*)hiddenList + (-0x20000 == nextLink << 0x11 ? -1 : nextLink & ~0x8000) * 14 + 0x8);
                            u16 v44 = field<u16>(createID, 0xC);
                            u16 v45 = field<u16>(nextEntry, 0xC);
                            s32 v46 = -0x20000 == v44 << 0x11 ? -1 : v44 & ~0x8000;
                            if (v46 == -1) v46 = 0x7FFF;
                            field<u16>(nextEntry, 0xC) = v46 & ~0x8000 | v45 & 0x8000;
                        }
                        if (field<s16>(hiddenList, 0x4) == entryIndex) {
                            u16 v47 = field<u16>(createID, 0xA);
                            field<u16>(hiddenList, 0x4) = -0x20000 == v47 << 0x11 ? -1 : v47 & ~0x8000;
                        }
                        s32 oldTailEntry = (s32)((u8*)hiddenList + field<s16>(hiddenList, 0x6) * 14 + 0x8);
                        field<u16>(oldTailEntry, 0xA) = entryIndex & ~0x8000 | field<u16>(oldTailEntry, 0xA) & 0x8000;
                        s32 v49 = field<s16>(hiddenList, 0x6);
                        u16 v50 = field<u16>(createID, 0xC);
                        if (v49 == -1) v49 = 0x7FFF;
                        field<u16>(createID, 0xC) = v50 & 0x8000 | v49 & ~0x8000;
                        field<u16>(createID, 0xA) |= 0x7FFF;
                        field<u16>(hiddenList, 0x6) = entryIndex;
                    }
                }
            }
            s32 indexSlot = (s32)((u8*)entryIndices + i * 2);
            i++;
            field<u16>(indexSlot, 0x0) = entryIndex;
        } while (hiddenDatabase->mRegisterNum > i);
    }
    s32 writeIndex = 0;
    if (hiddenDatabase->mRegisterNum > 0) {
        for (;;) {
            s32 writeNum = 1;
            cfl::HiddenMiiData* hiddenMiiData2 = &hiddenDatabase->mRegisterData[writeIndex];
            s16 firstEntryIndex = field<s16>(entryIndices, writeIndex * 2);
            u16 registerNum = hiddenDatabase->mRegisterNum;
            if (writeIndex + 1 < registerNum) {
                while (field<s16>(entryIndices, writeIndex * 2 + writeNum * 2) == firstEntryIndex + writeNum) {
                    writeNum++;
                    if (writeIndex + writeNum >= registerNum) break;
                }
            }
            s32 wordOffset = firstEntryIndex * 7 * 3;
            s32 writeSize = writeNum * 0x54;
            bool v56 = cfl::isInitialized();
            if (v56) {
                cfl::getManager()->mIsBusy = true;
                cfl::getManager()->mResult = cCflResult_Busy;
            }
            file->mIsFlush = false;
            file->mState = 0;
            file->mCallback = 0;
            file->mBuffer = hiddenMiiData2;
            file->mPosition = (wordOffset << 2) + 0xE4C0;
            file->mBufferSize = writeSize;
            file->unk10 = 0;
            file->mStep = (s32)&cfl::stepWriteFile;
            cfl::stepWriteFile(file);
            CflResult writeResult = cfl::getResult();
            if (writeResult == cCflResult_Busy) cfl::waitAsync();
            CflResult blockResult = cfl::getResult();
            if (blockResult != cCflResult_Success) break;
            bool isLoaded = false;
            bool v65 = cfl::isInitialized();
            if (v65) isLoaded = sCflHiddenDatabase->mIsLoaded;
            if (isLoaded) memcpy((u8*)hiddenDatabase->mData + wordOffset * 4, hiddenMiiData2, writeSize);
            writeIndex += writeNum;
            if (hiddenDatabase->mRegisterNum <= writeIndex) goto L187;
        }
        cfl::getManager()->mResult = (CflResult)5;
    }
L187:;
    cfl::deallocate(entryIndices);
    cfl::closeFile(file);
    if (file->mResult != cCflResult_Success) cfl::getManager()->mResult = (CflResult)5;
    CflResult result = cfl::getResult();
    if (result != cCflResult_Success) {
        file->mState = 0;
        file->mCallback = 0;
        file->mPosition = 0;
        file->mBuffer = NULL;
        file->mBufferSize = 0;
        file->unk10 = 0;
        file->mStep = (s32)&cfl::stepCloseFile;
        cfl::stepCloseFile(file);
        return;
    }
    cfl::Database* sCflDatabase2 = sCflDatabase;
    sCflDatabase2->mIsHiddenChanged = true;
    s32 callback = hiddenDatabase->mCallback;
    if (sCflDatabase2) {
        s32 canSave = 0;
        bool v76 = cfl::isSuspended(1);
        if (!v76 && !cfl::isSuspended(0)) canSave = 1;
        if (canSave != 0) {
            sCflDatabase2->mSaveEndCallback = callback;
            sCflDatabase2->mSaveKind = 2;
            cfl::startDatabaseCrc(file, (s32)&cfl::onSaveCrcCalculated);
            cfl::getResult();
        }
    }
}

void cfl::writeRecentMiis(cfl::FileAccessor* file)
{
    if (cfl::getResult() == cCflResult_Success) cfl::writeFileAsync(file, &sCflDatabase->mRecentMagic, 0x1CA0, 0xC820, true, (s32)&cfl::onRecentMiisWritten);
}

s32 cfl::writeMemoryFile(cfl::MemoryFileAccessor* file, void* buffer, s32 size, bool isFlush)
{
    s32 memoryPosition = file->mMemoryPosition;
    s32 memorySize = file->mMemorySize;
    s32 writeEnd = memoryPosition + size;
    if ((u32)writeEnd > (u32)memorySize) size = memorySize - memoryPosition;
    s32 writtenSize = size;
    if (writtenSize != 0) memcpy(&sCflMemoryFile[memoryPosition], buffer, writtenSize);
    file->mResult = cCflResult_Success;
    file->mDetailResult = writtenSize;
    return 0;
}

void cfl::onLoadCrcCalculated(cfl::FileAccessor* file, s32 crc)
{
    cfl::Database* sCflDatabase2 = sCflDatabase;
    if ((u16)crc == 0) {
        cfl::getManager()->mResult = cCflResult_Success;
        if ((s32)sCflDatabase2->mHiddenMagic != 0x45484643) {
            sCflDatabase2->mHiddenMagic = 0x45484643;
            sCflDatabase2->mHiddenHead = -1;
            s32 i = 0;
            sCflDatabase2->mHiddenTail = -1;
            do {
                cfl::HiddenEntry* hiddenEntry = &sCflDatabase2->mHiddenEntries[i];
                __aeabi_memclr(hiddenEntry, 0xE);
                i++;
                hiddenEntry->mNext |= 0x7FFF;
                hiddenEntry->mPrev |= 0x7FFF;
            } while (i < 0xBB8);
        }
    } else {
        cfl::getManager()->mResult = cCflResult_NoDatabase;
        cfl::suspend(1);
    }
    file->mCallback = sCflDatabase2->mLoadEndCallback;
    file->mState = 0;
    file->mPosition = 0;
    file->mBuffer = NULL;
    file->mBufferSize = 0;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepCloseFile;
    cfl::stepCloseFile(file);
}

void cfl::onDatabaseRead(cfl::FileAccessor* file)
{
    cfl::Database* sCflDatabase2 = sCflDatabase;
    CflResult readResult = cfl::getResult();
    if (readResult == cCflResult_Success) {
        if ((s32)sCflDatabase2->mMagic == 0x474F4643) {
            s32 recentSize = 0x1CA0;
            if ((s32)sCflDatabase2->mRecentMagic == 0x41524643) {
                s32 v4 = recentSize;
                if (cfl::calcCrc16(0, &sCflDatabase2->mRecentMagic, recentSize) == 0) goto L37;
                recentSize = v4;
            }
            __aeabi_memclr(&sCflDatabase2->mRecentMagic, recentSize);
            sCflDatabase2->mRecentMagic = 0x41524643;
        L37:;
            sCflDatabase2->mIsRecentChanged = false;
            if (cfl::isInitialized()) {
                cfl::Manager* manager = cfl::getManager();
                if (manager->mIsBusy) goto L4C;
            }
            if (cfl::isInitialized()) {
                cfl::getManager()->mIsBusy = true;
                cfl::getManager()->mResult = cCflResult_Busy;
            }
        L4C:;
            sCflDatabase2->mCrcData = (u8*)sCflDatabase2;
            sCflDatabase2->mCrcSize = 0xC820;
            sCflDatabase2->mCrcOffset = 0;
            sCflDatabase2->mCurrentCrc = 0;
            sCflDatabase2->mCrcCallback = (s32)&cfl::onLoadCrcCalculated;
            sCflDatabase2->mCrcFile = file;
            cfl::calcDatabaseCrc();
            return;
        }
    } else if (readResult != cCflResult_FileError) {
        goto L15;
    }
    cfl::getManager()->mResult = cCflResult_NoDatabase;
    cfl::suspend(1);
L15:;
    file->mCallback = sCflDatabase2->mLoadEndCallback;
    file->mState = 0;
    file->mPosition = 0;
    file->mBuffer = NULL;
    file->mBufferSize = 0;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepCloseFile;
    cfl::stepCloseFile(file);
}

void cfl::onSaveFileOpened(cfl::FileAccessor* file)
{
    if (cfl::getResult() != cCflResult_Success) {
        cfl::getManager()->mResult = (CflResult)5;
        return;
    }
    cfl::writeFileAsync(file, sCflDatabase, 0xC820, 0, true, (s32)&cfl::onDatabaseWritten);
}

s32 cfl::createFsFileOnDisk(cfl::FileAccessor* file, s32 size)
{
    s32 widePath[135];
    s32 detailResult;
    cfl::createParentDirectories(&file->mPath[0]);
    nn::fs::checkInitialized();
    mbstowcs((const char16*)widePath, &file->mPath[0], 0x10E);
    s32 createResult = nn::fs::createFile((const char16*)widePath, 0, size, 0);
    file->mFileResult = createResult;
    if ((createResult >> 0x1F) + 1 != 0) {
        file->mResult = cCflResult_Success;
        file->mDetailResult = 0;
    } else {
        if ((s32)((u32)(createResult & 0x3FC00) >> 0xA) == 0x11 && (createResult & 0x3FF) >= 0xB4 && (createResult & 0x3FF) <= 0xC7) {
            detailResult = -1;
            file->mResult = cCflResult_Success;
        } else {
            file->mResult = cCflResult_FileError;
            detailResult = -0x80;
        }
        file->mDetailResult = detailResult;
    }
    return file->mResult;
}

s32 cfl::deleteFsFileOnDisk(cfl::FileAccessor* file)
{
    s32 widePath[135];
    s32 detailResult;
    nn::fs::checkInitialized();
    mbstowcs((const char16*)widePath, &file->mPath[0], 0x10E);
    s32 deleteResult = nn::fs::deleteFile((const char16*)widePath);
    file->mFileResult = deleteResult;
    if ((deleteResult >> 0x1F) + 1 != 0) {
        file->mResult = cCflResult_Success;
        file->mDetailResult = 0;
    } else {
        if ((s32)((u32)(deleteResult & 0x3FC00) >> 0xA) == 0x11 && (deleteResult & 0x3FF) >= 0x64 && (deleteResult & 0x3FF) <= 0xB3) {
            detailResult = -2;
            file->mResult = cCflResult_Success;
        } else {
            file->mResult = cCflResult_FileError;
            detailResult = -0x80;
        }
        file->mDetailResult = detailResult;
    }
    return file->mResult;
}

s32 cfl::createMemoryFileOnDisk(cfl::MemoryFileAccessor* file, s32 size)
{
    file->mResult = cCflResult_Success;
    file->mDetailResult = 0;
    return 0;
}

void cfl::createParentDirectories(const char* path)
{
    s32 widePath[135];
    s32 pathCopy[64];
    strlcpy((const char*)pathCopy, path, 0x100);
    const char* name = (const char*)pathCopy;
    s32 isRoot = 1;
    for (;;) {
        s32 slashIndex = cfl::findLetter(name, 0x2F);
        if (name[slashIndex] == 0) break;
        if (isRoot == 0 && *name != 0x2E) {
            ((char*)name)[slashIndex] = 0;
            nn::fs::checkInitialized();
            mbstowcs((const char16*)widePath, (const char*)pathCopy, 0x10E);
            s32 createResult = nn::fs::createDirectory((const char16*)widePath);
            if ((createResult >> 0x1F) + 1 == 0 && (s32)((u32)(createResult & 0x3FC00) >> 0xA) == 0x11) {
            }
            ((char*)name)[slashIndex] = 0x2F;
            if ((createResult >> 0x1F) + 1 == 0 && ((s32)((u32)(createResult & 0x3FC00) >> 0xA) != 0x11 || (createResult & 0x3FF) < 0xB4 || (createResult & 0x3FF) > 0xC7)) break;
        }
        isRoot = 0;
        name = &name[(name[slashIndex] != 0x2F ? 0 : 1) + slashIndex];
    }
}

s32 cfl::deleteMemoryFileOnDisk(cfl::MemoryFileAccessor* file)
{
    file->mResult = cCflResult_Success;
    file->mDetailResult = 0;
    return 0;
}

void cfl::packFloat24(u32* out, f32* values)
{
    s32 xBits = bits(*values);
    s32 xExponent = xBits & 0x7FFFFFFF;
    if (xExponent != 0) xExponent = (s32)((u32)(xBits << 1) >> 0x18) - 64;
    s32 xFloat24 = xExponent < 0 ? (s32)((u32)xBits >> 0x1F << 0x17) : (s32)((u32)(xBits << 9) >> 16 | xExponent << 16 | (u32)xBits >> 0x1F << 0x17);
    s32 yBits = bits(values[1]);
    s32 yExponent = yBits & 0x7FFFFFFF;
    if (yExponent != 0) yExponent = (s32)((u32)(yBits << 1) >> 0x18) - 64;
    s32 yFloat24 = yExponent < 0 ? (s32)((u32)yBits >> 0x1F << 0x17) : (s32)((u32)(yBits << 9) >> 16 | yExponent << 16 | (u32)yBits >> 0x1F << 0x17);
    s32 zBits = bits(values[2]);
    s32 zExponent = zBits & 0x7FFFFFFF;
    if (zExponent != 0) zExponent = (s32)((u32)(zBits << 1) >> 0x18) - 64;
    s32 zFloat24 = zExponent < 0 ? (s32)((u32)zBits >> 0x1F << 0x17) : (s32)((u32)(zBits << 9) >> 16 | zExponent << 16 | (u32)zBits >> 0x1F << 0x17);
    s32 wBits = bits(values[3]);
    s32 wExponent = wBits & 0x7FFFFFFF;
    if (wExponent != 0) wExponent = (s32)((u32)(wBits << 1) >> 0x18) - 64;
    *out = (wExponent < 0 ? (s32)((u32)wBits >> 0x1F << 0x17) : (s32)((u32)(wBits << 9) >> 16 | wExponent << 16 | (u32)wBits >> 0x1F << 0x17)) << 8 | (u32)zFloat24 >> 16;
    out[1] = zFloat24 << 16 | (u32)yFloat24 >> 8;
    out[2] = xFloat24 | yFloat24 << 0x18;
}

void cfl::openFileForHiddenMiis()
{
    cfl::FileAccessor* sCflDatabaseFile2 = sCflDatabaseFile;
    sCflDatabaseFile2->mIsWrite = true;
    sCflDatabaseFile2->mIsFlush = true;
    cfl::openFile(sCflDatabaseFile2, (s32)&cfl::onHiddenMiiFileOpened);
}

void cfl::registerHiddenMiis(cfl::HiddenDatabase* database)
{
    if (database->mRegisterNum == 0) {
        cfl::getManager()->mIsBusy = false;
        cfl::Manager* manager = cfl::getManager();
        CflResult result = manager->mResult;
        if (result == cCflResult_Success || result == cCflResult_Busy) {
            cfl::getManager()->mResult = cCflResult_Success;
            cfl::getManager()->mDetailResult = 0;
        }
        return;
    }
    s32 canRegister = 0;
    database->mCallback = (s32)&cfl::onHiddenMiisWritten;
    if (sCflDatabase && !cfl::isSuspended(1) && !cfl::isSuspended(0)) canRegister = 1;
    if (canRegister == 0) {
        cfl::recreateDatabase((s32)&cfl::openFileForHiddenMiis);
        return;
    }
    cfl::FileAccessor* sCflDatabaseFile2 = sCflDatabaseFile;
    sCflDatabaseFile2->mIsWrite = true;
    sCflDatabaseFile2->mIsFlush = true;
    cfl::openFile(sCflDatabaseFile2, (s32)&cfl::onHiddenMiiFileOpened);
}

void cfl::onHiddenMiiFileOpened(cfl::FileAccessor* file)
{
    if (cfl::getResult() == cCflResult_Success) {
        cfl::writeHiddenMiis(file);
        return;
    }
    cfl::getManager()->mResult = (CflResult)5;
}

void cfl::onRecentMiisWritten(cfl::FileAccessor* file)
{
    s32 saveEndCallback = sCflDatabase->mSaveEndCallback;
    file->mState = 0;
    file->mCallback = saveEndCallback;
    file->mPosition = 0;
    file->mBuffer = NULL;
    file->mBufferSize = 0;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepCloseFile;
    cfl::stepCloseFile(file);
}

void cfl::onResourceFileOpened(cfl::FileAccessor* file)
{
    if (cfl::getResult() != cCflResult_Success) {
        cfl::finalize();
        return;
    }
    cfl::ResourceInfo* resourceInfo = (cfl::ResourceInfo*)cfl::isInitialized();
    if (resourceInfo) resourceInfo = &cfl::getManager()->mResource;
    resourceInfo->mSize = 0;
    cfl::startFileAccess(file, &resourceInfo->mSize, (s32)&cfl::onResourceSizeRead);
}

s32 cfl::getStringLength(const char* string)
{
    s32 i;
    for (i = 0; string[i] != 0; i++) {
    }
    return i;
}
