#pragma once

#include "Types.hpp"

struct S_00337734;
struct S_C_003D7D04_0;
struct S_C_003D7D04_4;
struct S_C_003D7D04_4_4;
namespace nn { namespace fs { class RomFsArchiveBase; } }
namespace nn { namespace fs { class RomFsFile; } }

// 0x28 bytes, as far as is known
struct S_C_003D7D04_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0xa0 bytes, as far as is known
struct S_C_003D7D04_4
{
    u8 unk0[0x4];
    S_C_003D7D04_4_4* unk4; // 4
    u8 unk8[0x98];
};

// 0x8 bytes, as far as is known
struct S_00337734
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003D7D04_4_4
{
    s32* unk0; // 0
};

// A file inside a RomFS image: a stretch of the archive's own file.
// 0x10 bytes, as far as is known
class nn::fs::RomFsFile
{
public:
    virtual s32 read(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size); // 001ECD58 v00
    virtual s32 write(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed); // 001ECDF8 v04
    virtual s32 getSize(s64* outSize); // 00337734 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 flush(); // 001ECDEC v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual void destroy(); // 001ECD2C v20
    virtual void close(); // 001ECE04 v24

    nn::fs::RomFsArchiveBase* mArchive; // 4
    s32 mStart; // 8
    s32 mEnd; // C
};
