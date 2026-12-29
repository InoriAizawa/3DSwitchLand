#pragma once

#include "Types.hpp"

class PhotoAllocator;
class PhotoIndexCache;
class PhotoIndexCacheHeader;
class PhotoInfoCache;
class PhotoInfoCacheHeader;
class PhotoJpegEncoder;
struct S_002FB754_A8;
namespace nn { namespace fnd { class IAllocator; } }

// The file pit.bin, in the format of the Nintendo DSi: a time and a number for every photo.
// 0x8 bytes, as far as is known
class PhotoIndexCache
{
public:
    PhotoIndexCache(); // 002FAA88
    bool init(void* buffer, u32 size, s32 entryNum, s32 extraSize); // 0021A9A8
    static s32 calcSize(s32 entryNum, s32 extraSize); // 0021AA84
    void updateCrc(); // 002FAA38
    bool setData(void* data, u32 size); // 002FAA24
    bool isValid(); // 0037397C

    PhotoIndexCacheHeader* mHeader; // 0
    u32 mSize; // 4
};

// The file phtcache.bin: a PhotoInfo for every photo.
// 0x8 bytes, as far as is known
class PhotoInfoCache
{
public:
    PhotoInfoCache(); // 002FAC6C
    bool init(void* buffer, u32 size, s32 entryNum, s32 extraSize); // 0021A8AC
    static s32 calcSize(s32 entryNum, s32 extraSize); // 0021A994
    void updateCrc(); // 002FAC1C
    bool setData(void* data, u32 size); // 002FAC08
    bool isValid(); // 00373B4C

    PhotoInfoCacheHeader* mHeader; // 0
    u32 mSize; // 4
};

// 0x8 bytes, as far as is known
struct S_002FB754_A8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

namespace rp { bool initPhotoDatabase(nn::fnd::IAllocator* allocator, nn::fnd::IAllocator* fileAllocator, bool isUseTwl, bool isUseSdmc, u32 maxFileSize, u8* outTwlError, u8* outSdmcError); } // 002FAA98
namespace rp { void setPhotoAllocators(nn::fnd::IAllocator* allocator, nn::fnd::IAllocator* fileAllocator); } // 002FAC7C
void func_002FACA8(PhotoJpegEncoder* a0, s32 a1); // 002FACA8

extern PhotoAllocator* sPhotoAllocator;
