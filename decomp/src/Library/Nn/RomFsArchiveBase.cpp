#include "Library/Nn/RomFsArchiveBase.hpp"

#include "Library/Nn/FsFileAccess.hpp"
#include "Library/Nn/FsPathType.hpp"
#include "Library/Nn/HeapBase.hpp"
#include "Library/Nn/RomFsDirectory.hpp"
#include "Library/Nn/RomFsDirectoryInfo.hpp"
#include "Library/Nn/RomFsFile.hpp"
#include "Library/Nn/ServerFile.hpp"
#include "Library/Nn/SndVoiceImpl.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "System/PhotoFileUtil.hpp"
#include "Types.hpp"

extern u8 data_003D7D04[];
extern u8 data_003D7D38[];

s32 nn::fs::RomFsArchiveBase::createFile(nn::fs::Path* path, s32 sizeLow, s32 sizeHigh)
{
    return (s32)(s32)0xE0C046F8;
}

s32 nn::fs::RomFsArchiveBase::deleteFile(nn::fs::Path* path)
{
    return (s32)(s32)0xE0C046F8;
}

s32 nn::fs::RomFsArchiveBase::openDirectory(nn::fs::RomFsDirectory** outDirectory, nn::fs::Path* path)
{
    nn::fs::RomFsDirectoryInfo directoryInfo;
    s32 position;
    nn::fs::RomFsEntryKey key;
    nn::fs::RomFsDirectoryInfo parentInfo;
    nn::fs::RomFsEntryKey parentKey;
    s32 firstDirectory;
    s32 firstFile;
    s32 result;
    void* pathString = path->mType == cFsPathType_Char16 ? path->mData : NULL;
    directoryInfo.mNext = 1;
    directoryInfo.mFirstDirectory = (s32)pathString;
    s32 findResult = mTables.findPath(&parentKey, &parentInfo, &key, directoryInfo.mNext, (const char16*)directoryInfo.mFirstDirectory);
    if ((findResult & (s32)0x80000000) >= 0) {
        firstDirectory = -1;
        firstFile = firstDirectory;
        findResult = mTables.getDirectory(&position, &directoryInfo, &key);
        if ((findResult & (s32)0x80000000) >= 0) {
            firstDirectory = directoryInfo.mFirstDirectory;
            firstFile = directoryInfo.mFirstFile;
            result = 0;
            goto L1F;
        }
    }
    result = findResult;
L1F:;
    if ((s32)((u32)result >> 0x1F) != 0) return result;
    void* newDirectory = mDirectoryHeap.alloc();
    if (newDirectory) {
        field<s32>(newDirectory, 0x0) = (s32)data_003D7D38;
        field<s32>(newDirectory, 0x4) = (s32)this;
        field<s32>(newDirectory, 0x8) = firstDirectory;
        field<s32>(newDirectory, 0xC) = firstFile;
    }
    *outDirectory = (nn::fs::RomFsDirectory*)newDirectory;
    return (s32)(!newDirectory ? (void*)(s32)0xD8604659 : NULL);
}

s32 nn::fs::RomFsArchiveBase::createDirectory(nn::fs::Path* path)
{
    return (s32)(s32)0xE0C046F8;
}

s32 nn::fs::RomFsArchiveBase::deleteDirectory(nn::fs::Path* path)
{
    return (s32)(s32)0xE0C046F8;
}

