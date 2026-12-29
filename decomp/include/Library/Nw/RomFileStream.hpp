#pragma once

#include "Library/Rail/RailRiderIsReachedStart.hpp"
#include "Types.hpp"

struct S_002980AC_0;
struct S_003D7C0C;
namespace nw { namespace ut { class FilePosition; } }
namespace nw { namespace ut { class RomFileStream; } }

// Where a stream is in its file; never before the start or after the end.
// 0x8 bytes, as far as is known
class nw::ut::FilePosition
{
public:
    void seek(s32 offset, s32 origin); // 0023248C
    u32 skip(s32 offset); // 00297E78

    u32 mFileSize; // 0
    u32 mPosition; // 4
};

// 0x10 bytes, as far as is known
struct S_002980AC_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// Reads a file as a stream: one that it opens itself, or one that is open already.
// 0x3c bytes, as far as is known
class nw::ut::RomFileStream
{
public:
    RomFileStream(const char* path); // 00297F98
    RomFileStream(nn::fs::FileInputStream* file, bool closesFile); // 002980AC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual bool canRead(); // 00338868 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 read(void* buffer, u32 size); // 00297EF4 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual void close(); // 00297F54 v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual void seek(s32 offset, s32 origin); // 00232484 v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual bool canSeek(); // 00338870 v4C

    bool mIsOpen; // 4
    u8 unk5[0x7];
    s32 unkC; // C
    s32 unk10; // 10
    nw::ut::FilePosition mFilePosition; // 14
    nn::fs::FileInputStream mOwnFile; // 1C
    nn::fs::FileInputStream* mFile; // 34
    bool mOwnsFile; // 38
    bool mClosesFile; // 39
    u8 unk3A[0x2];
};

extern S_003D7C0C* data_003D7C0C;
extern s32 data_003D7C18;
