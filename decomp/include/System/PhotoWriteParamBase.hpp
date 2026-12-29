#pragma once

#include "Types.hpp"

class PhotoMakerNote;
class PhotoWriteParamBase;

// 0x14 bytes, as far as is known
class PhotoWriteParamBase
{
public:
    PhotoWriteParamBase(); // 002FE4A8
    virtual ~PhotoWriteParamBase() {} // v00
    void setUniqueId(u32 uniqueId); // 002FE494

    void* mFirstUserData; // 4
    u32 mFirstUserDataSize; // 8
    PhotoMakerNote* mMakerNote; // C
    bool mIsUniqueIdSet; // 10
    u8 unk11[0x3];
};

namespace rp { u32 getPhotoTransferableId(); } // 003005F0