s32 nn::fs::RomFsArchiveBase::openFile(nn::fs::RomFsFile** outFile, nn::fs::Path* path, s32 openMode)
{
    s32 work[23];
    s32 result;
    void* pathString = path->mType == cFsPathType_Char16 ? path->mData : NULL;
    field<s32>(work, 0x0) = 0;
    field<s32>(work, 0x4) = (s32)pathString;
    s32 findResult = mTables.findPath((nn::fs::RomFsEntryKey*)((s32)work + 64), (nn::fs::RomFsDirectoryInfo*)((s32)work + 0x34), (nn::fs::RomFsEntryKey*)((s32)work + 0x28), field<s32>(work, 0x0), (const char16*)field<s32>(work, 0x4));
    if ((findResult & (s32)0x80000000) >= 0) {
        findResult = mTables.mFiles.findFileEntry((s32*)((s32)work + 16), (nn::fs::RomFsFileInfo*)((s32)work + 0x14), (nn::fs::RomFsEntryKey*)((s32)work + 0x28));
        if ((findResult & (s32)0x80000000) < 0 && (s32)((u32)(findResult & 0x3FC00) >> 0xA) == 0x11 && (findResult & 0x3FF) == 0x6F) {
            findResult = mTables.mDirectories.findDirectoryEntry((s32*)((s32)work + 0xC), (nn::fs::RomFsDirectoryInfo*)work, (nn::fs::RomFsEntryKey*)((s32)work + 0x28));
            if ((findResult & (s32)0x80000000) >= 0) {
                findResult = (s32)(s32)0xE0C04702;
            } else if ((s32)((u32)(findResult & 0x3FC00) >> 0xA) == 0x11 && (findResult & 0x3FF) == 0x6F) {
                findResult = (s32)(s32)0xC8804470;
            }
        }
        if ((findResult & (s32)0x80000000) >= 0) {
            copy<4>((void*)((s32)work + 0x4C), (void*)((s32)work + 0x18));
            result = 0;
            goto L3A;
        }
    }
    result = findResult;
L3A:;
    if ((s32)((u32)result >> 0x1F) != 0) return result;
    void* newFile = mFileHeap.alloc();
    if (newFile) {
        s32 bodyOffset = mBodyOffset;
        s32 bodyStart = field<s32>(work, 0x4C) + bodyOffset;
        field<s32>(newFile, 0xC) = bodyOffset + (field<s32>(work, 0x54) + field<s32>(work, 0x4C));
        field<s32>(newFile, 0x8) = bodyStart;
        field<s32>(newFile, 0x0) = (s32)data_003D7D04;
        field<s32>(newFile, 0x4) = (s32)this;
    }
    *outFile = (nn::fs::RomFsFile*)newFile;
    return (s32)(!newFile ? (void*)(s32)0xD8604659 : NULL);
}

nn::fs::RomFsArchiveBase::~RomFsArchiveBase()
{
    nn::fs::ServerFile* storage = mStorage;
    if (storage) storage->destroy();
    field<s32>(this, 0xDC) = (s32)data_003D7EBC;
    if (mDirectoryHeap.mFreeUnits) mDirectoryHeap.mFreeUnits = NULL;
    (((nn::fnd::HeapBase*)(nn::fnd::HeapBase*)&mDirectoryHeap))->~HeapBase();
    field<s32>(this, 0xA0) = (s32)data_003D7EBC;
    if (mFileHeap.mFreeUnits) mFileHeap.mFreeUnits = NULL;
    (((nn::fnd::HeapBase*)(nn::fnd::HeapBase*)&mFileHeap))->~HeapBase();
}

s32 nn::fs::RomFsPathParser::initialize(const char16* path)
{
    if (*path != 0x2F) return (s32)(s32)0xE0E046C9;
    while (path[1] == 0x2F) {
        path = &path[1];
    }
    mNameStart = path;
    mNameEnd = path;
    const char16* nameStart = &path[1];
    mNext = nameStart;
    while (*nameStart == 0x2F) {
        nameStart = &nameStart[1];
        mNext = nameStart;
    }
    return 0;
}

void nn::fs::RomFsPathParser::clear()
{
    mNameStart = NULL;
    mNameEnd = NULL;
    mNext = NULL;
    mIsFinished = false;
}

s32 nn::fs::RomFsTables::getParentDirectory(s32* outPosition, nn::fs::RomFsEntryKey* outKey, nn::fs::RomFsDirectoryInfo* outInfo, s32 parent, s32 nameLength, const char16* name, const char16* path)
{
    nn::fs::RomFsDirectoryInfo romFsDirectoryInfo;
    s32 parentPosition;
    s32 args[] = { parent, nameLength, (s32)name, (s32)path };
    const char16* pathString = (const char16*)field<s32>(args, 0xC);
    s32 result = ((nn::fs::RomFsTable*)this)->getDirectoryEntry(&parentPosition, &romFsDirectoryInfo, NULL, NULL, field<s32>(args, 0x0));
    if ((result & (s32)0x80000000) >= 0) {
        outKey->mParent = parentPosition;
        result = nn::fs::getParentDirectoryName(&outKey->mName, (nn::fs::RomFsEntryName*)((s32)args + 4), pathString);
        if ((result & (s32)0x80000000) >= 0) {
            result = getDirectory(outPosition, outInfo, outKey);
            if ((result & (s32)0x80000000) >= 0) result = 0;
        }
    }
    return result;
}

