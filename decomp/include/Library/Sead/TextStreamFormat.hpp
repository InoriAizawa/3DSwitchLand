#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00221CF8;
struct S_002DE604_0;
struct S_002DE8FC_0;
struct S_002DEB4C_0;
struct S_002DEC1C_0;
struct S_002DECEC_0;
struct S_002DEDBC_0;
struct S_002DEE8C_0;
struct S_002DEF5C_0;
struct S_002F04BC;
struct S_00399B4C;
struct S_0039A358;
struct S_00426020;
struct S_C_003D9F7C_8;
namespace sead { class Mutex; }
namespace sead { class StreamSrc; }
namespace sead { class TextStreamFormat; }

// 0x8 bytes, as far as is known
struct S_002DE604_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_002DE8FC_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_002DEB4C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002DEC1C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002DECEC_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002DEDBC_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002DEE8C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002DEF5C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x80 bytes, as far as is known
struct S_C_003D9F7C_8
{
    u8 unk0[0x7f];
    u8 unk7F; // 7F
};

// 0x4 bytes, as far as is known
struct S_002F04BC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00399B4C
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0039A358
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_00221CF8
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// Reads and writes values as text with a delimiter between them.
// 0x90 bytes, as far as is known
class sead::TextStreamFormat
{
public:
    TextStreamFormat(); // 002DF038
    virtual u8 readU8(sead::StreamSrc* src, s32 endian); // 002DE870 v00
    virtual u16 readU16(sead::StreamSrc* src, s32 endian); // 002DEA24 v04
    virtual u32 readU32(sead::StreamSrc* src, s32 endian) { return 0; } // never called: not in the game, v08
    virtual u64 readU64(sead::StreamSrc* src, s32 endian); // 002DEAB0 v0C
    virtual s8 readS8(sead::StreamSrc* src, s32 endian); // 002DE7E4 v10
    virtual s16 readS16(sead::StreamSrc* src, s32 endian); // 002DE90C v14
    virtual s32 readS32(sead::StreamSrc* src, s32 endian); // 002DE998 v18
    virtual s64 readS64(sead::StreamSrc* src, s32 endian) { return 0; } // never called: not in the game, v1C
    virtual f32 readF32(sead::StreamSrc* src, s32 endian) { return 0.0f; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual u32 readMemBlock(sead::StreamSrc* src, u8* buffer, u32 size); // 002DE538 v2C
    virtual void writeU8(sead::StreamSrc* src, s32 endian, u8 value); // 002DEC1C v30
    virtual void writeU16(sead::StreamSrc* src, s32 endian, u16 value); // 002DEE8C v34
    virtual void writeU32(sead::StreamSrc* src, s32 endian, u32 value) {} // never called: not in the game, v38
    virtual void writeU64(sead::StreamSrc* src, s32 endian, u64 value); // 002DEF5C v3C
    virtual void writeS8(sead::StreamSrc* src, s32 endian, s8 value); // 002DEB4C v40
    virtual void writeS16(sead::StreamSrc* src, s32 endian, s16 value); // 002DECEC v44
    virtual void writeS32(sead::StreamSrc* src, s32 endian, s32 value); // 002DEDBC v48
    virtual void writeS64(sead::StreamSrc* src, s32 endian, s64 value) {} // never called: not in the game, v4C
    virtual void writeF32(sead::StreamSrc* src, s32 endian, f32 value) {} // never called: not in the game, v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual s32 vf58() { return 0; } // never called: not in the game, v58
    virtual void writeMemBlock(sead::StreamSrc* src, u8* buffer, u32 size); // 002DE604 v5C
    virtual s32 vf60() { return 0; } // never called: not in the game, v60
    virtual s32 vf64() { return 0; } // never called: not in the game, v64
    virtual void skip(sead::StreamSrc* src, u32 size); // 002DE7AC v68
    virtual void flush(sead::StreamSrc* src); // 002DE7E0 v6C
    virtual void rewind(sead::StreamSrc* src); // 002DE8FC v70
    void readText_(sead::StreamSrc* src); // 00221D18
    void destruct_(); // 002DF0D0

    sead::FixedSafeString<128> mDelimiter; // 4
};

namespace sead { namespace Base64 { void decode(u8* dst, u32 dstSize, const char* src, u32 srcSize, u32* outSize); } } // 002F04BC
namespace sead { namespace Base64 { void encode(const char* dst, u8* src, u32 size, bool isUrlSafe); } } // 002F06B0
namespace sead { namespace StringUtil { bool tryParseS8(s8* value, const sead::SafeString& string, s32 base); } } // 003995F8
namespace sead { namespace StringUtil { bool tryParseU8(u8* value, const sead::SafeString& string, s32 base); } } // 003998A4
namespace sead { namespace StringUtil { bool tryParseS32(s32* value, const sead::SafeString& string, s32 base); } } // 00399B4C
namespace sead { namespace StringUtil { bool tryParseS16(s16* value, const sead::SafeString& string, s32 base); } } // 00399DF0
namespace sead { namespace StringUtil { bool tryParseU16_(u16* value, const sead::SafeString& string, s32 base); } } // 0039A0A8
namespace sead { namespace StringUtil { bool tryParseU16(u16* value, const sead::SafeString& string, s32 base); } } // 0039A0AC
namespace sead { namespace StringUtil { bool tryParseU64_(u64* value, const sead::SafeString& string, s32 base); } } // 0039A358

extern char cEmptyString[1];
extern u8 data_003D9C2C[];
extern u8 data_003D9C3C[];
extern sead::FixedSafeString<1024> sTextWorkBuffer;
extern S_00426020* data_00426020;
extern s32 data_00426024;
extern sead::Mutex sTextWorkMutex;
