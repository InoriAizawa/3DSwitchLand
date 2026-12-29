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
