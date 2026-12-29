#include "System/PhotoArchiveCache.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoCache.hpp"
#include "System/PhotoCreateDirectories.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseLoad.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoEncoderSet.hpp"
#include "System/PhotoFileReader.hpp"
#include "System/PhotoFileWriter.hpp"
#include "System/PhotoJpegReaderMakerNote.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPictureReader.hpp"
#include "System/PhotoPictureReaderParts.hpp"
#include "System/PhotoRef.hpp"
#include "Types.hpp"

extern u8 data_003DAD58[];
extern bool sIsPhotoFileMaxSizeSet;

void PhotoPictureReader::setMaxFileSize(u32 size)
{
    sPhotoFileMaxSize = size;
    sIsPhotoFileMaxSizeSet = true;
}

void PhotoArchiveCache::init(PhotoAllocator* allocator, s32 maxPhotoNum, s32 archiveType)
{
    PhotoAllocator* allocator2 = mAllocator;
    if (!allocator2) {
        mAllocator = allocator;
        mMaxPhotoNum = maxPhotoNum;
        allocator2 = (PhotoAllocator*)maxPhotoNum;
        mArchiveType = archiveType;
        if (maxPhotoNum > 0) {
            s32 stateTableSize = PhotoStates::calcSize((s32)allocator2);
            mStateTableSize = stateTableSize;
            if (!mStateTable) {
                nn::fnd::IAllocator* allocator3 = mAllocator->mAllocator;
                mStateTable = (PhotoStateTable*)vcall<s32>(allocator3, 0x0, stateTableSize, 32, (s32)allocator3);
            }
            mStates.init(mStateTable, mStateTableSize, mMaxPhotoNum);
            nn::fnd::IAllocator* allocator4 = mAllocator->mAllocator;
            allocator2 = (PhotoAllocator*)vcall<s32>(allocator4, 0x0, maxPhotoNum * 0xC, 4);
            PhotoAllocator* photoAllocator = allocator2;
            if (allocator2) {
                s32 i = 0;
                if (maxPhotoNum != 0) {
                    allocator2 = (PhotoAllocator*)data_003DAD58;
                    do {
                        s32 v6 = i * 3;
                        i++;
                        PhotoAllocator* photoAllocator2 = &photoAllocator[v6];
                        if (&photoAllocator[v6]) {
                            photoAllocator2->mAllocator = (nn::fnd::IAllocator*)allocator2;
                            field<s32>(photoAllocator2, 0x4) = 0;
                            field<s32>(photoAllocator2, 0x8) = -1;
                        }
                    } while ((u32)i < (u32)maxPhotoNum);
                }
            }
            mRefs = (PhotoRef*)photoAllocator;
            for (s32 j = 0; j < maxPhotoNum; j++) {
                allocator2 = (PhotoAllocator*)mRefs;
                PhotoAllocator* photoAllocator3 = &allocator2[j * 3];
                field<s32>(photoAllocator3, 0x4) = (s32)this;
                field<s32>(photoAllocator3, 0x8) = j;
            }
        }
    }
}

