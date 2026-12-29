#pragma once

#include "System/PhotoFaceList.hpp"
#include "System/PhotoTime.hpp"
#include "Types.hpp"

// What a maker note says about a photo, as the database takes it over.
// 0x6c bytes, as far as is known
class PhotoAttribute
{
public:
    void clear(); // 0021DCC8
    bool isParamSet(s32 index); // 00374654
    s32 getParam(s32 index); // 00374668
    void clearParam(s32 index); // 002FF8D8
    void setParam(s32 index, s32 param); // 002FF8FC

    PhotoTime mTakenTime; // 0
    u32 mUniqueId; // 8
    u8 mType; // C
    u8 mFlags; // D
    u8 mCategory; // E
    u8 mParamMask; // F
    s32 mParams[4]; // 10
    u8 unk20[0x4];
    PhotoFace mFaces[4]; // 24
};
