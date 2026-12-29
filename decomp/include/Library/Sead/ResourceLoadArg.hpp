#pragma once

#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_002E3644_0;
struct S_002E3644___0;
struct S_002E372C_0;
namespace sead { class FileDevice; }
namespace sead { class FileLoadArg; }
namespace sead { class ResourceLoadArg; }
namespace sead { class ResourceMgr; }

// 0x2c bytes, as far as is known
class sead::ResourceLoadArg
{
public:
    sead::SafeString mPath; // 0
    sead::Heap* mInstanceHeap; // 8
    sead::Heap* mLoadDataHeap; // C
    s32 mInstanceAlignment; // 10
    s32 mLoadDataAlignment; // 14
    u8* mLoadDataBuffer; // 18
    u32 mLoadDataBufferSize; // 1C
    u8 unk20[0x4];
    sead::FileDevice* mDevice; // 24
    s32 mDivSize; // 28
};

// 0xc bytes, as far as is known
struct S_002E3644___0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_002E3644_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0xc];
    s32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_002E372C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x8];
    s32 unk10; // 10
    s32 unk14; // 14
};

// What to load and where to; from mReadSize on it says how that went.
// 0x28 bytes, as far as is known
class sead::FileLoadArg
{
public:
    sead::SafeString mPath; // 0
    u8* mBuffer; // 8
    u32 mBufferSize; // C
    sead::Heap* mHeap; // 10
    s32 mAlignment; // 14
    s32 mDivSize; // 18
    u32 mReadSize; // 1C
    u32 mRoundupSize; // 20
    bool mNeedsUnload; // 24
    u8 unk25[0x3];
};

extern sead::ResourceMgr* sResourceMgr;
