#pragma once

#include "Types.hpp"

namespace sead { class RamStreamSrc; }

// 0x10 bytes, as far as is known
class sead::RamStreamSrc
{
public:
    virtual u32 read(void* data, u32 size); // 002DA82C v00
    virtual u32 write(void* data, u32 size); // 002DA8BC v04
    virtual void skip(s32 offset); // 002DA878 v08
    virtual void rewind(); // 002DA900 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool flush(); // 002F357C v14

    u8* mBuffer; // 4
    u32 mSize; // 8
    u32 mPos; // C
};
