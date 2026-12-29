bool rp::findFreeDcfNumberInternal(DcfNumber* outNumber, DcfNumber* start)
{
    s32 fileNumber2;
    s32 fileNumber;
    s32 photoDirectoryReader[9];
    s32 directoryPath[15];
    s32 rootPath[11];
    s32 usedFilesTwl[4];
    s32 usedFiles[4];
    DcfNumber directoryNumber;
    DcfNumber current;
    PhotoDirectoryFlags photoDirectoryFlags2;
    PhotoDirectoryFlags photoDirectoryFlags;
    PhotoArchiveTwl* sPhotoArchiveTwl4;
    s32 fileIndex;
    PhotoAllocator* photoAllocator;
    s32 isExistTwl = 0;
    rp::makePhotoRootPath((const char16*)rootPath, 0x15, isExistTwl, isExistTwl);
    s32 isExist = rp::isExistPhotoDirectory(0, (const char16*)rootPath);
    PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
    s32 isTwlMounted = sPhotoArchiveTwl2->isMounted();
    if (isTwlMounted != 0) {
        rp::makePhotoRootPath((const char16*)rootPath, 0x15, 0, true);
        isExistTwl = rp::isExistPhotoDirectory(0, (const char16*)rootPath);
    }
    if ((isExist | isExistTwl) != 0) {
        __aeabi_memclr(&photoDirectoryFlags, 0xE2);
        __aeabi_memclr(&photoDirectoryFlags2, 0xE2);
        rp::collectPhotoDirectories(&photoDirectoryFlags, 0, false);
        PhotoArchiveTwl* sPhotoArchiveTwl3 = sPhotoArchiveTwl;
        s32 isTwlMounted2 = sPhotoArchiveTwl3->isMounted();
        if (isTwlMounted2 != 0) rp::collectPhotoDirectories(&photoDirectoryFlags2, 0, true);
        s32 isFirst = 1;
        current.mDirectoryIndex = start->mDirectoryIndex;
        s32 one = isFirst;
        current.mFileIndex = start->mFileIndex;
        for (;;) {
            u16 directoryIndex = current.mDirectoryIndex;
            s32 v23 = directoryIndex + (directoryIndex >> 0x1F >> 0x1D);
            s32 directoryMask = lsl(one, directoryIndex - (v23 & ~7));
            u8 isUsed = photoDirectoryFlags2.mIsUsed[(v23 >> 3)];
            s32 v25 = photoDirectoryFlags.mIsUsed[(v23 >> 3)] & directoryMask;
            s32 v26 = v25;
            if (v26 != 0) v25 = 1;
            s32 isTwlUsed = isUsed & directoryMask;
            if (isTwlUsed != 0) isTwlUsed = 1;
            s32 isUsable = v25 ^ 1;
            s32 isTwlUnused = isTwlUsed ^ 1;
            if (isUsable == 0 && (photoDirectoryFlags.mIsOwn[(v23 >> 3)] & directoryMask) != 0) isUsable = 1;
            if (isTwlUnused != 0) {
                if ((isUsable & isTwlUnused) == 0) goto L10A;
            } else if ((directoryMask & photoDirectoryFlags2.mIsOwn[(v23 >> 3)]) != 0) {
                if ((isUsable & 1) == 0) goto L10A;
            } else if ((isUsable & isTwlUnused) == 0) {
                goto L10A;
            }
            directoryNumber.clear();
            directoryNumber.setDirectoryIndex(current.mDirectoryIndex);
            __aeabi_memclr(usedFiles, 0xD);
            __aeabi_memclr(usedFilesTwl, 0xD);
            rp::makePhotoDirectoryPath((const char16*)directoryPath, 0x1E, 0, &directoryNumber, false);
            photoAllocator = rp::getPhotoAllocator();
            fileNumber = 0x1770;
            ((PhotoDirectoryReader*)photoDirectoryReader)->open(photoAllocator, 0, (const char16*)directoryPath, fileNumber);
            if (((PhotoDirectoryReader*)photoDirectoryReader)->mIsOpened) {
                while (((PhotoDirectoryReader*)photoDirectoryReader)->readNext()) {
                    if (((PhotoDirectoryReader*)photoDirectoryReader)->isFile()) {
                        const char16* entryName3 = ((PhotoDirectoryReader*)photoDirectoryReader)->getEntryName();
                        s32 nameLength = al::getStringLength(entryName3);
                        if (nameLength >= 8 && (nameLength < 9 || entryName3[8] == 0x2E) && rp::parsePhotoFileNumber(entryName3, &fileNumber)) {
                            s32 usedIndex = fileNumber - 1;
                            if ((u32)usedIndex <= 0x63) {
                                s32 v63 = usedIndex + ((u32)(usedIndex >> 0x1F) >> 0x1D);
                                field<u8>(usedFiles, (v63 >> 3)) = field<u8>(usedFiles, (v63 >> 3)) | lsl(one, usedIndex - (v63 & ~7));
                            }
                        }
                    }
                }
            }
            ((PhotoDirectoryReader*)photoDirectoryReader)->close();
            sPhotoArchiveTwl4 = sPhotoArchiveTwl;
            if (sPhotoArchiveTwl4->isMounted()) {
                rp::makePhotoDirectoryPath((const char16*)directoryPath, 0x1E, 0, &directoryNumber, true);
                PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
                fileNumber2 = 0x1770;
                ((PhotoDirectoryReader*)photoDirectoryReader)->open(photoAllocator2, 0, (const char16*)directoryPath, fileNumber2);
                if (((PhotoDirectoryReader*)photoDirectoryReader)->mIsOpened) {
                    while (((PhotoDirectoryReader*)photoDirectoryReader)->readNext()) {
                        if (((PhotoDirectoryReader*)photoDirectoryReader)->isFile()) {
                            const char16* entryName = ((PhotoDirectoryReader*)photoDirectoryReader)->getEntryName();
                            s32 nameLengthTwl = al::getStringLength(entryName);
                            if (nameLengthTwl >= 8 && (nameLengthTwl < 9 || entryName[8] == 0x2E) && rp::parsePhotoFileNumber(entryName, &fileNumber2)) {
                                s32 usedIndexTwl = fileNumber2 - 1;
                                if ((u32)usedIndexTwl <= 0x63) {
                                    s32 v57 = usedIndexTwl + ((u32)(usedIndexTwl >> 0x1F) >> 0x1D);
                                    field<u8>(usedFilesTwl, (v57 >> 3)) = field<u8>(usedFilesTwl, (v57 >> 3)) | lsl(one, usedIndexTwl - (v57 & ~7));
                                }
                            }
                        }
                    }
                }
                ((PhotoDirectoryReader*)photoDirectoryReader)->close();
            }
            fileIndex = current.mFileIndex;
            if (fileIndex <= 0x63) {
                for (;;) {
                    s32 v47 = fileIndex + ((u32)(fileIndex >> 0x1F) >> 0x1D);
                    s32 fileMask = lsl(one, fileIndex - (v47 & ~7));
                    if ((field<u8>(usedFiles, (v47 >> 3)) & fileMask) == 0 && (fileMask & field<u8>(usedFilesTwl, (v47 >> 3))) == 0) break;
                    fileIndex++;
                    if (fileIndex > 0x63) goto L10A;
                }
                outNumber->setDirectoryIndex(current.mDirectoryIndex);
                outNumber->setFileIndex(fileIndex);
                return true;
            }
        L10A:;
            if (isFirst != 0) {
                isFirst = 0;
            } else if (start->mDirectoryIndex == current.mDirectoryIndex) {
                return false;
            }
            current.nextDirectory();
        }
        outNumber->setDirectoryIndex(current.mDirectoryIndex);
        outNumber->setFileIndex(fileIndex);
    } else {
        outNumber->mDirectoryIndex = start->mDirectoryIndex;
        outNumber->mFileIndex = start->mFileIndex;
    }
    return true;
}
