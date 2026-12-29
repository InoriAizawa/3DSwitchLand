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
