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
