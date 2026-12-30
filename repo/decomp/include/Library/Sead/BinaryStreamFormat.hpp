#pragma once

#include "Types.hpp"

struct S_002DFC8C_0;
struct S_002DFCB0_0;
struct S_002DFD6C_0;
struct S_002DFEE0_0;
struct S_002DFF34_0;
struct S_002DFF84_0;
struct S_002DFFDC_0;
struct S_002E0030_0;
struct S_002E0084_0;
namespace sead { class BinaryStreamFormat; }
namespace sead { class StreamSrc; }

// Where the bytes of a stream come from or go to.
// 0x4 bytes, as far as is known
class sead::StreamSrc
{
public:
    s32* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_002DFC8C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_002DFCB0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_002DFD6C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_002DFEE0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002DFF34_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002DFF84_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002DFFDC_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002E0030_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002E0084_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Reads and writes values as they are in memory, with the bytes swapped if the endian differs.
// 0x4 bytes, as far as is known
class sead::BinaryStreamFormat
{
public:
    virtual u8 readU8(sead::StreamSrc* src, s32 endian); // 002DFD1C v00
    virtual u16 readU16(sead::StreamSrc* src, s32 endian); // 002DFE2C v04
    virtual u32 readU32(sead::StreamSrc* src, s32 endian) { return 0; } // never called: not in the game, v08
    virtual u64 readU64(sead::StreamSrc* src, s32 endian); // 002DFE80 v0C
    virtual s8 readS8(sead::StreamSrc* src, s32 endian); // 002DFCC8 v10
    virtual s16 readS16(sead::StreamSrc* src, s32 endian); // 002DFD7C v14
    virtual s32 readS32(sead::StreamSrc* src, s32 endian); // 002DFDD8 v18
    virtual s64 readS64(sead::StreamSrc* src, s32 endian) { return 0; } // never called: not in the game, v1C
    virtual f32 readF32(sead::StreamSrc* src, s32 endian) { return 0.0f; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual u32 readMemBlock(sead::StreamSrc* src, u8* buffer, u32 size); // 002DFC68 v2C
    virtual void writeU8(sead::StreamSrc* src, s32 endian, u8 value); // 002DFF34 v30
    virtual void writeU16(sead::StreamSrc* src, s32 endian, u16 value); // 002E0030 v34
    virtual void writeU32(sead::StreamSrc* src, s32 endian, u32 value) {} // never called: not in the game, v38
    virtual void writeU64(sead::StreamSrc* src, s32 endian, u64 value); // 002E0084 v3C
    virtual void writeS8(sead::StreamSrc* src, s32 endian, s8 value); // 002DFEE0 v40
    virtual void writeS16(sead::StreamSrc* src, s32 endian, s16 value); // 002DFF84 v44
    virtual void writeS32(sead::StreamSrc* src, s32 endian, s32 value); // 002DFFDC v48
    virtual void writeS64(sead::StreamSrc* src, s32 endian, s64 value) {} // never called: not in the game, v4C
    virtual void writeF32(sead::StreamSrc* src, s32 endian, f32 value) {} // never called: not in the game, v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual s32 vf58() { return 0; } // never called: not in the game, v58
    virtual void writeMemBlock(sead::StreamSrc* src, u8* buffer, u32 size); // 002DFC8C v5C
    virtual s32 vf60() { return 0; } // never called: not in the game, v60
    virtual s32 vf64() { return 0; } // never called: not in the game, v64
    virtual void skip(sead::StreamSrc* src, u32 size); // 002DFCB0 v68
    virtual void flush(sead::StreamSrc* src); // 002DFCC4 v6C
    virtual void rewind(sead::StreamSrc* src); // 002DFD6C v70

};

extern void* cEndianConvertU8[2];
extern void* cEndianConvertU16[2];
extern u8 sHostEndian;
