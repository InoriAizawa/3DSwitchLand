bool PhotoFileProperty::readFile(s32 archiveType, PhotoInfo* photoInfo, bool isTwl)
{
    s32 reader[16];
    s32 isValid;
    mIsValid = false;
    new (reader) PhotoHeaderReader(rp::getPhotoAllocator(), archiveType, photoInfo, isTwl);
    PhotoError error = ((PhotoHeaderReader*)reader)->readHeader();
    if (error != cPhotoError_None) {
        (((PhotoFileReader*)(PhotoFileReader*)reader))->PhotoFileReader::~PhotoFileReader();
        return false;
    }
    s32 type = photoInfo->getFileType();
    void* data = (void*)field<s32>(reader, 0x14);
    s32 dataSize = field<s32>(reader, 0x18);
    s64 fileSize = ((PhotoFileReader*)reader)->getFileSize();
    mIsValid = false;
    if (type != 1) {
        if (type != 2) {
            isValid = type != 3 ? 0 : 1;
        } else {
            isValid = readMpo(data, dataSize, fileSize);
        }
    } else {
        isValid = readJpg(data, dataSize, fileSize);
    }
    (((PhotoFileReader*)(PhotoFileReader*)reader))->PhotoFileReader::~PhotoFileReader();
    return isValid;
}
