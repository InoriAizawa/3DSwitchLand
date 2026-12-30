#pragma once

#include "Types.hpp"

struct S_002B5DC0;
struct S_002B5DC0_0;
struct S_002B5F14_0;
struct S_002B6098_0;
struct S_002B6358_34;
namespace nw { namespace lyt { class ResHermiteKey; } }
namespace nw { namespace lyt { class TexMap; } }

// 0x4 bytes, as far as is known
struct S_002B5DC0
{
    S_002B5DC0_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_002B5DC0_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x34 bytes, as far as is known
struct S_002B5F14_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
    s32 unk30; // 30
};

// 0x1c bytes, as far as is known
struct S_002B6098_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x20 bytes, as far as is known
struct S_002B6358_34
{
    s32 unk0; // 0
    u8 unk4[0x1c];
};

// A texture as a material uses it. mFlags: wrap modes in bits 0 and 2, filters in 4 and 7, the format from 8 on; the last three fields are what the GPU's registers get.
// 0x20 bytes, as far as is known
class nw::lyt::TexMap
{
public:
    TexMap(); // 002B8898
    void updateRegisterValues(); // 0022CE98

    u32 mTextureObject; // 0
    u32 mPhysicalAddress; // 4
    u16 mWidth; // 8
    u16 mHeight; // A
    u16 mTextureWidth; // C
    u16 mTextureHeight; // E
    u32 mFlags; // 10
    u32 mTextureParam; // 14
    u32 mTextureSize; // 18
    u32 mHardwareFormat; // 1C
};

namespace nw { namespace lyt { f32 calcHermiteValue(nw::lyt::ResHermiteKey* keys, s32 keyNum, f32 frame); } } // 0022D018
