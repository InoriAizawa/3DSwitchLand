#pragma once

#include "System/PhotoWriteState.hpp"
#include "Types.hpp"

class PhotoData;
class PhotoWriter;
namespace al { class AsyncFunctorThread; }

// Writes one of the game's 3D pictures as a photo to the SD card, on a thread of its own.
// 0x28 bytes, as far as is known
class PhotoWriter
{
public:
    PhotoWriter(); // 0011B990
    void loadPhoto(s32 index, const char* objectName); // 0011B688
    PhotoWriteState updateState(); // 0011B750
    bool isWriting(); // 0011B5B4
    void startWrite(s32 index); // 0011B5C8
    void finalize(); // 001ECB58
    void write(); // 0011B7F8
    void createPhotos(s32 num); // 0028D1C0
    void createThread(); // 0011B5FC
    void showError(const u8& error); // 003264EC

    u8 unk0[0x4];
    u8* mWorkBuffer; // 4
    al::AsyncFunctorThread* mThread; // 8
    PhotoWriteState mState; // C
    u8 unkD[0x3];
    s32 mError; // 10
    s32 mPhotoIndex; // 14
    s32 mPhotoNum; // 18
    PhotoData* mPhotos; // 1C
    bool mIsErrorShown; // 20
    bool mIsSleepDisabled; // 21
    u8 unk22[0x2];
    s32* mSdCardEvent; // 24
};

// 0x8 bytes, as far as is known
class PhotoData
{
public:
    void* mLeft; // 0
    void* mRight; // 4
};