// Returns the entry's index in the table, or -1.
s32 PhotoArchiveCache::addEntry(s32 archiveType, s32 fileType)
{
    s32 entryDirectoryName[5];
    s32 directoryName[5];
    DcfNumber nextNumber;
    DcfNumber firstNumber;
    DcfNumber freeNumber;
    PhotoIndexCacheHeader* header2;
    bool isFound;
    PhotoInfoCacheHeader* infoData = mInfoData;
    s32 i = -1;
    s32 isUseInfo = (s32)infoData;
    PhotoIndexCacheHeader* indexData = mIndexData;
    if (infoData) isUseInfo = 1;
    PhotoIndexCacheHeader* isUseIndex = !indexData ? indexData : (PhotoIndexCacheHeader*)1;
    if ((isUseInfo | (s32)isUseIndex) != 0) {
        s32 v2 = i;
        for (i = 0; mMaxPhotoNum > i; i++) {
            if (isUseInfo != 0) {
                PhotoInfoCacheHeader* header = mInfoCache.mHeader;
                bool v3 = ((PhotoInfo*)((u8*)header + header->mEntryOffset + i * 152))->isUsed();
                if (v3) goto L28;
            }
            if (!isUseIndex) goto L2D;
            header2 = mIndexCache.mHeader;
            if ((field<s32>(header2, header2->mEntryOffset + i * 16 + 0xC) & 1) == 0) goto L2D;
        L28:;
        }
        i = v2;
    }
L2D:;
    if (i >= 0) {
        PhotoInfoCacheHeader* header3 = mInfoCache.mHeader;
        s32 isFirst = 1;
        freeNumber.mDirectoryIndex = header3->mNextNumber.mDirectoryIndex;
        freeNumber.mFileIndex = header3->mNextNumber.mFileIndex;
        for (;;) {
            if (archiveType != 0 || !mIndexData) {
                isFound = rp::findFreeDcfNumber(&freeNumber, archiveType, false, &freeNumber);
            } else {
                isFound = rp::findFreeDcfNumberInternal(&freeNumber, &freeNumber);
            }
            if (!isFound) return -1;
            if (isFirst != 0) {
                isFirst = 0;
                field<s32>(&firstNumber, 0x0) = field<s32>(&freeNumber, 0x0);
            } else {
                bool v8 = firstNumber.isEqual(&freeNumber);
                if (v8) return -1;
            }
            rp::formatPhotoDirectoryName((const char16*)directoryName, 9, &freeNumber, false);
            s32 j = 0;
            if (mInfoCache.mHeader->mEntryNum <= 0) break;
            for (;;) {
                PhotoInfoCacheHeader* header4 = mInfoCache.mHeader;
                PhotoInfo* photoInfo = (PhotoInfo*)((u8*)header4 + header4->mEntryOffset + j * 152);
                bool v12 = photoInfo->isUsed();
                if (v12) {
                    PhotoInfo::copyDirectoryName((const char16*)entryDirectoryName, 9, photoInfo);
                    s32 v15 = wcscmp((const char16*)directoryName, (const char16*)entryDirectoryName);
                    if (v15 == 0) {
                        s32 number = photoInfo->getNumber();
                        if (freeNumber.mFileIndex == (s32)((u32)number >> 16)) break;
                    }
                }
                j++;
                if (mInfoCache.mHeader->mEntryNum <= j) goto L84;
            }
            freeNumber.next();
        }
    L84:;
        PhotoRef* photoRef = &mRefs[i];
        rp::clearPhotoState(photoRef->getState());
        PhotoInfoCacheHeader* header5 = photoRef->mCache->mInfoCache.mHeader;
        s32 index = photoRef->mIndex;
        PhotoInfo* photoInfo2 = (PhotoInfo*)((u8*)header5 + header5->mEntryOffset + index * 152);
        photoInfo2->clearAll();
        photoInfo2->setUsed(true);
        photoInfo2->setExtensionByType(fileType);
        photoInfo2->setFile(&freeNumber);
        photoInfo2->setDirectory(&freeNumber, false);
        PhotoArchiveCache* cache = photoRef->mCache;
        if (cache->mIndexData) {
            PhotoIndexCacheHeader* header6 = cache->mIndexCache.mHeader;
            s32 index2 = photoRef->mIndex;
            s32 v27 = (s32)((u8*)header6 + header6->mEntryOffset);
            PhotoIndexEntry* photoIndexEntry = (PhotoIndexEntry*)(v27 + (index2 << 4));
            if (v27 + (index2 << 4) != 0) {
                photoIndexEntry->clear();
                photoIndexEntry->mUsedAndNumber |= 1;
                photoIndexEntry->setNumber(&freeNumber);
            }
        }
        field<s32>(&nextNumber, 0x0) = field<s32>(&freeNumber, 0x0);
        nextNumber.next();
        if (archiveType == 0) {
            if (!mIndexData) {
                rp::findFreeDcfNumber(&nextNumber, archiveType, false, &nextNumber);
            } else {
                rp::findFreeDcfNumberInternal(&nextNumber, &nextNumber);
            }
        }
        PhotoInfoCacheHeader* header7 = mInfoCache.mHeader;
        u16 directoryIndex = nextNumber.mDirectoryIndex;
        header7->mNextNumber.mDirectoryIndex = directoryIndex;
        header7->mNextNumber.mFileIndex = nextNumber.mFileIndex;
        if (mIndexData) {
            PhotoIndexCacheHeader* header8 = mIndexCache.mHeader;
            header8->mNextNumber.mDirectoryIndex = directoryIndex;
            header8->mNextNumber.mFileIndex = nextNumber.mFileIndex;
        }
        return i;
    }
    return -1;
}

