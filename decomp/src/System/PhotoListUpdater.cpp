#include "System/PhotoListUpdater.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoAttribute.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoDirectoryReader.hpp"
#include "System/PhotoError.hpp"
#include "System/PhotoFileFinder.hpp"
#include "System/PhotoFileListEntryPath.hpp"
#include "System/PhotoFileProperty.hpp"
#include "System/PhotoFileReader.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoFindResult.hpp"
#include "System/PhotoJpegReader.hpp"
#include "System/PhotoMpoReader.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoPictureReader.hpp"
#include "System/PhotoPictureWriter.hpp"
#include "System/PhotoRef.hpp"
#include "System/PhotoTime.hpp"
#include "Types.hpp"
#include "Unsorted/PhotoInfoEntry.hpp"

extern bool sIsPhotoRebuildCanceled;

void PhotoListUpdater::exitWait()
{

}

void PhotoListUpdater::enterWait()
{

}

void PhotoListUpdater::exitCheck()
{
    mIndex = -1;
}

void PhotoListUpdater::updateWait()
{

}

void PhotoListUpdater::enterCheck()
{
    mIndex = -1;
}

// Checks one listed photo a call: whether its file is still there and as large as before.
void PhotoListUpdater::updateCheck()
{
    bool isOtherExist;
    s32 otherPath[22];
    s32 fileExtension[3];
    bool isExist;
    s32 path[22];
    s64 q1;
    s64 q2;
    s64 q3;
    s32 index = mList.findNext(1, mIndex);
    mIndex = index;
    if (index < 0) {
        changeState(0);
        return;
    }
    PhotoFileListEntry* photoFileListEntry = &mList.mEntries[index];
    photoFileListEntry->makePath((const char16*)path, 0x2C, mArchiveType, false);
    q1 = rp::getPhotoFileSize(mArchiveType, (const char16*)path, &isExist);
    s64 currentSize = (s32)q1;
    s32 currentSizeHigh = (s32)(q1 >> 32);
    if (!isExist) {
        s32 i = 0;
        do {
            s32 extension = (s8)photoFileListEntry->mExtension[i];
            if (extension == 0) break;
            if ((u32)(extension - 0x61) <= 0x19) extension -= 32;
            s32 v9 = (s32)fileExtension + (i << 1);
            i++;
            field<u16>(v9, 0x0) = (s8)extension;
        } while (i < 4);
        field<u16>(fileExtension, i * 2) = 0;
        if (rp::getPhotoFileType((const char16*)fileExtension) == 2) {
            photoFileListEntry->makePathForType((const char16*)otherPath, 0x2C, mArchiveType, 1, false);
            q2 = rp::getPhotoFileSize(mArchiveType, (const char16*)otherPath, &isOtherExist);
            s64 jpgSize = (s32)q2;
            if (isOtherExist) {
                photoFileListEntry->mFlags = photoFileListEntry->mFlags & ~7 | 4;
                photoFileListEntry->mFileSize = jpgSize;
                goto L89;
            }
        }
        photoFileListEntry->mFlags = photoFileListEntry->mFlags & ~7 | 3;
    } else {
        u32 fileSize = photoFileListEntry->mFileSize;
        if (0 == currentSizeHigh && (s32)fileSize == currentSize) return;
        s32 j = 0;
        do {
            s32 extension2 = (s8)photoFileListEntry->mExtension[j];
            if (extension2 == 0) break;
            if ((u32)(extension2 - 0x61) <= 0x19) extension2 -= 32;
            s32 v15 = (s32)fileExtension + (j << 1);
            j++;
            field<u16>(v15, 0x0) = (s8)extension2;
        } while (j < 4);
        field<u16>(fileExtension, j * 2) = 0;
        if (rp::getPhotoFileType((const char16*)fileExtension) == 1) {
            photoFileListEntry->makePathForType((const char16*)otherPath, 0x2C, mArchiveType, 2, false);
            q3 = rp::getPhotoFileSize(mArchiveType, (const char16*)otherPath, &isOtherExist);
            s64 mpoSize = (s32)q3;
            if (isOtherExist) {
                photoFileListEntry->mFlags = photoFileListEntry->mFlags & ~7 | 5;
                photoFileListEntry->mFileSize = mpoSize;
                goto L89;
            }
        }
        photoFileListEntry->mFlags = photoFileListEntry->mFlags & ~7 | 6;
        photoFileListEntry->mFileSize = currentSize;
    }
L89:;
    mIsChanged = true;
}

void PhotoListUpdater::exitSearchOwn()
{
    mIsInDirectory = false;
    PhotoFileFinder* finder = mFinder;
    PhotoAllocator* allocator = mAllocator;
    if (finder) {
        s32 i = 0;
        do {
            finder[i].~PhotoFileFinder();
            i++;
        } while ((u32)(i) < (u32)1);
        nn::fnd::IAllocator* allocator2 = allocator->mAllocator;
        vcall<void>(allocator2, 0x4, (s32)finder);
    }
    mFinder = NULL;
}

