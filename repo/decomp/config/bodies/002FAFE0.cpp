s32 PhotoDatabase::addPhoto(s32 archiveType, s32 fileType, void* data, u32 dataSize, void* jpegData, u32 jpegSize, PhotoAttribute* attribute, DcfNumber* number, PhotoKey* outKey)
{
    DcfNumber dcfNumber;
    s32 photoKey[2];
    s32 addResult;
    ((PhotoKey*)photoKey)->clear();
    s32 cacheBase = (s32)((u8*)this + archiveType * 72);
    if (((PhotoArchiveCache*)(cacheBase + 8))->isInitialized()) {
        if (((PhotoArchiveCache*)(cacheBase + 8))->isInitialized() && mIsBroken[archiveType]) return -1;
        if (rp::isPhotoInfoCacheReadOnly(archiveType)) return 0xD;
        if (!number) {
            addResult = addEntry(((PhotoKey*)photoKey), archiveType, &attribute->mTakenTime, fileType, attribute, dataSize);
        } else {
            s32 index = ((PhotoArchiveCache*)(cacheBase + 8))->addEntryWithNumber(archiveType, fileType, number);
            if (index < 0) {
                addResult = 3;
            } else {
                PhotoRef* ref = ((PhotoArchiveCache*)(cacheBase + 8))->getRef(index);
                ref->getInfo()->mNoteTime = attribute->mTakenTime;
                ref->getInfo()->mFileSize = dataSize;
                ref->setAttribute(attribute, fileType);
                ((PhotoKey*)photoKey)->setIndex(index);
                field<s32>(&dcfNumber, 0x0) = ref->getInfo()->getNumber();
                ((PhotoKey*)photoKey)->setDcfNumber(dcfNumber);
                ((PhotoKey*)photoKey)->setArchiveType(archiveType);
                ((PhotoKey*)photoKey)->setType(fileType);
                ((PhotoKey*)photoKey)->setDay(rp::calcPhotoDay((nn::fnd::DateTime*)attribute));
                addResult = 0;
            }
        }
        if (addResult == 0) {
            insertKey(&mKeys, ((PhotoKey*)photoKey));
            s32 error = save(archiveType);
            if (error == cPhotoError_None) {
                if (data && (s32)dataSize != 0) {
                    PhotoRef* photoRef = NULL;
                    s32 archiveType2 = ((PhotoKey*)photoKey)->getArchiveType();
                    PhotoRef* ref3 = mCaches[archiveType2].getRef(((PhotoKey*)photoKey)->getIndex());
                    if (ref3->getConstInfo()->isUsed()) photoRef = ref3;
                    error = rp::writePhoto(archiveType, photoRef->getInfo(), data, dataSize, jpegData, jpegSize);
                    if (error != cPhotoError_None) goto L9B;
                }
                if (outKey) *outKey = (*(PhotoKey*)photoKey);
                return error;
            }
        L9B:;
            deletePhoto(((PhotoKey*)photoKey));
            return error;
        }
    } else {
        addResult = 1;
    }
    return addResult;
}