// Returns the entry's index in the table, or -1.
s32 PhotoArchiveCache::addEntryWithNumber(s32 archiveType, s32 fileType, DcfNumber* number)
{
    DcfNumber nextNumber;
    PhotoIndexCacheHeader* header2;
    field<s32>(&nextNumber, 0x0) = (s32)number;
    s32 i = -1;
    PhotoInfoCacheHeader* infoData = mInfoData;
    s32 isUseInfo = (s32)infoData;
    PhotoIndexCacheHeader* indexData = mIndexData;
    if (infoData) isUseInfo = 1;
    PhotoIndexCacheHeader* isUseIndex = !indexData ? indexData : (PhotoIndexCacheHeader*)1;
    if ((isUseInfo | (s32)isUseIndex) != 0) {
        s32 v2 = i;
        for (i = 0; mMaxPhotoNum > i; i++) {
            if (isUseInfo != 0) {
                PhotoInfoCacheHeader* header = mInfoCache.mHeader;
                bool v3 = ((PhotoInfo*)((u8*)header + header->mEntryOffset + i * 152))->isUsed();
                if (v3) goto L28;
            }
            if (!isUseIndex) goto L2D;
            header2 = mIndexCache.mHeader;
            if ((field<s32>(header2, header2->mEntryOffset + i * 16 + 0xC) & 1) == 0) goto L2D;
        L28:;
        }
        i = v2;
    }
L2D:;
    if (i < 0 || !rp::isFreePhotoNumber(archiveType, number, false) || (mIndexData && !rp::isFreePhotoNumber(archiveType, number, true))) return -1;
    PhotoRef* photoRef = &mRefs[i];
    rp::clearPhotoState(photoRef->getState());
    PhotoInfoCacheHeader* header3 = photoRef->mCache->mInfoCache.mHeader;
    s32 index = photoRef->mIndex;
    PhotoInfo* photoInfo = (PhotoInfo*)((u8*)header3 + header3->mEntryOffset + index * 152);
    photoInfo->clearAll();
    photoInfo->setUsed(true);
    photoInfo->setExtensionByType(fileType);
    photoInfo->setFile(number);
    photoInfo->setDirectory(number, false);
    PhotoArchiveCache* cache = photoRef->mCache;
    if (cache->mIndexData) {
        PhotoIndexCacheHeader* header4 = cache->mIndexCache.mHeader;
        s32 index2 = photoRef->mIndex;
        s32 v14 = (s32)((u8*)header4 + header4->mEntryOffset);
        PhotoIndexEntry* photoIndexEntry = (PhotoIndexEntry*)(v14 + (index2 << 4));
        if (v14 + (index2 << 4) != 0) {
            photoIndexEntry->clear();
            photoIndexEntry->mUsedAndNumber |= 1;
            photoIndexEntry->setNumber(number);
        }
    }
    if (archiveType == 0) {
        PhotoInfoCacheHeader* header5 = mInfoCache.mHeader;
        nextNumber.mDirectoryIndex = header5->mNextNumber.mDirectoryIndex;
        nextNumber.mFileIndex = header5->mNextNumber.mFileIndex;
        if (!mIndexData) {
            rp::findFreeDcfNumber(&nextNumber, archiveType, false, &nextNumber);
        } else {
            rp::findFreeDcfNumberInternal(&nextNumber, &nextNumber);
        }
        PhotoInfoCacheHeader* header6 = mInfoCache.mHeader;
        u16 directoryIndex = nextNumber.mDirectoryIndex;
        header6->mNextNumber.mDirectoryIndex = directoryIndex;
        header6->mNextNumber.mFileIndex = nextNumber.mFileIndex;
        if (mIndexData) {
            PhotoIndexCacheHeader* header7 = mIndexCache.mHeader;
            header7->mNextNumber.mDirectoryIndex = directoryIndex;
            header7->mNextNumber.mFileIndex = nextNumber.mFileIndex;
        }
    }
    return i;
}