void PhotoListUpdater::enterSearchOwn()
{
    nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
    PhotoFileFinder* photoFileFinder = (PhotoFileFinder*)vcall<s32>(allocator, 0x0, 0x60, 4);
    if (photoFileFinder) {
        s32 i = 0;
        do {
            s32 v2 = i * 3;
            if ((s32)((u8*)photoFileFinder + v2 * 32) != 0) new ((u8*)photoFileFinder + v2 * 32) PhotoFileFinder();
            i++;
        } while ((u32)(i) < (u32)1);
    }
    mFinder = photoFileFinder;
    photoFileFinder->open(mAllocator, mArchiveType);
    mIsInDirectory = false;
}

void PhotoListUpdater::exitSearchOther()
{
    mIsInDirectory = false;
    PhotoFileFinder* finder = mFinder;
    PhotoAllocator* allocator = mAllocator;
    if (finder) {
        s32 i = 0;
        do {
            finder[i].~PhotoFileFinder();
            i++;
        } while ((u32)(i) < (u32)1);
        nn::fnd::IAllocator* allocator2 = allocator->mAllocator;
        vcall<void>(allocator2, 0x4, (s32)finder);
    }
    mFinder = NULL;
}

void PhotoListUpdater::enterSearchOther()
{
    nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
    PhotoFileFinder* photoFileFinder = (PhotoFileFinder*)vcall<s32>(allocator, 0x0, 0x60, 4);
    if (photoFileFinder) {
        s32 i = 0;
        do {
            s32 v2 = i * 3;
            if ((s32)((u8*)photoFileFinder + v2 * 32) != 0) new ((u8*)photoFileFinder + v2 * 32) PhotoFileFinder();
            i++;
        } while ((u32)(i) < (u32)1);
    }
    mFinder = photoFileFinder;
    photoFileFinder->open(mAllocator, mArchiveType);
    mIsInDirectory = false;
}

// Looks for new photos in the directories that the console has named.
void PhotoListUpdater::updateSearchOwn()
{
    PhotoInfo photoInfo;
    s32 b44[3];
    PhotoFileListEntry* entry;
    PhotoFileFinder* finder = mFinder;
    if (mIsInDirectory) {
        PhotoFindResult result = finder->findNextFile();
        if (result != cPhotoFindResult_End) {
            if (result != cPhotoFindResult_Found) return;
            PhotoInfo* photoInfo2 = &mFinder->mPhotoInfo;
            PhotoFileProperty photoFileProperty;
            if (photoFileProperty.readFile(mArchiveType, photoInfo2, false)) {
                s32 index = findPhoto(photoInfo2);
                if (index < 0) {
                    s32 freeIndex = mList.findNext(0, -1);
                    if (freeIndex < 0) return;
                    entry = &mList.mEntries[freeIndex];
                    photoInfo2->copyDirectoryName((const char16*)((u8*)&photoInfo + 0x48));
                    rp::copyPhotoListNameUpper(&entry->mDirectoryName[0], 8, (const char16*)((u8*)&photoInfo + 0x48));
                    photoInfo2->copyFileName((const char16*)&photoInfo.mParams[1]);
                    rp::copyPhotoListNameUpper(&entry->mFileName[0], 8, (const char16*)&photoInfo.mParams[1]);
                    photoInfo2->copyExtension((const char16*)&photoInfo.mUsedAndFlags);
                    rp::copyPhotoListNameUpper(&entry->mExtension[0], 4, (const char16*)&photoInfo.mUsedAndFlags);
                    entry->mFlags = entry->mFlags & ~7 | 0xA;
                } else {
                    entry = &mList.mEntries[index];
                    if ((s32)(entry->mFlags & 7) != 2) return;
                    const char* listExtension = &entry->mExtension[0];
                    s32 i = 0;
                    do {
                        s32 letter = (s8)listExtension[i];
                        if (letter == 0) break;
                        if ((u32)(letter - 0x61) <= 0x19) letter -= 32;
                        s32 v21 = (s32)b44 + (i << 1);
                        i++;
                        field<u16>(v21, 0x0) = (s8)letter;
                    } while (i < 4);
                    field<u16>(b44, i * 2) = 0;
                    photoInfo.clear();
                    photoInfo.setExtension((const char16*)b44);
                    if (photoInfo.getFileType() != 1) return;
                    photoInfo2->copyExtension((const char16*)b44);
                    rp::copyPhotoListNameUpper(&entry->mExtension[0], 4, (const char16*)b44);
                }
                entry->mTakenTime = photoFileProperty.mTakenTime;
                entry->mFileSize = field<s32>(&photoFileProperty, 0x10);
                mIsChanged = true;
            }
            return;
        }
        if (mList.findNext(0, -1) >= 0) {
            mIsInDirectory = false;
            return;
        }
    } else {
        PhotoFindResult directoryResult = finder->findNextDirectory();
        if (directoryResult != cPhotoFindResult_End) {
            if (directoryResult != cPhotoFindResult_Found || !mFinder->isOwnDirectory(NULL)) return;
            if (mList.findNext(0, -1) >= 0) {
                mIsInDirectory = true;
                return;
            }
        }
    }
    changeState(0);
    return;
}