s32 nn::fs::RomFsPathParser::getNextDirectoryName(nn::fs::RomFsEntryName* out)
{
    out->mLength = (s32)((u8*)mNameEnd + -(s32)mNameStart) >> 1;
    out->mName = mNameStart;
    const char16* next = mNext;
    s32 i = 0;
    mNameStart = next;
    for (;;) {
        char16 character = next[i];
        s32 isSlash = character != 0x2F ? 0 : 1;
        if (isSlash != 0) break;
        if (character != 0) {
            i++;
            continue;
        }
        const char16* end = &next[i];
        mIsFinished = true;
        mNext = end;
        mNameEnd = end;
        return 0;
    }
    if ((u32)i >= 0x100) return (s32)(s32)0xE0E046C8;
    const char16* nameEnd = &next[i];
    mNameEnd = nameEnd;
    const char16* nextName = &nameEnd[1];
    mNext = nextName;
    while (*nextName == 0x2F) {
        nextName = &nextName[1];
        mNext = nextName;
    }
    if (*nextName != 0) return 0;
    mIsFinished = true;
    return 0;
}

// The name of the directory that a directory is in, by going back in the path; "." and ".." count.
s32 nn::fs::getParentDirectoryName(nn::fs::RomFsEntryName* out, nn::fs::RomFsEntryName* name, const char16* path)
{
    char16 previousCharacter;
    s32 nameLength = name->mLength;
    const char16* nameStart = name->mName;
    s32 upNum = 1;
    const char16* nameLast = &nameStart[nameLength - 1];
    if (nameLength == 2 && *nameStart == 0x2E && nameStart[1] == 0x2E) upNum = 2;
    if (nameStart > path) {
        const char16* character = &nameStart[-1];
        s32 charNum = 0;
        if (character >= path) {
            for (;;) {
                if (*character == 0x2F) {
                    if (charNum != 1) {
                        if (charNum == 2 && character[1] == 0x2E && character[2] == 0x2E) upNum += 2;
                    } else if (character[1] == 0x2E) {
                        upNum++;
                    }
                    if (upNum == 0) break;
                    do {
                        previousCharacter = character[-1];
                        character = &character[-1];
                    } while (previousCharacter == 0x2F);
                    nameLast = character;
                    charNum = 0;
                    upNum--;
                }
                character = &character[-1];
                charNum++;
                if (character < path) goto L30;
            }
            nameStart = &character[1];
            goto L35;
        }
    L30:;
        if (upNum != 0) return (s32)(s32)0xE0E046C9;
    L35:;
        if (character == path) nameStart = &path[1];
    }
    if (nameLast <= path) {
        out->mLength = 0;
        out->mName = path;
    } else {
        out->mName = nameStart;
        out->mLength = ((s32)((u8*)nameLast + -(s32)nameStart) >> 1) + 1;
    }
    return 0;
}

s32 nn::fs::RomFsSubStorage::read(s32 unused, s32 positionLow, s32 positionHigh, void* buffer, s32 size)
{
    s32 b10;
    s32 result;
    u8* memory = mMemory;
    if (!memory) {
        nn::fs::ServerFile* storage = mStorage;
        if (storage) {
            result = storage->read(&b10, positionLow + mOffset, 0, buffer, size);
            if ((s32)((u32)result >> 0x1F) != 0) return result;
        }
    } else {
        memcpy(buffer, &memory[positionLow], size);
    }
    result = 0;
    return result;
}

s32 nn::fs::RomFsTable::getDirectoryEntry(s32* outParent, nn::fs::RomFsDirectoryInfo* outInfo, void* nameBuffer, s32* outNameSize, s32 position)
{
    s32 entry[6];
    s32 result;
    s32 entryOffset = mEntryOffset[0];
    s32 entryOffset2 = mEntryOffset[1];
    s32 positionHigh = entryOffset2 + ((u32)(entryOffset + position) < (u32)position);
    s32 readResult = mEntryStorage->read(entryOffset2, entryOffset + position, positionHigh, entry, 0x18);
    if ((readResult & (s32)0x80000000) >= 0) {
        if (nameBuffer && outNameSize) {
            *outNameSize = field<s32>(entry, 0x14);
            if (field<s32>(entry, 0x14) != 0) {
                s32 nameHigh = positionHigh + ((u32)(entryOffset + position + 0x18) < (u32)0x18);
                readResult = mEntryStorage->read(nameHigh, entryOffset + position + 0x18, nameHigh, nameBuffer, field<s32>(entry, 0x14));
                if ((readResult & (s32)0x80000000) < 0) goto L28;
            }
        }
        result = 0;
        goto L2B;
    }
L28:;
    result = readResult;
L2B:;
    s32 finalResult = result;
    if ((result & (s32)0x80000000) >= 0) {
        *outParent = field<s32>(entry, 0x0);
        finalResult = 0;
        copy<3>(outInfo, (void*)((s32)entry + 4));
    }
    return finalResult;
}