s32 PhotoArchiveCache::loadIndexCache(s32 archiveType, const char16* path)
{
    s32 reader[12];
    s32 maxPhotoNum2;
    s32 error = 0;
    if (!mIndexData) {
        s32 maxPhotoNum = mMaxPhotoNum;
        if (maxPhotoNum > 0) {
            mIndexDataSize = PhotoIndexCache::calcSize(maxPhotoNum, 0);
            if (!mIndexData) {
                mIndexDataCapacity = PhotoIndexCache::calcSize(mMaxPhotoNum, 0xFFFF);
                nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
                mIndexData = (PhotoIndexCacheHeader*)vcall<s32>(allocator, 0x0, mIndexDataSize, 32);
            }
            mIndexCache.init(mIndexData, mIndexDataSize, mMaxPhotoNum, 0);
        }
    }
    new (reader) PhotoFileReader((PhotoAllocator*)mIndexData, mIndexDataCapacity, false);
    s32 isRead = ((PhotoFileReader*)reader)->PhotoFileReader::read(archiveType, path);
    if (isRead == 0) {
        error = field<s8>(reader, 0x28);
        if (error == 0) goto L73;
    } else {
        if (mIndexCache.setData((void*)field<s32>(reader, 0x14), field<s32>(reader, 0x18))) {
            PhotoIndexCacheHeader* header = mIndexCache.mHeader;
            if (header->mEntryNum == mMaxPhotoNum) {
                s32 archiveType2 = header->getArchiveType();
                if (archiveType2 == mArchiveType) {
                    mIndexDataSize = field<s32>(reader, 0x18);
                    goto L73;
                }
            }
        }
        error = 6;
    }
    maxPhotoNum2 = mMaxPhotoNum;
    if (maxPhotoNum2 > 0) {
        mIndexDataSize = PhotoIndexCache::calcSize(maxPhotoNum2, 0);
        if (!mIndexData) {
            mIndexDataCapacity = PhotoIndexCache::calcSize(mMaxPhotoNum, 0xFFFF);
            nn::fnd::IAllocator* allocator2 = mAllocator->mAllocator;
            mIndexData = (PhotoIndexCacheHeader*)vcall<s32>(allocator2, 0x0, mIndexDataSize, 32);
        }
        mIndexCache.init(mIndexData, mIndexDataSize, mMaxPhotoNum, 0);
    }
L73:;
    (((PhotoFileReader*)(PhotoFileReader*)reader))->PhotoFileReader::~PhotoFileReader();
    return error;
}