// Looks for new photos in the directories that something else has named.
void PhotoListUpdater::updateSearchOther()
{
    PhotoInfo photoInfo;
    s32 b44[3];
    PhotoFileListEntry* entry;
    PhotoFileFinder* finder = mFinder;
    if (mIsInDirectory) {
        PhotoFindResult result = finder->findNextFile();
        if (result != cPhotoFindResult_End) {
            if (result != cPhotoFindResult_Found) return;
            PhotoInfo* photoInfo2 = &mFinder->mPhotoInfo;
            PhotoFileProperty photoFileProperty;
            if (photoFileProperty.readFile(mArchiveType, photoInfo2, false)) {
                s32 index = findPhoto(photoInfo2);
                if (index < 0) {
                    s32 freeIndex = mList.findNext(0, -1);
                    if (freeIndex < 0) return;
                    entry = &mList.mEntries[freeIndex];
                    photoInfo2->copyDirectoryName((const char16*)((u8*)&photoInfo + 0x48));
                    rp::copyPhotoListNameUpper(&entry->mDirectoryName[0], 8, (const char16*)((u8*)&photoInfo + 0x48));
                    photoInfo2->copyFileName((const char16*)&photoInfo.mParams[1]);
                    rp::copyPhotoListNameUpper(&entry->mFileName[0], 8, (const char16*)&photoInfo.mParams[1]);
                    photoInfo2->copyExtension((const char16*)&photoInfo.mUsedAndFlags);
                    rp::copyPhotoListNameUpper(&entry->mExtension[0], 4, (const char16*)&photoInfo.mUsedAndFlags);
                    entry->mFlags = (entry->mFlags & ~7 | 2) & ~8;
                } else {
                    entry = &mList.mEntries[index];
                    if ((s32)(entry->mFlags & 7) != 2) return;
                    const char* listExtension = &entry->mExtension[0];
                    s32 i = 0;
                    do {
                        s32 letter = (s8)listExtension[i];
                        if (letter == 0) break;
                        if ((u32)(letter - 0x61) <= 0x19) letter -= 32;
                        s32 v21 = (s32)b44 + (i << 1);
                        i++;
                        field<u16>(v21, 0x0) = (s8)letter;
                    } while (i < 4);
                    field<u16>(b44, i * 2) = 0;
                    photoInfo.clear();
                    photoInfo.setExtension((const char16*)b44);
                    if (photoInfo.getFileType() != 1) return;
                    photoInfo2->copyExtension((const char16*)b44);
                    rp::copyPhotoListNameUpper(&entry->mExtension[0], 4, (const char16*)b44);
                }
                entry->mTakenTime = photoFileProperty.mTakenTime;
                entry->mFileSize = field<s32>(&photoFileProperty, 0x10);
                mIsChanged = true;
            }
            return;
        }
        if (mList.findNext(0, -1) >= 0) {
            mIsInDirectory = false;
            return;
        }
    } else {
        PhotoFindResult directoryResult = finder->findNextDirectory();
        if (directoryResult != cPhotoFindResult_End) {
            if (directoryResult != cPhotoFindResult_Found || mFinder->isOwnDirectory(NULL)) return;
            if (mList.findNext(0, -1) >= 0) {
                mIsInDirectory = true;
                return;
            }
        }
    }
    changeState(0);
    return;
}

// Makes the DSi's or the console's file where only one of the two is there, and looks for the longest run of free directory numbers for the next photo.
void rp::syncPhotoCaches(s32 archiveType, PhotoArchiveCache* cache)
{
    s32 b110[59];
    s32 j;
    s32 k;
    __aeabi_memclr((void*)((s32)b110 + 8), 0xE2);
    for (s32 i = 0; cache->mMaxPhotoNum > i; i++) {
        if (sIsPhotoRebuildCanceled) return;
        PhotoRef* ref = cache->getRef(i);
        field<s32>(b110, 0x4) = (s32)ref;
        PhotoInfoEntry* photoInfoEntry = ref->calcInfo();
        PhotoIndexEntry* indexEntry = ((PhotoRef*)field<s32>(b110, 0x4))->getIndexEntry();
        if ((s32)(indexEntry->mUsedAndNumber & 1) == 0) {
            if ((s32)(indexEntry->mUsedAndNumber & 1) != 0) goto L43;
        } else {
            if (!photoInfoEntry->isUsed()) {
                rp::copyPhotoFromTwl(archiveType, (PhotoRef*)field<s32>(b110, 0x4));
                goto L43;
            }
            if ((s32)(indexEntry->mUsedAndNumber & 1) != 0) goto L43;
        }
        if (photoInfoEntry->isUsed()) {
            s32 fileType = (((PhotoRef*)field<s32>(b110, 0x4))->calcInfo())->getFileType();
            if (fileType != 1) {
                if (fileType == 2) rp::copyPhotoMpoToTwl(archiveType, (PhotoRef*)field<s32>(b110, 0x4));
            } else {
                rp::copyPhotoJpgToTwl(archiveType, (PhotoRef*)field<s32>(b110, 0x4));
            }
        }
    L43:;
        if (photoInfoEntry->isUsed()) {
            s32 directoryIndex = photoInfoEntry->getDirectoryNumber() - 0x64;
            s32 v12 = directoryIndex + ((u32)(directoryIndex >> 0x1F) >> 0x1D);
            s32 v13 = (s32)b110 + (v12 >> 3) + 8;
            field<u8>(v13, 0x0) = field<u8>(v13, 0x0) | lsl(1, directoryIndex - (v12 & ~7));
        }
    }
    s32 bestStart = 0;
    s32 bestLength = bestStart;
    s32 start = bestStart;
    do {
        s32 v17 = start + ((u32)(start >> 0x1F) >> 0x1D);
        if ((field<u8>(b110, (v17 >> 3) + 0x8) & lsl(1, start - (v17 & ~7))) != 0) {
            start++;
        } else {
            for (j = 1; start + j < 0x383; j++) {
                s32 v18 = start + j + ((u32)(start + j >> 0x1F) >> 0x1D);
                if ((field<u8>(b110, (v18 >> 3) + 0x8) & lsl(1, start + j - (v18 & ~7))) != 0) break;
            }
            s32 end = start + j;
            for (k = 0; k < 0x383; k++) {
                s32 v20 = k + ((u32)(k >> 0x1F) >> 0x1D);
                if ((field<u8>(b110, (v20 >> 3) + 0x8) & lsl(1, k - (v20 & ~7))) != 0) break;
            }
            s32 length = k + j;
            if (length > bestLength) {
                bestStart = start;
                bestLength = length;
            }
            start = end;
        }
    } while (start < 0x383);
    ((DcfNumber*)b110)->clear();
    ((DcfNumber*)b110)->setDirectoryIndex(bestStart);
    cache->setNextNumber((DcfNumber*)b110);
}

