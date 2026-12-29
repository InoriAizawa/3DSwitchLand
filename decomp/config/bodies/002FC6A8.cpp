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
