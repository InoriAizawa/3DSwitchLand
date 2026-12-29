#pragma once

#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "Types.hpp"

class DcfNumber;
class PhotoAttribute;
class PhotoKey;
class PhotoRef;
class PhotoTime;

// The table of PhotoDatabase.
// 0xb0 bytes, as far as is known
class PhotoDatabase
{
public:
    PhotoDatabase(); // 002FBF3C
    virtual ~PhotoDatabase(); // 002FBF98 v00
    s32 save(s32 archiveType); // 0021D330
    s32 saveCache(s32 archiveType, bool isIndexCache, bool isInvalidated); // 0021D44C
    void insertKey(PhotoKeyArray* keys, PhotoKey* key); // 0021D4AC
    s32 findInsertIndex(PhotoKeyArray* keys, PhotoKey* key); // 00373D5C
    void clearArchive(s32 archiveType); // 0021D984
    void init(bool isUseTwl, bool isUseSdmc); // 002FACCC
    s32 addPhotoMpo(s32 archiveType, void* data, u32 dataSize, PhotoAttribute* attribute, PhotoKey* outKey); // 002FAD80
    s32 load(s32 archiveType); // 002FADD4
    s32 addPhoto(s32 archiveType, s32 fileType, void* data, u32 dataSize, void* jpegData, u32 jpegSize, PhotoAttribute* attribute, DcfNumber* number, PhotoKey* outKey); // 002FAFE0
    s32 reset(s32 archiveType); // 002FB280
    s32 rebuild(s32 archiveType); // 002FB2EC
    s32 deletePhoto(PhotoKey* key); // 002FB514
    s32 addEntry(PhotoKey* outKey, s32 archiveType, PhotoTime* noteTime, s32 fileType, PhotoAttribute* attribute, u32 fileSize); // 002FB64C
    s32 removeEntry(s32 archiveType, s32 index, PhotoRef* ref); // 002FB754
    s32 syncWithIndexCache(s32 archiveType); // 002FB864
    PhotoRef* findRef(PhotoKey* key); // 00373CD0
    s32 calcFreeEntryNum(s32 archiveType); // 00373D30
    void finalize(); // 002FBEB4

    bool mIsInitialized; // 4
    bool mIsCanceled; // 5
    bool mIsBroken[2]; // 6
    PhotoArchiveCache mCaches[2]; // 8
    PhotoKeyArray mKeys; // 98
};
