#pragma once

#include "System/Heap.hpp"
#include "System/PhotoDatabaseLoad.hpp"
#include "System/PhotoEncoderSet.hpp"
#include "Types.hpp"

class DcfNumber;
class PhotoAllocator;
class PhotoArchiveCache;
class PhotoIndexCacheHeader;
class PhotoInfoCacheHeader;
class PhotoRef;
struct S_002FF254_0_0;
struct S_002FF254_0_0_0;
namespace nn { namespace fnd { class IAllocator; } }

// What is known about the photos of one archive: the caches phtcache.bin and pit.bin in memory.
// 0x48 bytes, as far as is known
class PhotoArchiveCache
{
public:
    PhotoArchiveCache(); // 002FF344
    ~PhotoArchiveCache(); // 002FF3A8
    s32 saveInfoCache(s32 archiveType, const char16* path, bool isInvalidated); // 0021D154
    s32 saveIndexCache(s32 archiveType, const char16* path, bool isInvalidated); // 002FEE04
    PhotoRef* getRef(s32 index); // 0021D788
    void initStates(); // 0021D900
    bool isInitialized(); // 0021D968
    void initInfoCache(); // 002FF1CC
    void initIndexCache(); // 002FF148
    void init(PhotoAllocator* allocator, s32 maxPhotoNum, s32 archiveType); // 002FE560
    s32 addEntry(s32 archiveType, s32 fileType); // 002FE664
    s32 addEntryWithNumber(s32 archiveType, s32 fileType, DcfNumber* number); // 002FE9C8
    s32 loadIndexCache(s32 archiveType, const char16* path); // 002FEC20
    void setNextNumber(DcfNumber* number); // 002FEF18
    s32 loadInfoCache(s32 archiveType, const char16* path); // 002FEF5C
    void finalize(); // 002FF254
    s32 calcFreeEntryNum(); // 00374488

    PhotoAllocator* mAllocator; // 0
    u8 mArchiveType; // 4
    u8 unk5[0x3];
    s32 mMaxPhotoNum; // 8
    PhotoRef* mRefs; // C
    PhotoStateTable* mStateTable; // 10
    s32 mStateTableSize; // 14
    PhotoStates mStates; // 18
    PhotoInfoCacheHeader* mInfoData; // 20
    s32 mInfoDataSize; // 24
    s32 mInfoDataCapacity; // 28
    PhotoInfoCache mInfoCache; // 2C
    PhotoIndexCacheHeader* mIndexData; // 34
    s32 mIndexDataSize; // 38
    s32 mIndexDataCapacity; // 3C
    PhotoIndexCache mIndexCache; // 40
};

// 0x8 bytes, as far as is known
struct S_002FF254_0_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class nn::fnd::IAllocator
{
public:
    s32* unk0; // 0
    sead::Heap* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002FF254_0_0
{
    S_002FF254_0_0_0* unk0; // 0
};
