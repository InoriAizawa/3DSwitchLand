#pragma once

#include "Types.hpp"

struct S_00296A70;
struct S_00296A70_;
struct S_00296A70__;
struct S_00296B2C;
struct S_00296B2C_;
struct S_00296BBC;
struct S_00296BBC_;

// 0x8 bytes, as far as is known
struct S_00296A70
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00296A70_
{
    s8 unk0; // 0
    u8 unk1[0x3];
    s8 unk4; // 4
    u8 unk5[0x3];
};

// 0x4 bytes, as far as is known
struct S_00296A70__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00296B2C_
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_00296B2C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0xc];
};

// 0x4 bytes, as far as is known
struct S_00296BBC_
{
    s32 unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_00296BBC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

namespace nn { namespace applet { s32 sendScreensToLibraryApplet(s32 appletId); } } // 0029694C
namespace nn { namespace applet { bool getAppletInfo(s32 appletId, u64* programId, u8* mediaType, u8* isRegistered, u8* isLoaded, s32* attributes); } } // 00296A70
namespace nn { namespace applet { void copyBlock16Bit(s32 out, s32 in, s32 stride, s32* pixelOffsets); } } // 00296B2C
namespace nn { namespace applet { void copyBlock24Bit(s32 out, s32 in, s32 stride, s32* pixelOffsets); } } // 00296BBC