// Returns 0, or 11 when it was canceled.
s32 rp::rebuildPhotoCaches(s32 archiveType, bool isIndexCacheLoaded, bool isInfoCacheLoaded, PhotoArchiveCache* cache)
{
    sIsPhotoRebuildCanceled = false;
    if ((isIndexCacheLoaded & isInfoCacheLoaded) == 0) {
        if (!isIndexCacheLoaded) rp::rebuildPhotoIndexCache(archiveType, cache);
        if (!isInfoCacheLoaded) rp::rebuildPhotoInfoCache(archiveType, cache);
        if (cache->mIndexData) rp::syncPhotoCaches(archiveType, cache);
        rp::readPhotoInfos(archiveType, cache);
        if (sIsPhotoRebuildCanceled) return 0xB;
    }
    return 0;
}

// Makes phtcache.bin anew from the photo files.
void rp::rebuildPhotoInfoCache(s32 archiveType, PhotoArchiveCache* cache)
{
    s32 directoryPath[15];
    DcfNumber fileNumber;
    PhotoFileNumberArray fileNumbers;
    DcfNumber directoryNumber;
    PhotoDirectoryNumberArray directoryNumbers;
    s32 rootPath[11];
    if (!sIsPhotoRebuildCanceled) {
        rp::makePhotoRootPath((const char16*)rootPath, 0x15, archiveType, false);
        directoryNumbers.mCapacity = 0;
        directoryNumbers.mGrowNum = 32;
        directoryNumbers.mMinCapacity = 0;
        directoryNumbers.mBegin = NULL;
        directoryNumbers.mEnd = NULL;
        directoryNumbers.collect(archiveType, (const char16*)rootPath);
        s32* begin = directoryNumbers.mBegin;
        if (directoryNumbers.mEnd != begin) {
            while (!sIsPhotoRebuildCanceled) {
                directoryNumber.clear();
                directoryNumber.setDirectoryIndex(*begin - 0x64);
                if (!sIsPhotoRebuildCanceled) {
                    fileNumbers.mMinCapacity = 0;
                    fileNumbers.mCapacity = 0;
                    fileNumbers.mGrowNum = 32;
                    fileNumbers.mBegin = NULL;
                    fileNumbers.mEnd = NULL;
                    rp::makePhotoDirectoryPath((const char16*)directoryPath, 0x1E, archiveType, &directoryNumber, false);
                    fileNumbers.collectByTypes(archiveType, (const char16*)directoryPath, 6);
                    u32* begin2 = fileNumbers.mBegin;
                    if (fileNumbers.mEnd != begin2) {
                        while (!sIsPhotoRebuildCanceled) {
                            fileNumber.mDirectoryIndex = directoryNumber.mDirectoryIndex;
                            fileNumber.mFileIndex = directoryNumber.mFileIndex;
                            fileNumber.setFileIndex((s32)(*begin2 & 0x3FFF) - 1);
                            rp::addPhotoInfo(archiveType, cache, &fileNumber, *begin2 << 0xF >> 0x1D);
                            begin2 = &begin2[1];
                            if (fileNumbers.mEnd == begin2) goto L8F;
                        }
                        if (!fileNumbers.mBegin) goto LA5;
                        s32 j = 0;
                        if ((u32)j < (u32)((s32)((u8*)fileNumbers.mEnd + -(s32)fileNumbers.mBegin) >> 2)) {
                            s32 v17 = (s32)((u8*)fileNumbers.mEnd + -(s32)fileNumbers.mBegin);
                            do {
                                j++;
                            } while ((u32)j < (u32)(v17 >> 2));
                        }
                        u32* begin4 = fileNumbers.mBegin;
                        PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
                        nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
                        vcall<void>(allocator2, 0x4, (s32)begin4);
                        fileNumbers.mEnd = NULL;
                        fileNumbers.mBegin = NULL;
                        fileNumbers.mCapacity = 0;
                        goto LA5;
                    }
                L8F:;
                    if (fileNumbers.mBegin) {
                        u32* begin3 = fileNumbers.mBegin;
                        s32 v14 = (s32)((u8*)fileNumbers.mEnd + -(s32)begin3);
                        for (s32 i = 0; (u32)i < (u32)(v14 >> 2); i++) {
                        }
                        PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
                        nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
                        vcall<void>(allocator, 0x4, (s32)begin3);
                    }
                }
            LA5:;
                begin = &begin[1];
                if (directoryNumbers.mEnd == begin) goto LA9;
            }
            if (!directoryNumbers.mBegin) return;
            s32 m = 0;
            if ((u32)m < (u32)((s32)((u8*)directoryNumbers.mEnd + -(s32)directoryNumbers.mBegin) >> 2)) {
                s32 v23 = (s32)((u8*)directoryNumbers.mEnd + -(s32)directoryNumbers.mBegin);
                do {
                    m++;
                } while ((u32)m < (u32)(v23 >> 2));
            }
            s32* begin6 = directoryNumbers.mBegin;
            PhotoAllocator* photoAllocator4 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator4 = photoAllocator4->mAllocator;
            vcall<void>(allocator4, 0x4, (s32)begin6);
            directoryNumbers.mEnd = NULL;
            directoryNumbers.mBegin = NULL;
            directoryNumbers.mCapacity = 0;
            return;
        }
    LA9:;
        if (directoryNumbers.mBegin) {
            s32* begin5 = directoryNumbers.mBegin;
            s32 v20 = (s32)((u8*)directoryNumbers.mEnd + -(s32)begin5);
            for (s32 k = 0; (u32)k < (u32)(v20 >> 2); k++) {
            }
            PhotoAllocator* photoAllocator3 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator3 = photoAllocator3->mAllocator;
            vcall<void>(allocator3, 0x4, (s32)begin5);
        }
    }
}

