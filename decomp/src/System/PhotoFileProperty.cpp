#include "System/PhotoFileProperty.hpp"

#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/FsFileAccess.hpp"
#include "Library/Nn/SharedMemoryBlock.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoArchiveTwl.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoError.hpp"
#include "System/PhotoFileReader.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoHeaderReader.hpp"
#include "System/PhotoJpegReader.hpp"
#include "System/PhotoMpoReader.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPictureWriter.hpp"
#include "System/PhotoTime.hpp"
#include "Types.hpp"

bool PhotoFileProperty::readMpo(void* data, u32 dataSize, s64 fileSize)
{
    PhotoMpoReader reader(data, dataSize);
    mIsValid = false;
    mHasThumbnail = reader.readHeader(true);
    if (mHasThumbnail) {
        if (reader.mShrinkShift > reader.mThumbnailMaxShrinkShift) return false;
        if (reader.mThumbnailMinWidth > reader.getWidth() || reader.getWidth() > reader.mThumbnailMaxWidth) return false;
        if (reader.mThumbnailMinHeight > reader.getHeight() || reader.getHeight() > reader.mThumbnailMaxHeight) return false;
    } else if (fileSize > 0x64000) {
        return false;
    }

    if (!reader.readHeader(false) || reader.mShrinkShift > reader.mMaxShrinkShift) return false;
    if (reader.mMinWidth > reader.getWidth() || reader.getWidth() > reader.mMaxWidth) return false;
    if (reader.mMinHeight > reader.getHeight() || reader.getHeight() > reader.mMaxHeight) return false;
    if (!mHasThumbnail) {
        s32 width = reader.getOriginalWidth();
        s32 height = reader.getOriginalHeight();
        if (width < 160 || width > 1024 || height < 120 || height > 768) return false;
    }

    nn::fnd::DateTime dateTime;
    if (((PhotoJpegReader*)&reader)->getDateTime(&dateTime)) {
        mTakenTime.setByDateTime(&dateTime);
    } else {
        PhotoTime::getMin(&mTakenTime);
    }
    mFileSize = fileSize;
    mIsValid = true;
    return true;
}

bool PhotoFileProperty::readJpg(void* data, u32 dataSize, s64 fileSize)
{
    PhotoJpegReader reader(data, dataSize);
    mIsValid = false;
    mHasThumbnail = reader.readHeader(true);
    if (mHasThumbnail) {
        if (reader.mShrinkShift > reader.mThumbnailMaxShrinkShift) return false;
        if (reader.mThumbnailMinWidth > reader.getWidth() || reader.getWidth() > reader.mThumbnailMaxWidth) return false;
        if (reader.mThumbnailMinHeight > reader.getHeight() || reader.getHeight() > reader.mThumbnailMaxHeight) return false;
    } else if (fileSize > 0x32000) {
        return false;
    }

    if (!reader.readHeader(false) || reader.mShrinkShift > reader.mMaxShrinkShift) return false;
    if (reader.mMinWidth > reader.getWidth() || reader.getWidth() > reader.mMaxWidth) return false;
    if (reader.mMinHeight > reader.getHeight() || reader.getHeight() > reader.mMaxHeight) return false;
    if (!mHasThumbnail) {
        s32 width = reader.getOriginalWidth();
        s32 height = reader.getOriginalHeight();
        if (width < 160 || width > 1024 || height < 120 || height > 768) return false;
    }

    nn::fnd::DateTime dateTime;
    if (reader.getDateTime(&dateTime)) {
        mTakenTime.setByDateTime(&dateTime);
    } else {
        PhotoTime::getMin(&mTakenTime);
    }
    mFileSize = fileSize;
    mIsValid = true;
    return true;
}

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

PhotoFileProperty::PhotoFileProperty()
{
    mIsValid = false;
    field<s32>(this, 0x10) = 0;
    field<s32>(this, 0x14) = 0;
    mHasThumbnail = false;
    mTakenTime.clear();
}

// Deletes the smaller JPG for Nintendo DSi software, too.
PhotoError rp::deletePhotoWithTwl(s32 archiveType, PhotoInfo* photoInfo, bool isDeleteEmptyDirectory)
{
    DcfNumber dcfNumber2;
    PhotoInfo twlInfo;
    DcfNumber dcfNumber;
    PhotoInfo mpoTwlInfo;
    PhotoError error = cPhotoError_NotDone;
    if (photoInfo->getFileType() != 1) {
        if (photoInfo->getFileType() != 2) {
            if (photoInfo->getFileType() == 3) error = rp::deletePhoto(archiveType, photoInfo, false, isDeleteEmptyDirectory);
        } else {
            error = rp::deletePhoto(archiveType, photoInfo, false, isDeleteEmptyDirectory);
            if (archiveType == 0) {
                PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
                if (sPhotoArchiveTwl2->isMounted()) {
                    memcpy(&mpoTwlInfo, photoInfo, 0x50);
                    field<s32>(&dcfNumber, 0x0) = mpoTwlInfo.getNumber();
                    mpoTwlInfo.setDirectory(&dcfNumber, true);
                    mpoTwlInfo.setExtensionByType(1);
                    rp::deletePhoto(archiveType, &mpoTwlInfo, true, isDeleteEmptyDirectory);
                }
            }
        }
    } else {
        error = rp::deletePhoto(archiveType, photoInfo, false, isDeleteEmptyDirectory);
        if (archiveType == 0) {
            PhotoArchiveTwl* sPhotoArchiveTwl3 = sPhotoArchiveTwl;
            if (sPhotoArchiveTwl3->isMounted()) {
                memcpy(&twlInfo, photoInfo, 0x50);
                field<s32>(&dcfNumber2, 0x0) = twlInfo.getNumber();
                twlInfo.setDirectory(&dcfNumber2, true);
                PhotoError twlError = rp::deletePhoto(archiveType, &twlInfo, true, isDeleteEmptyDirectory);
                if (twlError != cPhotoError_None) error = twlError;
            }
        }
    }
    return error;
}

