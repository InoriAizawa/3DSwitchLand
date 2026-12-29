#pragma once

#include "Types.hpp"

struct S_001EE340;
struct S_001EE39C;
struct S_001EE3C8;
struct S_001EE3C8_;
struct S_C_003D7D8C_0;
namespace nn { namespace fs { class ServerFile; } }

// 0x28 bytes, as far as is known
struct S_C_003D7D8C_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_001EE340
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EE39C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EE3C8
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001EE3C8_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// A file that the system's file server has opened.
// 0x8 bytes, as far as is known
class nn::fs::ServerFile
{
public:
    virtual s32 read(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size); // 001ED8B0 v00
    virtual s32 write(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed); // 001ED99C v04
    virtual s32 getSize(s64* outSize); // 00337750 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 flush(); // 001ED910 v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual void destroy(); // 001ED870 v20
    virtual void close(); // 001EDA70 v24

    s32 mHandle; // 4
};

namespace nn { namespace fs { s32 ipcReadFile(s32* file, s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size); } } // 001EE340
namespace nn { namespace fs { s32 ipcCloseFile(s32* file); } } // 001EE39C
namespace nn { namespace fs { s32 ipcGetFileSize(s32* file, s64* outSize); } } // 001EE3C8
namespace nn { namespace fs { s32 ipcWriteFile(s32* file, s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, s32 flags); } } // 0023D7DC
