#include "System/PhotoFileFinder.hpp"

#include "Library/Crt/WideString.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDirectoryReader.hpp"
#include "System/PhotoFaceList.hpp"
#include "System/PhotoFindResult.hpp"
#include "System/PhotoPath.hpp"
#include "Types.hpp"

void PhotoFileFinder::open(PhotoAllocator* allocator, s32 archiveType)
{
    s32 rootPath[11];
    mAllocator = allocator;
    mArchiveType = archiveType;
    rp::makePhotoRootPath((const char16*)rootPath, 0x15, (u8)archiveType, false);
    nn::fnd::IAllocator* allocator2 = mAllocator->mAllocator;
    PhotoDirectoryReader* photoDirectoryReader = (PhotoDirectoryReader*)vcall<s32>(allocator2, 0x0, 0x24, 4);
    if (photoDirectoryReader) {
        s32 i = 0;
        do {
            s32 v4 = i * 9;
            if ((s32)((u8*)photoDirectoryReader + v4 * 4) != 0) new ((u8*)photoDirectoryReader + v4 * 4) PhotoDirectoryReader();
            i++;
        } while ((u32)(i) < (u32)1);
    }
    mRootReader = photoDirectoryReader;
    photoDirectoryReader->openDirectory(mAllocator, archiveType, (const char16*)rootPath, 0x3E8);
    mPhotoInfo.clear();
}

// Skips files without a photo's name; the photo found is in mPhotoInfo.
PhotoFindResult PhotoFileFinder::findNextFile()
{
    s32 name[5];
    PhotoDirectoryReader* directoryReader = mDirectoryReader;
    if (!directoryReader || !directoryReader->readNext()) return cPhotoFindResult_End;
    if (mDirectoryReader->isFile()) {
        const char16* entryName = mDirectoryReader->getEntryName();
        s32 nameLength = al::getStringLength(entryName);
        if (nameLength >= 8) {
            mPhotoInfo.setFileName("");
            mPhotoInfo.setExtension("");
            if (nameLength <= 8) {
                mPhotoInfo.setFileName(entryName);
                mPhotoInfo.setExtension("");
            } else {
                if (entryName[8] != 0x2E || nameLength - 9 < 1 || nameLength - 9 > 4) return cPhotoFindResult_Skipped;
                wmemcpy((const char16*)name, entryName, 8);
                field<u16>(name, 0x10) = 0;
                mPhotoInfo.setFileName((const char16*)name);
                mPhotoInfo.setExtension(&entryName[9]);
            }
            if (mPhotoInfo.isValidFileName() && rp::isValidPhotoExtension(&mPhotoInfo.mExtension[0]) && mPhotoInfo.getFileType() != 0) return cPhotoFindResult_Found;
            mPhotoInfo.setFileName("");
            mPhotoInfo.setExtension("");
            return cPhotoFindResult_Skipped;
        }
    }
    return cPhotoFindResult_Skipped;
}

// Goes on to the next directory with a photo directory's name and opens it.
PhotoFindResult PhotoFileFinder::findNextDirectory()
{
    s32 path[15];
    s32 result = mRootReader->readNext();
    if (result != 0) {
        if (mRootReader->isDirectory()) {
            const char16* entryName = mRootReader->getEntryName();
            if (al::getStringLength(entryName) == 8) {
                mPhotoInfo.setDirectoryName(entryName);
                if (mPhotoInfo.isValidDirectoryName()) {
                    PhotoDirectoryReader* directoryReader = mDirectoryReader;
                    if (directoryReader) {
                        PhotoAllocator* allocator = mAllocator;
                        s32 i = 0;
                        do {
                            directoryReader[i].close();
                            i++;
                        } while ((u32)(i) < (u32)1);
                        nn::fnd::IAllocator* allocator2 = allocator->mAllocator;
                        vcall<void>(allocator2, 0x4, (s32)directoryReader);
                        mDirectoryReader = NULL;
                    }
                    mPhotoInfo.setExtension("");
                    mPhotoInfo.setFileName("");
                    s32 rootLength = rp::makePhotoRootPath((const char16*)path, 0x1E, mArchiveType, false);
                    wcscpy((const char16*)((s32)path + (rootLength << 1)), L"/");
                    mPhotoInfo.copyDirectoryName((const char16*)((s32)path + (rootLength + 1) * 2));
                    nn::fnd::IAllocator* allocator3 = mAllocator->mAllocator;
                    PhotoDirectoryReader* photoDirectoryReader2 = (PhotoDirectoryReader*)vcall<s32>(allocator3, 0x0, 0x24, 4);
                    if (photoDirectoryReader2) {
                        s32 j = 0;
                        do {
                            s32 v21 = j * 9;
                            if ((s32)((u8*)photoDirectoryReader2 + v21 * 4) != 0) new ((u8*)photoDirectoryReader2 + v21 * 4) PhotoDirectoryReader();
                            j++;
                        } while ((u32)(j) < (u32)1);
                    }
                    mDirectoryReader = photoDirectoryReader2;
                    photoDirectoryReader2->openDirectory(mAllocator, mArchiveType, (const char16*)path, 0x1770);
                    return cPhotoFindResult_Found;
                }
            }
        }
        result = 2;
    }
    return (PhotoFindResult)result;
}

PhotoFileFinder::PhotoFileFinder()
{
    mAllocator = NULL;
    mArchiveType = 2;
    mRootReader = NULL;
    mDirectoryReader = NULL;
    mPhotoInfo.clear();
}

PhotoFileFinder::~PhotoFileFinder()
{
    PhotoAllocator* allocator = mAllocator;
    if (allocator) {
        PhotoDirectoryReader* directoryReader = mDirectoryReader;
        if (directoryReader) {
            s32 i = 0;
            do {
                directoryReader[i].close();
                i++;
            } while ((u32)(i) < (u32)1);
            nn::fnd::IAllocator* allocator2 = allocator->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)directoryReader);
            mDirectoryReader = NULL;
        }
        PhotoDirectoryReader* rootReader = mRootReader;
        if (rootReader) {
            PhotoAllocator* allocator3 = mAllocator;
            s32 j = 0;
            do {
                rootReader[j].close();
                j++;
            } while ((u32)(j) < (u32)1);
            nn::fnd::IAllocator* allocator4 = allocator3->mAllocator;
            vcall<void>(allocator4, 0x4, (s32)rootReader);
            mRootReader = NULL;
        }
        mPhotoInfo.clear();
        mArchiveType = 2;
        mAllocator = NULL;
    }
}
