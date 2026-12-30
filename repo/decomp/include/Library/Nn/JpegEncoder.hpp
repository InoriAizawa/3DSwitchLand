#pragma once

#include "Library/Nn/JpegPixelFormat.hpp"
#include "Types.hpp"

struct S_00238158;
struct S_00238388;
struct S_00238388_;
struct S_00238574;
struct S_002387CC;
struct S_002387CC_;
struct S_002387CC__364;
struct S_00238968;
struct S_00238B8C;
struct S_00238B8C_;
struct S_00238D1C;
struct S_00238E20;
struct S_00238E20_;
struct S_00239038;
namespace nn { namespace jpeg { class EncoderComponent; } }

// 0x374 bytes, as far as is known
struct S_00238158
{
    u16 unk0; // 0
    u8 unk2[0xe];
    u16 unk10; // 10
    u8 unk12[0x2f6];
    s32 unk308; // 308
    u8 unk30C[0x64];
    s32 unk370; // 370
};

// 0x32c bytes, as far as is known
struct S_00238388_
{
    u8 unk0[0x308];
    s32 unk308; // 308
    u8 unk30C[0x1c];
    s32 unk328; // 328
};

// 0x82 bytes, as far as is known
struct S_00238388
{
    u16 unk0; // 0
    u8 unk2[0x7e];
    u16 unk80; // 80
};

// 0x32c bytes, as far as is known
struct S_00238574
{
    u16 unk0; // 0
    u8 unk2[0xe];
    u16 unk10; // 10
    u8 unk12[0x2f6];
    s32 unk308; // 308
    u8 unk30C[0x1c];
    s32 unk328; // 328
};

// 0x368 bytes, as far as is known
struct S_002387CC_
{
    u8 unk0[0x308];
    s32 unk308; // 308
    u8 unk30C[0x58];
    s32 unk364; // 364
};

// 0x82 bytes, as far as is known
struct S_002387CC
{
    u16 unk0; // 0
    u8 unk2[0x7e];
    u16 unk80; // 80
};

// 0x36c bytes, as far as is known
struct S_00238968
{
    u16 unk0; // 0
    u8 unk2[0xe];
    u16 unk10; // 10
    u8 unk12[0x2f6];
    s32 unk308; // 308
    u8 unk30C[0x5c];
    s32 unk368; // 368
};

// 0x370 bytes, as far as is known
struct S_00238B8C_
{
    u8 unk0[0x308];
    s32 unk308; // 308
    u8 unk30C[0x60];
    s32 unk36C; // 36C
};

// 0x82 bytes, as far as is known
struct S_00238B8C
{
    u16 unk0; // 0
    u8 unk2[0x7e];
    u16 unk80; // 80
};

// 0x374 bytes, as far as is known
struct S_00238D1C
{
    u16 unk0; // 0
    u8 unk2[0xe];
    u16 unk10; // 10
    u8 unk12[0x2f6];
    s32 unk308; // 308
    u8 unk30C[0x64];
    s32 unk370; // 370
};

// 0x4 bytes, as far as is known
struct S_00239038
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_002387CC__364
{
    u8 unk0[0x18];
};

// 0x10 bytes, as far as is known
struct S_00238E20
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_00238E20_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

namespace nn { namespace jpeg { void transformBlock(s16* block, u16* scales, nn::jpeg::EncoderComponent* component); } } // 00238E20
namespace nn { namespace jpeg { s32 calcPictureSize(s32 width, s32 height, JpegPixelFormat format); } } // 002396E8