// Makes pit.bin anew from the DSi's photo files.
void rp::rebuildPhotoIndexCache(s32 archiveType, PhotoArchiveCache* cache)
{
    DcfNumber directoryNumber;
    PhotoDirectoryNumberArray directoryNumbers;
    s32 rootPath[11];
    if (!sIsPhotoRebuildCanceled) {
        rp::makePhotoRootPath((const char16*)rootPath, 0x15, archiveType, true);
        directoryNumbers.mGrowNum = 32;
        directoryNumbers.mCapacity = 0;
        directoryNumbers.mMinCapacity = 0;
        directoryNumbers.mBegin = NULL;
        directoryNumbers.mEnd = NULL;
        directoryNumbers.collect(archiveType, (const char16*)rootPath);
        s32* begin = directoryNumbers.mBegin;
        if (directoryNumbers.mEnd != begin) {
            while (!sIsPhotoRebuildCanceled) {
                directoryNumber.clear();
                directoryNumber.setDirectoryIndex(*begin - 0x64);
                rp::addPhotoIndexEntries(archiveType, cache, &directoryNumber);
                begin = &begin[1];
                if (directoryNumbers.mEnd == begin) goto L4A;
            }
            if (!directoryNumbers.mBegin) return;
            s32 j = 0;
            if ((u32)j < (u32)((s32)((u8*)directoryNumbers.mEnd + -(s32)directoryNumbers.mBegin) >> 2)) {
                s32 v12 = (s32)((u8*)directoryNumbers.mEnd + -(s32)directoryNumbers.mBegin);
                do {
                    j++;
                } while ((u32)j < (u32)(v12 >> 2));
            }
            s32* begin3 = directoryNumbers.mBegin;
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)begin3);
            directoryNumbers.mEnd = NULL;
            directoryNumbers.mBegin = NULL;
            directoryNumbers.mCapacity = 0;
            return;
        }
    L4A:;
        if (directoryNumbers.mBegin) {
            s32* begin2 = directoryNumbers.mBegin;
            s32 v9 = (s32)((u8*)directoryNumbers.mEnd + -(s32)begin2);
            for (s32 i = 0; (u32)i < (u32)(v9 >> 2); i++) {
            }
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            vcall<void>(allocator, 0x4, (s32)begin2);
        }
    }
}

