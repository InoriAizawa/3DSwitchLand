#include "Library/Nn/RomFsDirectory.hpp"

#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Library/Nn/RomFsDirectoryInfo.hpp"
#include "Library/Nn/UnitHeap.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void nn::fs::RomFsDirectory::destroy()
{
    ((nn::fnd::UnitHeap*)&((sead::SafeString*)this)->cstr()[220])->free(this);
}

s32 nn::fs::RomFsDirectory::read(s32* outNum, nn::fs::DirectoryEntry* entries, s32 num)
{
    s32 work[22];
    s32 entryResult;
    s32 fileResult;
    s32 directoryResult;
    s32 i = 0;
    if (num > 0) {
        do {
            s32 nextDirectory = mNextDirectory;
            nn::fs::RomFsTables* romFsTables = &mArchive->mTables;
            nn::fs::DirectoryEntry* directoryEntry = &entries[i];
            if (nextDirectory == -1) {
                directoryResult = 0x4414;
            } else {
                directoryResult = romFsTables->mDirectories.getDirectoryEntry((s32*)((s32)work + 0x48), (nn::fs::RomFsDirectoryInfo*)((s32)work + 0x3C), directoryEntry, (s32*)((s32)work + 0x38), nextDirectory);
                if ((directoryResult & (s32)0x80000000) >= 0) {
                    field<u16>(directoryEntry, (field<s32>(work, 0x38) & ~1)) = 0;
                    mNextDirectory = field<s32>(work, 0x3C);
                    directoryResult = 0;
                }
            }
            if ((s32)((u32)(directoryResult & 0x3FC00) >> 0xA) == 0x11) {
                s32 v = directoryResult & 0x3FF;
                if (v >= 0x14 && v <= 0x1D) break;
            }
            i++;
            directoryEntry->mIsDirectory = true;
            directoryEntry->mHasShortName = false;
        } while (i < num);
    }
    if (i < num) {
        field<s32>(work, 0x54) = (s32)work + 8;
        field<s32>(work, 0x50) = (s32)work + 4;
        field<s32>(work, 0x4C) = (s32)work + 0x28;
        do {
            s32 nextFile = mNextFile;
            field<s32>(work, 0x48) = nextFile;
            nn::fs::DirectoryEntry* fileEntry = &entries[i];
            nn::fs::RomFsTables* romFsTables2 = &mArchive->mTables;
            if (nextFile == -1) {
                entryResult = 0x4414;
            } else {
                s32 nextFile2 = mNextFile;
                s32 entryOffset = romFsTables2->mFiles.mEntryOffset[0];
                entryResult = 0;
                s32 entryHigh = romFsTables2->mFiles.mEntryOffset[1] + entryResult + ((u32)(entryOffset + nextFile2) < (u32)nextFile2);
                field<s32>(work, 0x0) = entryHigh;
                s32 nameSize = entryResult;
                s32 readResult = romFsTables2->mFiles.mEntryStorage->read(entryHigh, entryOffset + nextFile2, entryHigh, (void*)((s32)work + 4), 32);
                if ((readResult & (s32)0x80000000) >= 0) {
                    if (fileEntry) {
                        nameSize = field<s32>(work, 0x20);
                        if (nameSize != 0) {
                            s32 v7 = field<s32>(work, 0x0);
                            readResult = romFsTables2->mFiles.mEntryStorage->read(v7, entryOffset + nextFile2 + 32, v7 + ((u32)(entryOffset + nextFile2 + 32) < (u32)32), fileEntry, nameSize);
                            if ((readResult & (s32)0x80000000) < 0) goto L62;
                        }
                    }
                    readResult = entryResult;
                }
            L62:;
                if ((readResult & (s32)0x80000000) >= 0) {
                    readResult = entryResult;
                    copy<5>((void*)((s32)work + 0x24), (void*)field<s32>(work, 0x54));
                }
                if ((readResult & (s32)0x80000000) < 0) {
                    entryResult = readResult;
                } else {
                    field<u16>(fileEntry, (nameSize & ~1)) = entryResult;
                    mNextFile = field<s32>(work, 0x24);
                }
            }
            if ((s32)((u32)(entryResult & 0x3FC00) >> 0xA) == 0x11) {
                s32 v9 = entryResult & 0x3FF;
                if (v9 >= 0x14 && v9 <= 0x1D) break;
            }
            nn::fs::RomFsArchiveBase* archive = mArchive;
            s32 filePosition = field<s32>(work, 0x48);
            s32 entryOffset2 = archive->mTables.mFiles.mEntryOffset[0];
            s32 fileHigh = archive->mTables.mFiles.mEntryOffset[1] + ((u32)(entryOffset2 + filePosition) < (u32)filePosition);
            fileResult = archive->mTables.mFiles.mEntryStorage->read(fileHigh, entryOffset2 + filePosition, fileHigh, work, 32);
            if ((fileResult & (s32)0x80000000) >= 0) fileResult = 0;
            if ((fileResult & (s32)0x80000000) >= 0) {
                field<s32>(work, 0x20) = field<s32>(work, 0x0);
                copy<5>((void*)((s32)work + 0x24), (void*)field<s32>(work, 0x50));
                fileResult = 0;
            }
            if ((fileResult & (s32)0x80000000) < 0 && (s32)((u32)(fileResult & 0x3FC00) >> 0xA) == 0x11 && (fileResult & 0x3FF) == 0x6F) {
                fileResult = archive->mTables.mDirectories.getDirectoryEntry((s32*)((s32)work + 32), (nn::fs::RomFsDirectoryInfo*)((s32)work + 0x14), NULL, NULL, filePosition);
                if ((fileResult & (s32)0x80000000) >= 0) {
                    fileResult = (s32)(s32)0xE0C04702;
                } else if ((s32)((u32)(fileResult & 0x3FC00) >> 0xA) == 0x11 && (fileResult & 0x3FF) == 0x6F) {
                    fileResult = (s32)(s32)0xC8804470;
                }
            }
            if ((fileResult & (s32)0x80000000) >= 0) {
                copy<4>((void*)((s32)work + 0x38), (void*)field<s32>(work, 0x4C));
                fileResult = 0;
            }
            if ((s32)((u32)fileResult >> 0x1F) != 0) return fileResult;
            s32 v13 = field<s32>(work, 0x44);
            i++;
            fileEntry->mSize[0] = field<s32>(work, 0x40);
            fileEntry->mSize[1] = v13;
            fileEntry->mIsDirectory = false;
            fileEntry->mHasShortName = false;
        } while (i < num);
    }
    *outNum = i;
    fileResult = 0;
    return fileResult;
}

void nn::fs::RomFsDirectory::close()
{

}
