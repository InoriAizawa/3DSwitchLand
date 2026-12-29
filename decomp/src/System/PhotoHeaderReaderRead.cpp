#include "System/PhotoDatabase.hpp"
#include "System/PhotoError.hpp"
#include "System/PhotoFileReader.hpp"
#include "System/PhotoHeaderReader.hpp"
#include "System/PhotoPath.hpp"
#include "Types.hpp"

PhotoError PhotoHeaderReader::readHeader()
{
    char16 path[0x2C];
    rp::makePhotoPath(path, 0x2C, mArchiveType, mPhotoInfo, mIsTwl);
    u8 archiveType = mArchiveType;
    if (rp::getPhotoFileSize(archiveType, path, NULL) <= mFileSizeLimit) {
        ((PhotoFileReader*)this)->PhotoFileReader::read(archiveType, path);
    }
    return mError;
}
