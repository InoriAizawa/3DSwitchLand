#include "System/PhotoPath.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/JpegMpEntry.hpp"
#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoDirectoryReader.hpp"
#include "System/PhotoFileListEntryPath.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoListUpdater.hpp"
#include "System/PhotoNumberArray.hpp"
#include "Types.hpp"

extern s32 data_003B6530[];

s32 rp::makePhotoPath(const char16* outPath, s32 maxLength, s32 archiveType, PhotoInfo* photoInfo, bool isTwl)
{
    s32 rootLength = rp::makePhotoRootPath(outPath, maxLength, archiveType, isTwl);
    wcscpy(&outPath[rootLength], L"/");
    s32 directoryEnd = rootLength + photoInfo->copyDirectoryName(&outPath[rootLength + 1]) + 1;
    wcscpy(&outPath[directoryEnd], L"/");
    const char16* fileName = &outPath[directoryEnd + 1];
    s32 fileNameLength = photoInfo->copyFileName(fileName);
    ((char16*)fileName)[fileNameLength] = 0x2E;
    return photoInfo->copyExtension(&fileName[fileNameLength + 1]) + fileNameLength + directoryEnd + 2;
}

bool DcfNumber::setFileIndex(s32 index)
{
    s32 v;
    if (index <= 0x270E) {
        mFileIndex = index;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

s32 rp::makePhotoDirectoryPath(const char16* outPath, s32 maxLength, s32 archiveType, DcfNumber* number, bool isTwl)
{
    s32 v = rp::makePhotoRootPath(outPath, maxLength, archiveType, isTwl);
    wcscpy(&outPath[v], L"/");
    return swprintf(&outPath[v + 1], maxLength - (v + 1), L"%03d%ls", number->mDirectoryIndex + 0x64, field<s32>(!isTwl ? (void*)&sPhotoDirectorySuffix : (void*)&sPhotoDirectorySuffixTwl, 0x0)) + v + 1;
}

bool DcfNumber::setDirectoryIndex(s32 index)
{
    s32 v;
    if (index < 0x384) {
        mDirectoryIndex = index;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void DcfNumber::clear()
{
    mDirectoryIndex = 0;
    mFileIndex = 0;
}

s32 PhotoInfo::copyFileName(const char16* outName)
{
    s32 i = 0;
    do {
        s32 fileName = (s8)mFileName[i];
        if (fileName == 0) break;
        if ((u32)(fileName - 0x61) <= 0x19) fileName -= 32;
        const char16* p = &outName[i];
        i++;
        *((char16*)p) = (s8)fileName;
    } while (i < 8);
    ((char16*)outName)[i] = 0;
    return i;
}

void rp::copyPhotoListNameUpper(const char* out, s32 maxLength, const char16* name)
{
    s32 v5;
    s32 v6;
    al::getStringLength(name);
    s32 index = maxLength <= 0 ? 0 : maxLength & 1;
    for (s32 i = 0; i < index; i++) {
        s32 name2 = name[i];
        if ((u32)(name2 - 0x61) <= 0x19) name2 -= 32;
        ((char*)out)[i] = name2;
        if ((s8)name2 == 0) return;
    }
    if (index < maxLength) {
        do {
            const char16* p = &name[index];
            s32 p2 = *p;
            if ((u32)(p2 - 0x61) <= 0x19) p2 -= 32;
            ((char*)out)[index] = p2;
            if ((s8)p2 == 0) break;
            s32 p3 = p[1];
            if ((u32)(p3 - 0x61) <= 0x19) p3 -= 32;
            const char* p4 = &out[index];
            s32 v4 = (s8)p3;
            v5 = v4;
            v6 = 0;
            if (v5 != v6) {
                index += 2;
                v5 = index;
                v6 = maxLength;
            }
            ((char*)p4)[1] = v4;
        } while (v5 < v6);
    }
}

s32 PhotoInfo::copyExtension(const char16* outExtension)
{
    s32 i = 0;
    do {
        s32 extension = (s8)mExtension[i];
        if (extension == 0) break;
        if ((u32)(extension - 0x61) <= 0x19) extension -= 32;
        const char16* p = &outExtension[i];
        i++;
        *((char16*)p) = (s8)extension;
    } while (i < 4);
    ((char16*)outExtension)[i] = 0;
    return i;
}

s32 PhotoListUpdater::changeState(s32 state)
{
    pcall<void>(this, &sPhotoListExitFuncs[mState * 2]);
    mState = state;
    return pcall<s32>(this, &sPhotoListEnterFuncs[(u8)state * 2]);
}

// The next entry after index that is in this state (bits 0 to 2 of its last word but one); -1 if there is none.
s32 PhotoFileList::findNext(s32 state, s32 index)
{
    s32 i = index + 1;
    while (i >= 0 && mEntryNum > i) {
        if (((u8)lsl(1, state) & lsl(1, mEntries[i].mFlags & 7)) == 0) {
            i++;
            continue;
        }
        return i;
    }
    i = -1;
    return i;
}

void PhotoInfo::copyDirectoryName(const char16* outName, s32 maxLength, PhotoInfo* photoInfo)
{
    photoInfo->copyDirectoryName(outName);
}

s32 PhotoInfo::copyDirectoryName(const char16* outName)
{
    s32 i = 0;
    do {
        s32 directoryName = (s8)mDirectoryName[i];
        if (directoryName == 0) break;
        if ((u32)(directoryName - 0x61) <= 0x19) directoryName -= 32;
        const char16* p = &outName[i];
        i++;
        *((char16*)p) = (s8)directoryName;
    } while (i < 8);
    ((char16*)outName)[i] = 0;
    return i;
}

const char16* wcscpy(const char16* dst, const char16* src)
{
    char16 src2;
    const char16* p = dst;
    do {
        src2 = *src;
        src = &src[1];
        *((char16*)dst) = src2;
        dst = &dst[1];
    } while (src2 != 0);
    return p;
}

PhotoDirectoryReader* PhotoDirectoryReader::close()
{
    if (mAllocator) {
        if (mIsOpened) {
            nn::fs::closeDirectory((void*)mDirectory.mDirectory);
            mDirectory.mDirectory = 0;
            mIsOpened = false;
        }
        nn::fs::DirectoryEntry* entries = mEntries;
        if (entries) {
            PhotoAllocator* allocator = mAllocator;
            for (s32 v3 = 0; (u32)v3 < 64; v3 += 2) {
            }
            nn::fnd::IAllocator* allocator2 = allocator->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)entries);
            mEntries = NULL;
        }
        mMaxReadNum = 0;
        mAllocator = NULL;
    }
    nn::fs::closeDirectory((void*)mDirectory.mDirectory);
    mDirectory.mDirectory = 0;
    return this;
}

bool PhotoDirectoryReader::isDirectory()
{
    nn::fs::DirectoryEntry* directoryEntry;
    if (mIsOpened && mReadNum <= mMaxReadNum) {
        s32 entryIndex = mEntryIndex;
        if (entryIndex < mEntryNum) {
            directoryEntry = &mEntries[entryIndex];
            return !directoryEntry || !directoryEntry->mIsDirectory ? 0 : 1;
        }
    }
    directoryEntry = NULL;
    return !directoryEntry || !directoryEntry->mIsDirectory ? 0 : 1;
}

void PhotoInfo::setFileName(const char* name)
{
    rp::copyPhotoNameUpper(&mFileName[0], 8, name);
}

const char16* PhotoDirectoryReader::getEntryName()
{
    if (mIsOpened && mReadNum <= mMaxReadNum) {
        s32 entryIndex = mEntryIndex;
        if (entryIndex < mEntryNum) return &mEntries[entryIndex].mName[0];
    }
    return NULL;
}

bool PhotoDirectoryReader::isFile()
{
    nn::fs::DirectoryEntry* directoryEntry;
    if (mIsOpened && mReadNum <= mMaxReadNum) {
        s32 entryIndex = mEntryIndex;
        if (entryIndex < mEntryNum) {
            directoryEntry = &mEntries[entryIndex];
            goto L10;
        }
    }
    directoryEntry = NULL;
L10:;
    if (!directoryEntry || directoryEntry->mIsDirectory) return false;
    return true;
}

bool PhotoDirectoryReader::readNext()
{
    s32 readNum;
    s32 isOpened = mIsOpened;
    s32 v = isOpened;
    s32 v2 = 0;
    if (v != v2) {
        isOpened = mReadNum;
        v = isOpened;
        v2 = mMaxReadNum;
    }
    if (v < v2) {
        mReadNum = isOpened + 1;
        s32 entryIndex = mEntryIndex + 1;
        mEntryIndex = entryIndex;
        if (entryIndex >= mEntryNum) {
            mEntryIndex = 0;
            s32 readResult = nn::fs::readDirectory(&readNum, (void*)mDirectory.mDirectory, mEntries, 64);
            if ((readResult & (s32)0x80000000) < 0) {
                nn::fs::closeDirectory((void*)mDirectory.mDirectory);
                mDirectory.mDirectory = 0;
                mIsOpened = false;
                if (mArchiveType != 0) return false;
                rp::handlePhotoResult(readResult);
                return false;
            }
            mEntryNum = readNum;
        }
        if (mEntryIndex < mEntryNum) return true;
    }
    return false;
}

s32 rp::makePhotoRootPath(const char16* outPath, s32 maxLength, s32 archiveType, bool isTwl)
{
    s32 v6;
    const char16* directoryPath = outPath;
    s32 archiveLength = 0;
    if (archiveType != 0) {
        if (archiveType != 1) {
            *((char16*)directoryPath) = 0;
            goto L50;
        }
        if (!sIsPhotoSdmcRootPathMade) {
            wcscpy(&sPhotoSdmcRootPath[0], sPhotoSdmcArchiveName16);
            wcscat(&sPhotoSdmcRootPath[0], L":/");
            sIsPhotoSdmcRootPathMade = true;
        }
        wcscpy(directoryPath, &sPhotoSdmcRootPath[0]);
        directoryPath = &directoryPath[rp::getPhotoSdmcRootLength()];
        v6 = rp::getPhotoSdmcRootLength();
    } else {
        if (!isTwl) {
            if (!sIsPhotoInternalRootPathMade) {
                wcscpy(&sPhotoInternalRootPath[0], sPhotoInternalArchiveName);
                wcscat(&sPhotoInternalRootPath[0], L":/");
                sIsPhotoInternalRootPathMade = true;
            }
            wcscpy(directoryPath, &sPhotoInternalRootPath[0]);
            directoryPath = &directoryPath[rp::getPhotoInternalRootLength()];
            archiveLength = rp::getPhotoInternalRootLength();
            goto L50;
        }
        if (!sIsPhotoTwlRootPathMade) {
            wcscpy(&sPhotoTwlRootPath[0], sPhotoTwlArchiveName16);
            wcscat(&sPhotoTwlRootPath[0], L":/");
            sIsPhotoTwlRootPathMade = true;
        }
        wcscpy(directoryPath, &sPhotoTwlRootPath[0]);
        directoryPath = &directoryPath[rp::getPhotoTwlRootLength()];
        v6 = rp::getPhotoTwlRootLength();
    }
    archiveLength = v6;
L50:;
    wcscpy(directoryPath, sPhotoDirectoryPaths[archiveType]);
    return data_003B6530[archiveType] + archiveLength;
}

void PhotoInfo::setParam(s32 index, s32 param)
{
    u32 usedAndFlags = mUsedAndFlags;
    mUsedAndFlags = usedAndFlags & ~0x1E00 | 0x1E00 & (u8)((usedAndFlags & 0x1E00) >> 9 | lsl(1, index)) << 9;
    mParams[index] = param;
}

void PhotoInfo::setType(s32 type)
{
    mCategoryAndType = 0x1E00000 & type << 0x15 | mCategoryAndType & ~0x1E00000;
}

// mCategoryAndType has the category in bits 5 to 12 and the type in 21 to 24.
void PhotoInfo::setCategory(s32 category)
{
    mCategoryAndType = mCategoryAndType & (s32)0xFFE0001F | category << 5;
}

void func_0021CBC4(PhotoInfo* a0, s32 a1)
{
    a0->mCategoryAndType = a1 & 0x1F | a0->mCategoryAndType & ~0x1F;
}

// mUsedAndFlags has whether the entry is in use in bit 0, the flags in 1 to 8 and which parameters are set in 9 to 12.
void PhotoInfo::setFlags(s32 flags)
{
    mUsedAndFlags = mUsedAndFlags & ~0x1FE | flags << 1;
}
