#pragma once

#include "Types.hpp"

struct S_002CB4A8_0;
namespace nw { namespace font { namespace internal { class CmdCache; } } }
namespace nw { namespace lyt { class QuadIndices; } }

// GPU commands made once and sent again and again.
// 0x10 bytes, as far as is known
class nw::font::internal::CmdCache
{
public:
    CmdCache(); // 002984B4
    void addToCommandList(); // 00288268
    void init(void* buffer, u32 size, bool isCopied); // 00298458
    void align(u32 alignment); // 00298484
    void append(void* data, u32 size, s32 a3); // 002284A8

    u32* mBuffer; // 0
    u32 mSize; // 4
    u32 mCapacity; // 8
    bool mIsCopied; // C
    u8 unkD[0x3];
};

// 0x10 bytes, as far as is known
struct S_002CB4A8_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
class nw::lyt::QuadIndices
{
public:
    f32 mMtxIndex; // 0
    f32 mRectIndex; // 4
    f32 mTexCoordIndex; // 8
    f32 mColorIndex; // C
};

void memClear(void* dest, u32 size); // 0028840C
namespace nw { namespace lyt { u32* getDrawQuadCommand(); } } // 0034386C

extern u8 data_003AED38[];
extern u8 data_003AEEE0[];
extern char16 sPhotoPrivateDirectoryPathSdmc[46];