// The JPG goes next to the MPO on the SD card; in the console's own memory it is made smaller for Nintendo DSi software.
PhotoError rp::writePhotoMpo(s32 archiveType, PhotoInfo* photoInfo, void* data, u32 dataSize, void* jpegData, u32 jpegSize)
{
    PhotoInfo deletedInfo;
    s32 jpgWriter[9];
    PhotoInfo jpgInfo;
    s32 twlWriter[9];
    DcfNumber deletedNumber;
    PhotoInfo twlInfo;
    PhotoTime now;
    DcfNumber twlNumber;
    u32 twlSize;
    void* twlData;
    s32 mpoWriter[9];
    s32 mpoReader[27];
    s32 args[] = { (s32)jpegData, jpegSize };
    s32 isJpegMade = 0;
    void* jpeg = (void*)field<s32>(args, 0x0);
    PhotoError error = (PhotoError)isJpegMade;
    s32 v3 = isJpegMade;
    if (!jpeg || field<s32>(args, 0x4) == 0) {
        new (mpoReader) PhotoMpoReader(data, dataSize);
        s32 maxSize = ((PhotoMpoReader*)mpoReader)->calcPictureSizeMax();
        PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
        nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
        void* newJpeg = (void*)vcall<s32>(allocator, 0x0, maxSize, 32);
        jpeg = newJpeg;
        if (!((PhotoMpoReader*)mpoReader)->copyFirstPicture(newJpeg, maxSize, (s32*)((s32)args + 4))) error = cPhotoError_Broken;
        isJpegMade = 1;
        (((PhotoMpoReader*)(PhotoMpoReader*)mpoReader))->PhotoMpoReader::~PhotoMpoReader();
        if (error != cPhotoError_None) goto LA3;
    }
    new (mpoWriter) PhotoPictureWriter(rp::getPhotoFileAllocator(), archiveType, photoInfo, false, data, dataSize);
    error = ((PhotoPictureWriter*)mpoWriter)->writePicture();
    if (error == cPhotoError_None) {
        if (archiveType != 1) {
            if (archiveType == 0) {
                PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
                if (sPhotoArchiveTwl2->isMounted()) {
                    memcpy(&twlInfo, photoInfo, 0x50);
                    field<s32>(&twlNumber, 0x0) = twlInfo.getNumber();
                    twlInfo.setDirectory(&twlNumber, true);
                    twlInfo.setExtensionByType(1);
                    twlData = (void*)v3;
                    s32 v17 = field<s32>(args, 0x4);
                    twlSize = v3;
                    now.setNow();
                    if (rp::createPhotoTwl(&twlData, &twlSize, jpeg, v17, &now)) {
                        PhotoAllocator* photoAllocator2 = rp::getPhotoFileAllocator();
                        new (twlWriter) PhotoPictureWriter(photoAllocator2, archiveType, &twlInfo, true, twlData, twlSize);
                        ((PhotoPictureWriter*)twlWriter)->writePicture();
                    }
                    if (twlData) {
                        PhotoAllocator* photoAllocator3 = rp::getPhotoAllocator();
                        nn::fnd::IAllocator* allocator2 = photoAllocator3->mAllocator;
                        vcall<void>(allocator2, 0x4, (s32)twlData);
                    }
                }
            }
        } else {
            memcpy(&jpgInfo, photoInfo, 0x50);
            jpgInfo.setDirectoryNumber((u16)jpgInfo.getNumber() + 0x64);
            jpgInfo.setExtensionByType(1);
            PhotoAllocator* photoAllocator4 = rp::getPhotoFileAllocator();
            new (jpgWriter) PhotoPictureWriter(photoAllocator4, archiveType, &jpgInfo, false, jpeg, field<s32>(args, 0x4));
            error = ((PhotoPictureWriter*)jpgWriter)->writePicture();
        }
    }
LA3:;
    if (isJpegMade != 0) {
        PhotoAllocator* photoAllocator5 = rp::getPhotoAllocator();
        nn::fnd::IAllocator* allocator3 = photoAllocator5->mAllocator;
        vcall<void>(allocator3, 0x4, (s32)jpeg);
        field<s32>(args, 0x4) = v3;
    }
    if (error != cPhotoError_None) {
        rp::deletePhoto(archiveType, photoInfo, false, true);
        if (archiveType == 0) {
            PhotoArchiveTwl* sPhotoArchiveTwl3 = sPhotoArchiveTwl;
            if (sPhotoArchiveTwl3->isMounted()) {
                memcpy(&deletedInfo, photoInfo, 0x50);
                field<s32>(&deletedNumber, 0x0) = deletedInfo.getNumber();
                deletedInfo.setDirectory(&deletedNumber, true);
                deletedInfo.setExtensionByType(1);
                rp::deletePhoto(archiveType, &deletedInfo, true, true);
            }
        }
    }
    return error;
}
