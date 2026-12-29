PhotoError rp::deletePhoto(s32 archiveType, PhotoInfo* photoInfo, bool isTwl, bool isDeleteEmptyDirectory)
{
    DcfNumber dcfNumber;
    s32 jpegPath[22];
    s32 b84[24];
    s32 error = 1;
    if (photoInfo->getFileType() != 1 && photoInfo->getFileType() != 3) {
        if (photoInfo->getFileType() != 2) return (PhotoError)error;
        s32 rootLength = rp::makePhotoRootPath((const char16*)((s32)b84 + 8), 0x2C, archiveType, isTwl);
        wcscpy((const char16*)((s32)b84 + (rootLength << 1) + 8), L"/");
        s32 directoryEnd = rootLength + photoInfo->copyDirectoryName((const char16*)((s32)b84 + (rootLength + 1) * 2 + 8)) + 1;
        wcscpy((const char16*)((s32)b84 + (directoryEnd << 1) + 8), L"/");
        const char16* fileName = (const char16*)((s32)b84 + (directoryEnd + 1) * 2 + 8);
        s32 fileNameLength = photoInfo->copyFileName(fileName);
        ((char16*)fileName)[fileNameLength] = 0x2E;
        photoInfo->copyExtension(&fileName[fileNameLength + 1]);
        error = rp::deletePhotoFile(archiveType, (const char16*)((s32)b84 + 8));
        if (archiveType == 1) {
            memcpy((void*)((s32)b84 + 16), photoInfo, 0x50);
            if (!isTwl) {
                ((PhotoInfo*)((s32)b84 + 16))->setDirectoryNumber((u16)((PhotoInfo*)((s32)b84 + 16))->getNumber() + 0x64);
            } else {
                field<s32>(&dcfNumber, 0x0) = ((PhotoInfo*)((s32)b84 + 16))->getNumber();
                ((PhotoInfo*)((s32)b84 + 16))->setDirectory(&dcfNumber, isTwl);
            }
            ((PhotoInfo*)((s32)b84 + 16))->setExtensionByType(1);
            s32 jpegRootLength = rp::makePhotoRootPath((const char16*)jpegPath, 0x2C, archiveType, isTwl);
            wcscpy((const char16*)((s32)jpegPath + (jpegRootLength << 1)), L"/");
            s32 jpegDirectoryEnd = jpegRootLength + ((PhotoInfo*)((s32)b84 + 16))->copyDirectoryName((const char16*)((s32)jpegPath + (jpegRootLength + 1) * 2)) + 1;
            wcscpy((const char16*)((s32)jpegPath + (jpegDirectoryEnd << 1)), L"/");
            const char16* jpegFileName = (const char16*)((s32)jpegPath + (jpegDirectoryEnd + 1) * 2);
            s32 jpegFileNameLength = ((PhotoInfo*)((s32)b84 + 16))->copyFileName(jpegFileName);
            ((char16*)jpegFileName)[jpegFileNameLength] = 0x2E;
            ((PhotoInfo*)((s32)b84 + 16))->copyExtension(&jpegFileName[jpegFileNameLength + 1]);
            rp::deletePhotoFile(archiveType, (const char16*)jpegPath);
        }
        if (error != 0 || !isDeleteEmptyDirectory) return (PhotoError)error;
        s32 v32 = rp::makePhotoRootPath((const char16*)((s32)b84 + 0x24), 0x1E, archiveType, isTwl);
        wcscpy((const char16*)((s32)b84 + (v32 << 1) + 0x24), L"/");
        photoInfo->copyDirectoryName((const char16*)((s32)b84 + (v32 + 1) * 2 + 0x24));
        s32 isExistEntry = 0;
        ((PhotoDirectoryReader*)b84)->open(rp::getPhotoAllocator(), archiveType, (const char16*)((s32)b84 + 0x24), 0x3E8);
        if (field<u8>(b84, 0x4) != 0 && ((PhotoDirectoryReader*)b84)->readNext()) isExistEntry = 1;
        ((PhotoDirectoryReader*)b84)->close();
        if (isExistEntry == 0) rp::deletePhotoDirectory(archiveType, (const char16*)((s32)b84 + 0x24));
        rp::makePhotoRootPath((const char16*)((s32)b84 + 0x34), 0x15, archiveType, isTwl);
        s32 isExistRootEntry = 0;
        ((PhotoDirectoryReader*)((s32)b84 + 16))->open(rp::getPhotoAllocator(), archiveType, (const char16*)((s32)b84 + 0x34), 0x3E8);
        if (field<u8>(b84, 0x14) != 0 && ((PhotoDirectoryReader*)((s32)b84 + 16))->readNext()) isExistRootEntry = 1;
        ((PhotoDirectoryReader*)((s32)b84 + 16))->close();
        if (isExistRootEntry != 0) return (PhotoError)error;
    } else {
        s32 rootLength2 = rp::makePhotoRootPath((const char16*)((s32)b84 + 8), 0x2C, archiveType, isTwl);
        wcscpy((const char16*)((s32)b84 + (rootLength2 << 1) + 8), L"/");
        s32 directoryEnd2 = rootLength2 + photoInfo->copyDirectoryName((const char16*)((s32)b84 + (rootLength2 + 1) * 2 + 8)) + 1;
        wcscpy((const char16*)((s32)b84 + (directoryEnd2 << 1) + 8), L"/");
        const char16* fileName2 = (const char16*)((s32)b84 + (directoryEnd2 + 1) * 2 + 8);
        s32 fileNameLength2 = photoInfo->copyFileName(fileName2);
        ((char16*)fileName2)[fileNameLength2] = 0x2E;
        photoInfo->copyExtension(&fileName2[fileNameLength2 + 1]);
        error = rp::deletePhotoFile(archiveType, (const char16*)((s32)b84 + 8));
        if (error != 0 || !isDeleteEmptyDirectory) return (PhotoError)error;
        s32 v60 = rp::makePhotoRootPath((const char16*)((s32)b84 + 0x24), 0x1E, archiveType, isTwl);
        wcscpy((const char16*)((s32)b84 + (v60 << 1) + 0x24), L"/");
        photoInfo->copyDirectoryName((const char16*)((s32)b84 + (v60 + 1) * 2 + 0x24));
        s32 isExistEntry2 = 0;
        ((PhotoDirectoryReader*)b84)->open(rp::getPhotoAllocator(), archiveType, (const char16*)((s32)b84 + 0x24), 0x3E8);
        if (field<u8>(b84, 0x4) != 0 && ((PhotoDirectoryReader*)b84)->readNext()) isExistEntry2 = 1;
        ((PhotoDirectoryReader*)b84)->close();
        if (isExistEntry2 == 0) rp::deletePhotoDirectory(archiveType, (const char16*)((s32)b84 + 0x24));
        rp::makePhotoRootPath((const char16*)((s32)b84 + 0x34), 0x15, archiveType, isTwl);
        s32 isExistRootEntry2 = 0;
        ((PhotoDirectoryReader*)((s32)b84 + 16))->open(rp::getPhotoAllocator(), archiveType, (const char16*)((s32)b84 + 0x34), 0x3E8);
        if (field<u8>(b84, 0x14) != 0 && ((PhotoDirectoryReader*)((s32)b84 + 16))->readNext()) isExistRootEntry2 = 1;
        ((PhotoDirectoryReader*)((s32)b84 + 16))->close();
        if (isExistRootEntry2 != 0) return (PhotoError)error;
    }
    rp::deletePhotoDirectory(archiveType, (const char16*)((s32)b84 + 0x34));
    return (PhotoError)error;
}
