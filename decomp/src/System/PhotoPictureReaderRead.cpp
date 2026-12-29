#include "System/PhotoError.hpp"
#include "System/PhotoFileReader.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoPictureReader.hpp"
#include "Types.hpp"

PhotoError PhotoPictureReader::readPicture()
{
    s32 path[22];
    rp::makePhotoPath((const char16*)path, 0x2C, mArchiveType, mPhotoInfo, mIsTwl);
    PhotoFileReader::read(mArchiveType, (const char16*)path);
    return mError;
}
