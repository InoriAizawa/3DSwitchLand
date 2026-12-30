#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class MemoryFileStream; } } }

// 0x20 bytes, as far as is known
class nw::snd::internal::MemoryFileStream
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual bool canRead(); // 0033E2C8 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 read(void* buffer, u32 size); // 002BC3C0 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual void close(); // 002BC42C v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual void seek(s32 offset, s32 origin); // 002BC3FC v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual bool canSeek(); // 0033E2D0 v4C

    bool mIsOpen; // 4
    u8 unk5[0xf];
    void* mData; // 14
    s32 mSize; // 18
    s32 mPosition; // 1C
};
