#pragma once

#include "Types.hpp"

struct S_002CB8BC_0;
struct S_002CB8F4_0;
struct S_002CB960_0;
struct S_002CB974_0;
namespace nw { namespace font { class CharStrmReader; } }
namespace nw { namespace font { class Font; } }

// 0xc bytes, as far as is known
class nw::font::CharStrmReader
{
public:
    void initialize(nw::font::Font* font); // 00343C6C
    u16 readNextCharSjis(); // 002CB8BC
    u16 readNextCharUtf8(); // 002CB8F4
    u16 readNextCharUtf16(); // 002CB960
    u16 readNextCharCp1252(); // 002CB974

    u16* mCharStrm; // 0
    s32 mReadFunc; // 4
    s32 mReadFuncAdjust; // 8
};

// 0x4 bytes, as far as is known
struct S_002CB8BC_0
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_002CB8F4_0
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3[0x1];
};

// 0x4 bytes, as far as is known
struct S_002CB960_0
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_002CB974_0
{
    u8 unk0; // 0
    u8 unk1[0x3];
};