s32 nn::fs::RomFsTable::findDirectoryEntry(s32* outPosition, nn::fs::RomFsDirectoryInfo* outInfo, nn::fs::RomFsEntryKey* key)
{
    s32 work[72];
    s32 length = key->mName.mLength;
    const char16* name = key->mName.mName;
    s32 hash = 0x75BCD15 ^ key->mParent;
    s32 nameSize = (s32)&name[length] - (s32)name;
    if (nameSize >> 1 > 0) {
        const char16* character = &name[-1];
        if (nameSize << 0x1E < 0) {
            char16 oddCharacter = character[1];
            character = &character[1];
            hash = oddCharacter ^ ror(hash, 5);
        }
        char16 evenCharacter = character[1];
        s32 pairNum = nameSize >> 2;
        if (pairNum != 0) {
            do {
                char16 nextCharacter = character[2];
                character = &character[2];
                s32 halfHash = evenCharacter ^ ror(hash, 5);
                evenCharacter = character[1];
                pairNum--;
                hash = nextCharacter ^ ror(halfHash, 5);
            } while (pairNum != 0);
        }
    }
    field<s32>(work, 0x11C) = 0;
    s32 bucketOffset = mBucketOffset[0];
    s32 bucketPosition = (u32)hash % mBucketNum << 2;
    s32 bucketHigh = mBucketOffset[1] + ((u32)(bucketOffset + bucketPosition) < (u32)bucketPosition);
    s32 result = mBucketStorage->read(bucketHigh, bucketOffset + bucketPosition, bucketHigh, (void*)((s32)work + 0x100), 4);
    if ((result & (s32)0x80000000) >= 0) {
        s32 position = field<s32>(work, 0x100);
        if (position != -1) {
            for (;;) {
                s32 entryOffset = mEntryOffset[0];
                s32 entryOffset2 = mEntryOffset[1];
                s32 entryNameSize = 0;
                s32 entryHigh = entryOffset2 + ((u32)(entryOffset + position) < (u32)position);
                s32 entryLow = entryOffset + position;
                result = mEntryStorage->read(entryOffset2, entryLow, entryHigh, (void*)((s32)work + 0x104), 0x18);
                s32 isFailed = (u32)result >> 0x1F;
                if (isFailed == 0) {
                    entryNameSize = field<s32>(work, 0x118);
                    if (entryNameSize != 0) {
                        result = mEntryStorage->read(isFailed, entryLow + 0x18, entryHigh + ((u32)(entryLow + 0x18) < (u32)0x18), work, entryNameSize);
                        if ((s32)((u32)result >> 0x1F) != 0) goto L55;
                    }
                    result = 0;
                }
            L55:;
                if ((s32)((u32)result >> 0x1F) != 0) goto L6A;
                if (key->mParent == field<s32>(work, 0x104) && length << 1 == entryNameSize) {
                    s32 difference = wcsncmp(name, (const char16*)work, length & 0x7FFFFFFF);
                    s32 isSameName = 1 >= (u32)difference ? 1 - difference : 0;
                    if (isSameName != 0) break;
                }
                position = field<s32>(work, 0x114);
                if (position == -1) goto L69;
            }
            result = 0;
            field<s32>(work, 0x11C) = position;
            goto L6A;
        }
    L69:;
        result = (s32)(s32)0xC880446F;
    }
L6A:;
    if ((result & (s32)0x80000000) >= 0) {
        *outPosition = field<s32>(work, 0x11C);
        copy<3>(outInfo, (void*)((s32)work + 0x108));
        result = 0;
    }
    return result;
}