// Reads the headers of all photos for their time, type and faces.
void rp::readPhotoInfos(s32 archiveType, PhotoArchiveCache* cache)
{
    s32 jpegReader[26];
    s32 mpoReader[27];
    s32 pictureReader[16];
    s32 path[22];
    s32 i = 0;
    if (cache->mMaxPhotoNum > 0) {
        while (!sIsPhotoRebuildCanceled) {
            PhotoRef* ref = cache->getRef(i);
            PhotoInfoEntry* photoInfoEntry = ref->calcInfo();
            PhotoIndexEntry* photoIndexEntry = ref->getIndexEntry();
            if (photoInfoEntry->isUsed()) {
                s32 type = photoInfoEntry->getFileType();
                rp::makePhotoPath((const char16*)path, 0x2C, archiveType, photoInfoEntry, false);
                new (pictureReader) PhotoPictureReader(rp::getPhotoFileAllocator(), archiveType, photoInfoEntry, false);
                if (((PhotoPictureReader*)pictureReader)->readPicture() == cPhotoError_None) {
                    if (type != 1) {
                        if (type == 2) {
                            new (mpoReader) PhotoMpoReader((void*)field<s32>(pictureReader, 0x14), field<s32>(pictureReader, 0x18));
                            if (((PhotoMpoReader*)mpoReader)->readHeader()) {
                                photoInfoEntry->setByPicture((PhotoJpegReader*)mpoReader);
                                if (photoIndexEntry) photoIndexEntry->mTakenTime = photoInfoEntry->mTakenTime;
                            }
                            (((PhotoMpoReader*)(PhotoMpoReader*)mpoReader))->PhotoMpoReader::~PhotoMpoReader();
                        }
                    } else {
                        new (jpegReader) PhotoJpegReader((void*)field<s32>(pictureReader, 0x14), field<s32>(pictureReader, 0x18));
                        if (((PhotoJpegReader*)jpegReader)->readHeader()) {
                            photoInfoEntry->setByPicture((PhotoJpegReader*)jpegReader);
                            if (photoIndexEntry) photoIndexEntry->mTakenTime = photoInfoEntry->mTakenTime;
                        }
                        (((PhotoJpegReader*)(PhotoJpegReader*)jpegReader))->PhotoJpegReader::~PhotoJpegReader();
                    }
                }
                (((PhotoFileReader*)(PhotoFileReader*)pictureReader))->PhotoFileReader::~PhotoFileReader();
            }
            i++;
            if (cache->mMaxPhotoNum <= i) break;
        }
    }
}

// Lists the DSi's photo files of one directory. In the console's own memory, a file for which there is no room in the table is deleted.
void rp::addPhotoIndexEntries(s32 archiveType, PhotoArchiveCache* cache, DcfNumber* directoryNumber)
{
    s32 filePath[22];
    s32 directoryPath[15];
    PhotoTime photoTime;
    DcfNumber entryNumber;
    DcfNumber number;
    PhotoFileNumberArray fileNumbers;
    if (!sIsPhotoRebuildCanceled) {
        fileNumbers.mGrowNum = 32;
        fileNumbers.mBegin = NULL;
        fileNumbers.mMinCapacity = 0;
        fileNumbers.mCapacity = 0;
        fileNumbers.mEnd = NULL;
        rp::makePhotoDirectoryPath((const char16*)directoryPath, 0x1E, archiveType, directoryNumber, true);
        fileNumbers.collectByType(archiveType, (const char16*)directoryPath, 1, true);
        u32* begin = fileNumbers.mBegin;
        if (fileNumbers.mEnd != begin) {
            while (!sIsPhotoRebuildCanceled) {
                number.mDirectoryIndex = directoryNumber->mDirectoryIndex;
                number.mFileIndex = directoryNumber->mFileIndex;
                number.setFileIndex((s32)(*begin & 0x3FFF) - 1);
                s32 index = -1;
                s32 freeIndex = index;
                s32 i = 0;
                if (cache->mMaxPhotoNum > 0) {
                    do {
                        PhotoRef* ref = cache->getRef(i);
                        PhotoInfoEntry* photoInfoEntry = ref->calcInfo();
                        PhotoIndexEntry* photoIndexEntry = ref->getIndexEntry();
                        if (freeIndex < 0 && !photoInfoEntry->isUsed() && (s32)(photoIndexEntry->mUsedAndNumber & 1) == 0) freeIndex = i;
                        if (photoInfoEntry->isUsed()) {
                            field<s32>(&entryNumber, 0x0) = photoInfoEntry->getNumber();
                            if (entryNumber.isEqual(&number)) {
                                index = i;
                                break;
                            }
                        }
                        i++;
                    } while (cache->mMaxPhotoNum > i);
                    if (index >= 0) {
                        PhotoRef* ref4 = cache->getRef(index);
                        PhotoInfoEntry* photoInfoEntry2 = ref4->calcInfo();
                        PhotoIndexEntry* indexEntry4 = ref4->getIndexEntry();
                        indexEntry4->clear();
                        indexEntry4->mUsedAndNumber |= 1;
                        indexEntry4->mTakenTime = photoInfoEntry2->mTakenTime;
                        indexEntry4->setNumber(&number);
                        goto LB3;
                    }
                    if (freeIndex >= 0) {
                        PhotoIndexEntry* indexEntry2 = cache->getRef(freeIndex)->getIndexEntry();
                        indexEntry2->clear();
                        indexEntry2->mUsedAndNumber |= 1;
                        photoTime.setNow();
                        indexEntry2->mTakenTime = photoTime;
                        indexEntry2->setNumber(&number);
                        goto LB3;
                    }
                }
                if (archiveType == 0) {
                    rp::makePhotoPathByNumber((const char16*)filePath, 0x2C, archiveType, 1, &number, true);
                    rp::deletePhotoFile(archiveType, (const char16*)filePath);
                }
            LB3:;
                begin = &begin[1];
                if (fileNumbers.mEnd == begin) goto LB7;
            }
            if (!fileNumbers.mBegin) return;
            s32 k = 0;
            if ((u32)k < (u32)((s32)((u8*)fileNumbers.mEnd + -(s32)fileNumbers.mBegin) >> 2)) {
                s32 v24 = (s32)((u8*)fileNumbers.mEnd + -(s32)fileNumbers.mBegin);
                do {
                    k++;
                } while ((u32)k < (u32)(v24 >> 2));
            }
            u32* begin3 = fileNumbers.mBegin;
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)begin3);
            fileNumbers.mEnd = NULL;
            fileNumbers.mBegin = NULL;
            fileNumbers.mCapacity = 0;
            return;
        }
    LB7:;
        if (fileNumbers.mBegin) {
            u32* begin2 = fileNumbers.mBegin;
            s32 v21 = (s32)((u8*)fileNumbers.mEnd + -(s32)begin2);
            for (s32 j = 0; (u32)j < (u32)(v21 >> 2); j++) {
            }
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            vcall<void>(allocator, 0x4, (s32)begin2);
        }
    }
}