s32 PhotoArchiveCache::saveIndexCache(s32 archiveType, const char16* path, bool isInvalidated)
{
    s32 writer[4];
    s32 error = 0;
    if (mIndexData) {
        mIndexCache.mHeader->setArchiveType(mArchiveType);
        mIndexCache.updateCrc();
        if (isInvalidated) {
            PhotoIndexCacheHeader* header = mIndexCache.mHeader;
            header->mCrc++;
        }
        s32 pathSize = al::getStringLength(path) + 1;
        nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
        const char16* directoryPath = (const char16*)vcall<s32>(allocator, 0x0, pathSize << 1, 32);
        rp::copyPhotoParentPath(directoryPath, pathSize, path);
        error = rp::createPhotoDirectories(archiveType, directoryPath, NULL);
        if (error == 0) {
            new (writer) PhotoFileWriter(mAllocator);
            ((PhotoFileWriter*)writer)->PhotoFileWriter::write(archiveType, path, mIndexData, mIndexDataSize);
            error = field<s8>(writer, 0x8);
        }
        if (directoryPath) {
            nn::fnd::IAllocator* allocator2 = mAllocator->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)directoryPath);
        }
    }
    return error;
}

void PhotoArchiveCache::setNextNumber(DcfNumber* number)
{
    if (mInfoData) {
        PhotoInfoCacheHeader* header = mInfoCache.mHeader;
        header->mNextNumber.mDirectoryIndex = number->mDirectoryIndex;
        header->mNextNumber.mFileIndex = number->mFileIndex;
    }
    if (mIndexData) {
        PhotoIndexCacheHeader* header2 = mIndexCache.mHeader;
        header2->mNextNumber.mDirectoryIndex = number->mDirectoryIndex;
        header2->mNextNumber.mFileIndex = number->mFileIndex;
    }
}

s32 PhotoArchiveCache::loadInfoCache(s32 archiveType, const char16* path)
{
    s32 reader[12];
    s32 maxPhotoNum2;
    s32 error = 0;
    if (!mInfoData) {
        s32 maxPhotoNum = mMaxPhotoNum;
        if (maxPhotoNum > 0) {
            mInfoDataSize = PhotoInfoCache::calcSize(maxPhotoNum, 0);
            if (!mInfoData) {
                s32 capacity = PhotoInfoCache::calcSize(mMaxPhotoNum, 0xFFFF);
                mInfoDataCapacity = capacity;
                nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
                mInfoData = (PhotoInfoCacheHeader*)vcall<s32>(allocator, 0x0, capacity, 32);
            }
            mInfoCache.init(mInfoData, mInfoDataSize, mMaxPhotoNum, 0);
        }
    }
    new (reader) PhotoFileReader((PhotoAllocator*)mInfoData, mInfoDataCapacity, false);
    s32 isRead = ((PhotoFileReader*)reader)->PhotoFileReader::read(archiveType, path);
    if (isRead == 0) {
        error = field<s8>(reader, 0x28);
        if (error == 0) goto L75;
    } else {
        if (mInfoCache.setData((void*)field<s32>(reader, 0x14), field<s32>(reader, 0x18))) {
            PhotoInfoCacheHeader* header = mInfoCache.mHeader;
            if (header->mEntryNum == mMaxPhotoNum) {
                s32 archiveType2 = header->getArchiveType();
                if (archiveType2 == mArchiveType) {
                    mInfoDataSize = field<s32>(reader, 0x18);
                    goto L75;
                }
            }
        }
        error = 6;
    }
    maxPhotoNum2 = mMaxPhotoNum;
    if (maxPhotoNum2 > 0) {
        mInfoDataSize = PhotoInfoCache::calcSize(maxPhotoNum2, 0);
        if (!mInfoData) {
            s32 newCapacity = PhotoInfoCache::calcSize(mMaxPhotoNum, 0xFFFF);
            mInfoDataCapacity = newCapacity;
            nn::fnd::IAllocator* allocator2 = mAllocator->mAllocator;
            mInfoData = (PhotoInfoCacheHeader*)vcall<s32>(allocator2, 0x0, newCapacity, 32, (s32)allocator2);
        }
        mInfoCache.init(mInfoData, mInfoDataSize, mMaxPhotoNum, 0);
    }
L75:;
    (((PhotoFileReader*)(PhotoFileReader*)reader))->PhotoFileReader::~PhotoFileReader();
    return error;
}