s32 nn::fs::RomFsTable::findFileEntry(s32* outPosition, nn::fs::RomFsFileInfo* outInfo, nn::fs::RomFsEntryKey* key)
{
    s32 entryName[64];
    s32 bucket[1];
    s32 entry[9];
    s32 length = key->mName.mLength;
    const char16* name = key->mName.mName;
    s32 hash = 0x75BCD15 ^ key->mParent;
    s32 nameSize = (s32)&name[length] - (s32)name;
    if (nameSize >> 1 > 0) {
        const char16* character = &name[-1];
        if (nameSize << 0x1E < 0) {
            char16 oddCharacter = character[1];
            character = &character[1];
            hash = oddCharacter ^ ror(hash, 5);
        }
        char16 evenCharacter = character[1];
        s32 pairNum = nameSize >> 2;
        if (pairNum != 0) {
            do {
                char16 nextCharacter = character[2];
                character = &character[2];
                s32 halfHash = evenCharacter ^ ror(hash, 5);
                evenCharacter = character[1];
                pairNum--;
                hash = nextCharacter ^ ror(halfHash, 5);
            } while (pairNum != 0);
        }
    }
    field<s32>(entry, 0x20) = 0;
    s32 bucketOffset = mBucketOffset[0];
    s32 bucketPosition = (u32)hash % mBucketNum << 2;
    s32 bucketHigh = mBucketOffset[1] + ((u32)(bucketOffset + bucketPosition) < (u32)bucketPosition);
    s32 result = mBucketStorage->read(bucketHigh, bucketOffset + bucketPosition, bucketHigh, bucket, 4);
    if ((result & (s32)0x80000000) >= 0) {
        s32 position = field<s32>(bucket, 0x0);
        if (position != -1) {
            for (;;) {
                s32 entryOffset = mEntryOffset[0];
                s32 entryOffset2 = mEntryOffset[1];
                s32 entryNameSize = 0;
                s32 entryHigh = entryOffset2 + ((u32)(entryOffset + position) < (u32)position);
                s32 entryLow = entryOffset + position;
                result = mEntryStorage->read(entryOffset2, entryLow, entryHigh, entry, 32);
                s32 isFailed = (u32)result >> 0x1F;
                if (isFailed == 0) {
                    entryNameSize = field<s32>(entry, 0x1C);
                    if (entryNameSize != 0) {
                        result = mEntryStorage->read(isFailed, entryLow + 32, entryHigh + ((u32)(entryLow + 32) < (u32)32), entryName, entryNameSize);
                        if ((s32)((u32)result >> 0x1F) != 0) goto L55;
                    }
                    result = 0;
                }
            L55:;
                if ((s32)((u32)result >> 0x1F) != 0) goto L6A;
                if (key->mParent == field<s32>(entry, 0x0) && length << 1 == entryNameSize) {
                    s32 difference = wcsncmp(name, (const char16*)entryName, length & 0x7FFFFFFF);
                    s32 isSameName = 1 >= (u32)difference ? 1 - difference : 0;
                    if (isSameName != 0) break;
                }
                position = field<s32>(entry, 0x18);
                if (position == -1) goto L69;
            }
            result = 0;
            field<s32>(entry, 0x20) = position;
            goto L6A;
        }
    L69:;
        result = (s32)(s32)0xC880446F;
    }
L6A:;
    if ((result & (s32)0x80000000) >= 0) {
        *outPosition = field<s32>(entry, 0x20);
        result = 0;
        copy<5>(outInfo, (void*)((s32)entry + 4));
    }
    return result;
}

s32 nn::fs::RomFsTables::getDirectory(s32* outPosition, nn::fs::RomFsDirectoryInfo* outInfo, nn::fs::RomFsEntryKey* key)
{
    nn::fs::RomFsFileInfo romFsFileInfo;
    s32 b10;
    s32 result = ((nn::fs::RomFsTable*)this)->findDirectoryEntry(outPosition, outInfo, key);
    if ((result & (s32)0x80000000) < 0 && (s32)((u32)(result & 0x3FC00) >> 0xA) == 0x11 && (result & 0x3FF) == 0x6F) {
        result = mFiles.findFileEntry(&b10, &romFsFileInfo, key);
        if ((result & (s32)0x80000000) >= 0) return (s32)(s32)0xE0C04702;
        if ((s32)((u32)(result & 0x3FC00) >> 0xA) == 0x11 && (result & 0x3FF) == 0x6F) result = (s32)(s32)0xC8804471;
    }
    return result;
}