// Lists one photo file. In the console's own memory, a file for which there is no room in the table is deleted.
void rp::addPhotoInfo(s32 archiveType, PhotoArchiveCache* cache, DcfNumber* number, s32 fileType)
{
    PhotoAttribute photoAttribute;
    s32 index = -1;
    s32 maxPhotoNum = cache->mMaxPhotoNum;
    s32 freeIndex = index;
    if (!cache->mIndexData) {
        s32 i = 0;
        if (maxPhotoNum <= 0) goto LA6;
        while (cache->getRef(i)->calcInfo()->isUsed()) {
            i++;
            if (cache->mMaxPhotoNum <= i) goto L44;
        }
        freeIndex = i;
    } else {
        s32 j = 0;
        if (maxPhotoNum <= 0) goto LA6;
        for (;;) {
            PhotoRef* ref2 = cache->getRef(j);
            PhotoInfoEntry* photoInfoEntry = ref2->calcInfo();
            PhotoIndexEntry* photoIndexEntry = ref2->getIndexEntry();
            if (freeIndex >= 0) {
                if ((s32)(photoIndexEntry->mUsedAndNumber & 1) == 0) goto L2C;
            } else if (!photoInfoEntry->isUsed()) {
                if ((s32)(photoIndexEntry->mUsedAndNumber & 1) == 0) {
                    freeIndex = j;
                    if ((s32)(photoIndexEntry->mUsedAndNumber & 1) == 0) goto L2C;
                } else if ((s32)(photoIndexEntry->mUsedAndNumber & 1) == 0) {
                    goto L2C;
                }
            } else if ((s32)(photoIndexEntry->mUsedAndNumber & 1) == 0) {
                goto L2C;
            }
            field<s32>(&photoAttribute, 0x68) = photoIndexEntry->getNumber();
            if (((DcfNumber*)((u8*)&photoAttribute + 0x68))->isEqual(number)) break;
        L2C:;
            j++;
            if (cache->mMaxPhotoNum <= j) goto L44;
        }
        index = j;
    }
L44:;
    if (index >= 0) {
        PhotoInfoEntry* photoInfoEntry3 = cache->getRef(index)->calcInfo();
        photoInfoEntry3->clearAll();
        photoAttribute.clear();
        photoInfoEntry3->setAttribute(&photoAttribute);
        photoInfoEntry3->setUsed(true);
        photoInfoEntry3->setExtensionByType(fileType);
        photoInfoEntry3->setFile(number);
        photoInfoEntry3->setDirectory(number, false);
        rp::makePhotoPath((const char16*)&photoAttribute.mParams[1], 0x2C, archiveType, photoInfoEntry3, false);
        photoInfoEntry3->mFileSize = rp::getPhotoFileSize(archiveType, (const char16*)&photoAttribute.mParams[1], NULL);
        photoInfoEntry3->setByFile(archiveType, photoInfoEntry3, false);
        return;
    }
    if (freeIndex >= 0) {
        PhotoInfoEntry* photoInfoEntry2 = cache->getRef(freeIndex)->calcInfo();
        photoInfoEntry2->clearAll();
        photoAttribute.clear();
        photoInfoEntry2->setAttribute(&photoAttribute);
        photoInfoEntry2->setUsed(true);
        photoInfoEntry2->setExtensionByType(fileType);
        photoInfoEntry2->setFile(number);
        photoInfoEntry2->setDirectory(number, false);
        rp::makePhotoPath((const char16*)&photoAttribute.mParams[1], 0x2C, archiveType, photoInfoEntry2, false);
        photoInfoEntry2->mFileSize = rp::getPhotoFileSize(archiveType, (const char16*)&photoAttribute.mParams[1], NULL);
        photoInfoEntry2->setByFile(archiveType, photoInfoEntry2, false);
        return;
    }
LA6:;
    if (archiveType == 0) {
        rp::makePhotoPathByNumber((const char16*)&photoAttribute.mParams[1], 0x2C, archiveType, 2, number, false);
        rp::deletePhotoFile(archiveType, (const char16*)&photoAttribute.mParams[1]);
    }
}