void PhotoArchiveCache::initIndexCache()
{
    s32 maxPhotoNum = mMaxPhotoNum;
    if (maxPhotoNum > 0) {
        mIndexDataSize = PhotoIndexCache::calcSize(maxPhotoNum, 0);
        if (!mIndexData) {
            mIndexDataCapacity = PhotoIndexCache::calcSize(mMaxPhotoNum, 0xFFFF);
            nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
            mIndexData = (PhotoIndexCacheHeader*)vcall<s32>(allocator, 0x0, mIndexDataSize, 32);
        }
        mIndexCache.init(mIndexData, mIndexDataSize, mMaxPhotoNum, 0);
    }
}

void PhotoArchiveCache::initInfoCache()
{
    s32 maxPhotoNum = mMaxPhotoNum;
    if (maxPhotoNum > 0) {
        mInfoDataSize = PhotoInfoCache::calcSize(maxPhotoNum, 0);
        if (!mInfoData) {
            s32 capacity = PhotoInfoCache::calcSize(mMaxPhotoNum, 0xFFFF);
            mInfoDataCapacity = capacity;
            nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
            mInfoData = (PhotoInfoCacheHeader*)vcall<s32>(allocator, 0x0, capacity, 32, (s32)allocator, 0);
        }
        mInfoCache.init(mInfoData, mInfoDataSize, mMaxPhotoNum, 0);
    }
}

void PhotoArchiveCache::finalize()
{
    PhotoAllocator* allocator = mAllocator;
    if (allocator) {
        PhotoInfoCacheHeader* infoData = mInfoData;
        if (infoData) {
            nn::fnd::IAllocator* allocator2 = allocator->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)infoData);
            mInfoData = NULL;
            mInfoDataSize = 0;
            mInfoDataCapacity = 0;
        }
        PhotoIndexCacheHeader* indexData = mIndexData;
        if (indexData) {
            nn::fnd::IAllocator* allocator3 = mAllocator->mAllocator;
            vcall<void>(allocator3, 0x4, (s32)indexData);
            mIndexData = NULL;
            mIndexDataSize = 0;
            mIndexDataCapacity = 0;
        }
        PhotoStateTable* stateTable = mStateTable;
        if (stateTable) {
            nn::fnd::IAllocator* allocator4 = mAllocator->mAllocator;
            vcall<void>(allocator4, 0x4, (s32)stateTable);
            mStateTable = NULL;
            mStateTableSize = 0;
        }
        PhotoRef* refs = mRefs;
        if (refs) {
            s32 maxPhotoNum = mMaxPhotoNum;
            PhotoAllocator* allocator5 = mAllocator;
            if (maxPhotoNum != 0) {
                s32 v7 = maxPhotoNum & 1;
                while ((u32)v7 < (u32)maxPhotoNum) {
                    v7 += 2;
                }
            }
            nn::fnd::IAllocator* allocator6 = allocator5->mAllocator;
            vcall<void>(allocator6, 0x4, (s32)refs);
            mRefs = NULL;
        }
        mAllocator = NULL;
        mMaxPhotoNum = 0;
        mArchiveType = 2;
    }
}

PhotoArchiveCache::PhotoArchiveCache()
{
    mAllocator = NULL;
    mArchiveType = 2;
    mMaxPhotoNum = 0;
    mRefs = NULL;
    mStateTable = NULL;
    mStateTableSize = 0;
    mInfoData = NULL;
    mInfoDataSize = 0;
    mInfoDataCapacity = 0;
    mIndexData = NULL;
    mIndexDataSize = 0;
    mIndexDataCapacity = 0;
}

PhotoArchiveCache::~PhotoArchiveCache()
{
    finalize();
}