// Follows a path from the root down and says which directory and which name are at its end.
s32 nn::fs::RomFsTables::findPath(nn::fs::RomFsEntryKey* outParentKey, nn::fs::RomFsDirectoryInfo* outParentInfo, nn::fs::RomFsEntryKey* outKey, bool isDirectory, const char16* path)
{
    s32 work[21];
    ((nn::fs::RomFsPathParser*)((s32)work + 0x44))->clear();
    s32 result = ((nn::fs::RomFsPathParser*)((s32)work + 0x44))->initialize(path);
    if ((result & (s32)0x80000000) >= 0) {
        s32 parentPosition = 0;
        field<s32>(work, 0x40) = 0;
        field<s32>(work, 0x34) = 0;
        result = ((nn::fs::RomFsPathParser*)((s32)work + 0x44))->getNextDirectoryName((nn::fs::RomFsEntryName*)((s32)work + 0x38));
        if ((result & (s32)0x80000000) >= 0) {
            result = getDirectory((s32*)((s32)work + 64), (nn::fs::RomFsDirectoryInfo*)((s32)work + 0x28), (nn::fs::RomFsEntryKey*)((s32)work + 0x34));
            if ((result & (s32)0x80000000) >= 0) {
                field<s32>(work, 0x24) = field<s32>(work, 0x40);
                while (field<s8>(work, 0x50) == 0) {
                    copy<3>((void*)((s32)work + 0x18), (void*)((s32)work + 0x34));
                    result = ((nn::fs::RomFsPathParser*)((s32)work + 0x44))->getNextDirectoryName((nn::fs::RomFsEntryName*)((s32)work + 0x38));
                    if ((s32)((u32)result >> 0x1F) != 0) goto L7E;
                    s32 isCurrentDirectory = field<s32>(work, 0x38) == 1 && field<u16>(field<s32>(work, 0x3C), 0x0) == 0x2E ? 1 : 0;
                    if (isCurrentDirectory != 0) {
                        copy<3>((void*)((s32)work + 0x34), (void*)((s32)work + 0x18));
                    } else {
                        s32 isParentDirectory = field<s32>(work, 0x38) == 2 && field<u16>(field<s32>(work, 0x3C), 0x0) == 0x2E && field<u16>(field<s32>(work, 0x3C), 0x2) == 0x2E ? 1 : 0;
                        s32 currentPosition = field<s32>(work, 0x24);
                        if (isParentDirectory == 0) {
                            field<s32>(work, 0x34) = currentPosition;
                            result = getDirectory((s32*)((s32)work + 64), (nn::fs::RomFsDirectoryInfo*)((s32)work + 0x28), (nn::fs::RomFsEntryKey*)((s32)work + 0x34));
                            if ((s32)((u32)result >> 0x1F) != 0) goto L7E;
                            field<s32>(work, 0x24) = field<s32>(work, 0x40);
                        } else {
                            if (currentPosition == 0) {
                                result = (s32)(s32)0xE0C04702;
                                goto L7E;
                            }
                            s32 v7 = field<s32>(work, 0x34);
                            copy<2>((void*)((s32)work + 16), (void*)((s32)work + 0x38));
                            result = ((nn::fs::RomFsTable*)this)->getDirectoryEntry((s32*)((s32)work + 0xC), (nn::fs::RomFsDirectoryInfo*)work, NULL, NULL, v7);
                            if ((result & (s32)0x80000000) >= 0) {
                                field<s32>(work, 0x34) = field<s32>(work, 0xC);
                                result = nn::fs::getParentDirectoryName((nn::fs::RomFsEntryName*)((s32)work + 0x38), (nn::fs::RomFsEntryName*)((s32)work + 16), path);
                                if ((result & (s32)0x80000000) >= 0) {
                                    result = getDirectory((s32*)((s32)work + 0x24), (nn::fs::RomFsDirectoryInfo*)((s32)work + 0x28), (nn::fs::RomFsEntryKey*)((s32)work + 0x34));
                                    if ((result & (s32)0x80000000) >= 0) result = 0;
                                }
                            }
                            if ((s32)((u32)result >> 0x1F) != 0) goto L7E;
                        }
                    }
                }
                parentPosition = field<s32>(work, 0x24);
                copy<3>(outParentKey, (void*)((s32)work + 0x34));
                copy<3>(outParentInfo, (void*)((s32)work + 0x28));
                result = 0;
            }
        }
    L7E:;
        if ((result & (s32)0x80000000) >= 0) {
            if (!isDirectory) {
                bool endsWithSlash = ((nn::fs::RomFsPathParser*)((s32)work + 0x44))->isDirectoryPath();
                if (!endsWithSlash) {
                    outKey->mParent = parentPosition;
                    result = ((nn::fs::RomFsPathParser*)((s32)work + 0x44))->getAsFileName(&outKey->mName);
                    if ((result & (s32)0x80000000) < 0) return result;
                    return 0;
                }
            } else {
                result = ((nn::fs::RomFsPathParser*)((s32)work + 0x44))->getAsDirectoryName((nn::fs::RomFsEntryName*)((s32)work + 0x3C));
                if ((result & (s32)0x80000000) < 0) return result;
                if (field<s32>(work, 0x3C) == 1 && field<u16>(field<s32>(work, 0x40), 0x0) == 0x2E) {
                    *outKey = *outParentKey;
                    if (outKey->mParent == 0) return 0;
                    field<s32>(work, 0x4) = (s32)path;
                    s32 v15 = outKey->mName.mLength;
                    field<s32>(work, 0x0) = (s32)outKey->mName.mName;
                    result = getParentDirectory((s32*)((s32)work + 0x38), outParentKey, outParentInfo, outKey->mParent, v15, (const char16*)field<s32>(work, 0x0), (const char16*)field<s32>(work, 0x4));
                    if ((result & (s32)0x80000000) < 0) return result;
                    return 0;
                }
                if (field<s32>(work, 0x3C) != 2 || field<u16>(field<s32>(work, 0x40), 0x0) != 0x2E || field<u16>(field<s32>(work, 0x40), 0x2) != 0x2E) {
                    s32 v11 = field<s32>(work, 0x3C);
                    s32 v12 = field<s32>(work, 0x40);
                    outKey->mName.mLength = v11;
                    outKey->mName.mName = (const char16*)v12;
                    if (v11 == 0) parentPosition = 0;
                    outKey->mParent = parentPosition;
                    return 0;
                }
                if (parentPosition != 0) {
                    field<s32>(work, 0x4) = (s32)path;
                    s32 v13 = outParentKey->mName.mLength;
                    field<s32>(work, 0x0) = (s32)outParentKey->mName.mName;
                    result = getParentDirectory((s32*)((s32)work + 0x38), outKey, (nn::fs::RomFsDirectoryInfo*)((s32)work + 0x2C), outParentKey->mParent, v13, (const char16*)field<s32>(work, 0x0), (const char16*)field<s32>(work, 0x4));
                    if ((result & (s32)0x80000000) < 0) return result;
                    s32 parent = outKey->mParent;
                    if (parent == 0) return 0;
                    field<s32>(work, 0x4) = (s32)path;
                    s32 v14 = outKey->mName.mLength;
                    field<s32>(work, 0x0) = (s32)outKey->mName.mName;
                    result = getParentDirectory((s32*)((s32)work + 0x38), outParentKey, outParentInfo, parent, v14, (const char16*)field<s32>(work, 0x0), (const char16*)field<s32>(work, 0x4));
                    if ((result & (s32)0x80000000) < 0) return result;
                    return 0;
                }
            }
            result = (s32)(s32)0xE0C04702;
            return result;
        }
    }
    return result;
}

s32 nn::fs::RomFsPathParser::getAsFileName(nn::fs::RomFsEntryName* out)
{
    s32 nameLength = (s32)((u8*)mNameEnd + -(s32)mNameStart) >> 1;
    if ((u32)nameLength > 0x100) return (s32)(s32)0xE0E046C7;
    out->mLength = nameLength;
    out->mName = mNameStart;
    return 0;
}

bool nn::fs::RomFsPathParser::isDirectoryPath()
{
    const char16* next = mNext;
    char16 next2 = *next;
    if ((next2 != 0 || next[-1] != 0x2F) && (next2 != 0x2E || next[1] != 0) && (next2 != 0x2E || next[1] != 0x2E || next[2] != 0)) return false;
    return true;
}

s32 nn::fs::RomFsPathParser::getAsDirectoryName(nn::fs::RomFsEntryName* out)
{
    s32 nameLength = (s32)((u8*)mNameEnd + -(s32)mNameStart) >> 1;
    if ((u32)nameLength > 0x100) return (s32)(s32)0xE0E046C8;
    out->mLength = nameLength;
    out->mName = mNameStart;
    return 0;
}

s32 nn::snd::Voice::getPlayPosition()
{
    return mImpl->mPlayPosition;
}
