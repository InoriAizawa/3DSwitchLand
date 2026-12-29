#pragma once

#include "System/PhotoPath.hpp"
#include "Types.hpp"

class DcfNumber;
class PhotoAllocator;
class PhotoArchiveCache;
class PhotoFileFinder;
class PhotoInfo;
class PhotoListUpdater;
class PhotoRef;
struct S_002FC8D8_0;
struct S_002FC8D8_0_0;
struct S_002FC8D8_0_0_0;
struct S_002FC930_0;
struct S_002FC930_0_0;
struct S_002FC998_0;
struct S_002FC998_0_0;
struct S_002FC998_0_0_0;
struct S_002FC9F0_0;
struct S_002FC9F0_0_0;

// 0x8 bytes, as far as is known
struct S_002FC8D8_0_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002FC930_0
{
    S_002FC930_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_002FC998_0_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002FC9F0_0
{
    S_002FC9F0_0_0* unk0; // 0
};

// Keeps the list of photo files in step with what lies on the card, a little of it at a time.
// 0x24 bytes, as far as is known
class PhotoListUpdater
{
public:
    s32 changeState(s32 state); // 0021C638
    void exitWait(); // 002FC684
    void enterWait(); // 002FC688
    void updateWait(); // 002FC698
    void exitCheck(); // 002FC68C
    void enterCheck(); // 002FC69C
    void updateCheck(); // 002FC6A8
    void exitSearchOwn(); // 002FC8D8
    void enterSearchOwn(); // 002FC930
    void updateSearchOwn(); // 002FCA58
    void exitSearchOther(); // 002FC998
    void enterSearchOther(); // 002FC9F0
    void updateSearchOther(); // 002FCCE0
    s32 findPhoto(PhotoInfo* photoInfo); // 00374134

    PhotoAllocator* mAllocator; // 0
    u8 mArchiveType; // 4
    u8 unk5[0x3];
    PhotoFileList mList; // 8
    bool mIsChanged; // 14
    u8 mState; // 15
    u8 unk16[0x2];
    s32 mIndex; // 18
    PhotoFileFinder* mFinder; // 1C
    bool mIsInDirectory; // 20
    u8 unk21[0x3];
};

// 0x4 bytes, as far as is known
struct S_002FC8D8_0
{
    S_002FC8D8_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002FC8D8_0_0
{
    S_002FC8D8_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002FC930_0_0
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002FC998_0
{
    S_002FC998_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002FC998_0_0
{
    S_002FC998_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002FC9F0_0_0
{
    s32* unk0; // 0
};

namespace rp { void syncPhotoCaches(s32 archiveType, PhotoArchiveCache* cache); } // 002FCF68
namespace rp { s32 rebuildPhotoCaches(s32 archiveType, bool isIndexCacheLoaded, bool isInfoCacheLoaded, PhotoArchiveCache* cache); } // 002FD1B8
namespace rp { void rebuildPhotoInfoCache(s32 archiveType, PhotoArchiveCache* cache); } // 002FD23C
namespace rp { void rebuildPhotoIndexCache(s32 archiveType, PhotoArchiveCache* cache); } // 002FD544
namespace rp { void readPhotoInfos(s32 archiveType, PhotoArchiveCache* cache); } // 002FD6D0
namespace rp { void addPhotoIndexEntries(s32 archiveType, PhotoArchiveCache* cache, DcfNumber* directoryNumber); } // 002FD8AC
namespace rp { void addPhotoInfo(s32 archiveType, PhotoArchiveCache* cache, DcfNumber* number, s32 fileType); } // 002FDBF0
namespace rp { void copyPhotoFromTwl(s32 archiveType, PhotoRef* ref); } // 002FDEC4
namespace rp { void copyPhotoMpoToTwl(s32 archiveType, PhotoRef* ref); } // 002FE008
namespace rp { void copyPhotoJpgToTwl(s32 archiveType, PhotoRef* ref); } // 002FE14C
