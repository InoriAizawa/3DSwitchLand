#include "System/PhotoPictureWriterWrite.hpp"

#include "System/PhotoCreateDirectories.hpp"
#include "System/PhotoError.hpp"
#include "System/PhotoFileWriter.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoPictureWriter.hpp"
#include "Types.hpp"

PhotoError PhotoPictureWriter::writePicture()
{
    s32 path[22];
    s32 directoryPath[15];
    rp::makePhotoDirectoryPath((const char16*)directoryPath, 0x1E, mArchiveType, mPhotoInfo, mIsTwl);
    rp::makePhotoPath((const char16*)path, 0x2C, mArchiveType, mPhotoInfo, mIsTwl);
    PhotoError error = rp::createPhotoDirectories(mArchiveType, (const char16*)directoryPath, NULL);
    if (error == cPhotoError_None) {
        PhotoFileWriter::write(mArchiveType, (const char16*)path, mData, mSize);
        error = mError;
    }
    return error;
}
