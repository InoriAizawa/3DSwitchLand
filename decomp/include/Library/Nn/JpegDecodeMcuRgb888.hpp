#pragma once

#include "Types.hpp"

struct S_00234BE0;
struct S_00234CF0;
struct S_00234DE4;
struct S_00234F34;
struct S_0023503C;
struct S_00235198;
struct S_00235270;
struct S_00235338;
struct S_002353FC;
struct S_0023550C;
struct S_00235608;
struct S_00235718;
struct S_0023580C;
struct S_00235948;
struct S_00235A24;
struct S_00235AF4;
struct S_00235BCC;
struct S_00235CDC;
struct S_00235DBC;
struct S_00235E84;
struct S_00235F48;
namespace nn { namespace jpeg { class EncodedTag; } }
namespace nn { namespace jpeg { class ExifJpegEncoder; } }
namespace nn { namespace jpeg { class IfdInfo; } }
namespace nn { namespace jpeg { class Rational; } }

// 0x7c bytes, as far as is known
struct S_00234BE0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x60];
    s32 unk78; // 78
};

// 0x7c bytes, as far as is known
struct S_00234CF0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x60];
    s32 unk78; // 78
};

// 0x7c bytes, as far as is known
struct S_00234DE4
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x60];
    s32 unk78; // 78
};

// 0x7c bytes, as far as is known
struct S_00234F34
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x60];
    s32 unk78; // 78
};

// 0x7c bytes, as far as is known
struct S_0023503C
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x60];
    s32 unk78; // 78
};

// 0x80 bytes, as far as is known
struct S_00235198
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x80 bytes, as far as is known
struct S_00235270
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x80 bytes, as far as is known
struct S_00235338
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x80 bytes, as far as is known
struct S_002353FC
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x80 bytes, as far as is known
struct S_0023550C
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x80 bytes, as far as is known
struct S_00235608
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x80 bytes, as far as is known
struct S_00235718
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x80 bytes, as far as is known
struct S_0023580C
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x7c bytes, as far as is known
struct S_00235948
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x60];
    s32 unk78; // 78
};

// 0x7c bytes, as far as is known
struct S_00235A24
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x60];
    s32 unk78; // 78
};

// 0x7c bytes, as far as is known
struct S_00235AF4
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x60];
    s32 unk78; // 78
};

// 0x7c bytes, as far as is known
struct S_00235BCC
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x60];
    s32 unk78; // 78
};

// 0x80 bytes, as far as is known
struct S_00235CDC
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x80 bytes, as far as is known
struct S_00235DBC
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x80 bytes, as far as is known
struct S_00235E84
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// 0x80 bytes, as far as is known
struct S_00235F48
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x64];
    s32 unk7C; // 7C
};

// A fraction, as Exif has them.
// 0x8 bytes, as far as is known
class nn::jpeg::Rational
{
public:
    s32 mNumerator; // 0
    s32 mDenominator; // 4
};

namespace nn { namespace jpeg { void readRational(nn::jpeg::Rational* value, nn::jpeg::Rational* source, bool isLittleEndian); } } // 00236054
namespace nn { namespace jpeg { s32 writeIfds(u8* output, u8* tiffHeader, bool isLittleEndian, nn::jpeg::EncodedTag* tags, nn::jpeg::IfdInfo* ifds, u8* ifdEnds, s32 firstTag, s32 lastTag, nn::jpeg::ExifJpegEncoder* encoder); } } // 002360A4
