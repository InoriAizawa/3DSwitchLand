#pragma once

#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoFaceList.hpp"
#include "Types.hpp"

class PhotoJpegReader;

// One photo in the file phtcache.bin: what is known about it, and the faces in it.
// 0x98 bytes, as far as is known
class PhotoInfoEntry : public PhotoInfo
{
public:
    void setByPicture(PhotoJpegReader* reader); // 0021BFA8
    bool setByFile(s32 archiveType, PhotoInfo* photoInfo, bool isTwl); // 00301AB0

    PhotoFace mFaces[4]; // 50
};
