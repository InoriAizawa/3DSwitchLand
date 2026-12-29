#pragma once

#include "Library/Sead/Decompressor.hpp"
#include "Types.hpp"

struct S_0022249C_14;
struct S_002DDD10_0;
struct S_002DDD10__;
struct S_002DDD10___;
namespace sead { class Resource; }
namespace sead { class ResourceLoadArg; }
namespace sead { class SZSDecompContext; }
namespace sead { class SZSDecompressor; }

// 0x14 bytes, as far as is known
class sead::SZSDecompContext
{
public:
    u8* mDest; // 0
    s32 mDestCount; // 4
    s32 mForceDestCount; // 8
    u8 mFlagMask; // C
    u8 mFlags; // D
    u8 mPackHigh; // E
    u8 mStep; // F
    u16 mLzOffset; // 10
    u8 mHeaderSize; // 12
    u8 unk13[0x1];
};

// 0x14 bytes, as far as is known
struct S_0022249C_14
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_002DDD10_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002DDD10__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002DDD10___
{
    s32 unk0; // 0
};

// 0x54 bytes, as far as is known
class sead::SZSDecompressor : public sead::Decompressor
{
public:
    SZSDecompressor();
    ~SZSDecompressor(); // 002DE230
    virtual u8* tryDecompFromDevice(const sead::ResourceLoadArg& loadArg, sead::Resource* resource, u32* outSize, u32* outAllocSize, bool* outAllocated); // 002DDD10 v08
    static s32 decomp(u8* dst, u8* src); // 0010C474
    static s32 streamDecomp(sead::SZSDecompContext* context, u8* src, u32 length); // 0022249C

    u8 unk2C[0x20];
    u32 mWorkSize; // 4C
    u8* mWorkBuffer; // 50
};