// Copies a photo of Nintendo DSi software to the console's own photos.
void rp::copyPhotoFromTwl(s32 archiveType, PhotoRef* ref)
{
    s32 pictureReader[16];
    DcfNumber dcfNumber;
    s32 pictureWriter[17];
    s32 b88[28];
    PhotoInfoEntry* photoInfoEntry = ref->calcInfo();
    PhotoIndexEntry* photoIndexEntry = ref->getIndexEntry();
    photoInfoEntry->clear();
    ((PhotoAttribute*)b88)->clear();
    photoInfoEntry->setAttribute((PhotoAttribute*)b88);
    photoInfoEntry->setUsed(true);
    photoInfoEntry->setExtensionByType(1);
    field<s32>(&dcfNumber, 0x0) = photoIndexEntry->getNumber();
    photoInfoEntry->setFile(&dcfNumber);
    field<s32>(b88, 0x6C) = photoIndexEntry->getNumber();
    photoInfoEntry->setDirectory((DcfNumber*)((s32)b88 + 0x6C), false);
    photoInfoEntry->mTakenTime = photoIndexEntry->mTakenTime;
    photoInfoEntry->mNoteTime = photoIndexEntry->mTakenTime;
    ((PhotoInfo*)((s32)b88 + 32))->copyForDirectory(photoInfoEntry, true);
    new (pictureReader) PhotoPictureReader(rp::getPhotoFileAllocator(), archiveType, (PhotoInfo*)((s32)b88 + 32), true);
    if (((PhotoPictureReader*)pictureReader)->readPicture() == cPhotoError_None) {
        s32 pictureSize = field<s32>(pictureReader, 0x18);
        void* picture = (void*)field<s32>(pictureReader, 0x14);
        new (pictureWriter) PhotoPictureWriter(rp::getPhotoFileAllocator(), archiveType, photoInfoEntry, false, picture, pictureSize);
        ((PhotoPictureWriter*)pictureWriter)->writePicture();
        photoInfoEntry->mFileSize = ((PhotoFileReader*)pictureReader)->getFileSize();
    }
    (((PhotoFileReader*)(PhotoFileReader*)pictureReader))->PhotoFileReader::~PhotoFileReader();
}

// Makes the smaller JPG for Nintendo DSi software from a photo for both eyes.
void rp::copyPhotoMpoToTwl(s32 archiveType, PhotoRef* ref)
{
    s32 b1050[16];
    s32 pictureWriter[9];
    PhotoInfo twlInfo;
    u32 b58;
    void* b54;
    DcfNumber number;
    PhotoInfoEntry* sourceInfo = ref->calcInfo();
    PhotoIndexEntry* indexEntry = ref->getIndexEntry();
    indexEntry->clear();
    indexEntry->mUsedAndNumber |= 1;
    field<s32>(&number, 0x0) = sourceInfo->getNumber();
    indexEntry->setNumber(&number);
    indexEntry->mTakenTime = sourceInfo->mTakenTime;
    new (b1050) PhotoPictureReader(rp::getPhotoFileAllocator(), archiveType, sourceInfo, false);
    if (((PhotoPictureReader*)b1050)->readPicture() == cPhotoError_None) {
        b54 = NULL;
        b58 = 0;
        if (rp::createPhotoTwlNow(&b54, &b58, (void*)field<s32>(b1050, 0x14), field<s32>(b1050, 0x18))) {
            PhotoInfo::copyForType(&twlInfo, sourceInfo, 1, true);
            PhotoAllocator* photoAllocator = rp::getPhotoFileAllocator();
            new (pictureWriter) PhotoPictureWriter(photoAllocator, archiveType, &twlInfo, true, b54, b58);
            ((PhotoPictureWriter*)pictureWriter)->writePicture();
        }
        if (b54) {
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator2->mAllocator;
            vcall<void>(allocator, 0x4, (s32)b54);
        }
    }
    (((PhotoFileReader*)(PhotoFileReader*)b1050))->PhotoFileReader::~PhotoFileReader();
}

// Makes the smaller JPG for Nintendo DSi software.
void rp::copyPhotoJpgToTwl(s32 archiveType, PhotoRef* ref)
{
    s32 b1050[16];
    s32 pictureWriter[9];
    PhotoInfo twlInfo;
    u32 b58;
    void* b54;
    DcfNumber number;
    PhotoInfoEntry* sourceInfo = ref->calcInfo();
    PhotoIndexEntry* indexEntry = ref->getIndexEntry();
    indexEntry->clear();
    indexEntry->mUsedAndNumber |= 1;
    field<s32>(&number, 0x0) = sourceInfo->getNumber();
    indexEntry->setNumber(&number);
    indexEntry->mTakenTime = sourceInfo->mTakenTime;
    new (b1050) PhotoPictureReader(rp::getPhotoFileAllocator(), archiveType, sourceInfo, false);
    if (((PhotoPictureReader*)b1050)->readPicture() == cPhotoError_None) {
        b54 = NULL;
        b58 = 0;
        if (rp::createPhotoTwlNow(&b54, &b58, (void*)field<s32>(b1050, 0x14), field<s32>(b1050, 0x18))) {
            PhotoInfo::copyForType(&twlInfo, sourceInfo, 1, true);
            PhotoAllocator* photoAllocator = rp::getPhotoFileAllocator();
            new (pictureWriter) PhotoPictureWriter(photoAllocator, archiveType, &twlInfo, true, b54, b58);
            ((PhotoPictureWriter*)pictureWriter)->writePicture();
        }
        if (b54) {
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator2->mAllocator;
            vcall<void>(allocator, 0x4, (s32)b54);
        }
    }
    (((PhotoFileReader*)(PhotoFileReader*)b1050))->PhotoFileReader::~PhotoFileReader();
}
