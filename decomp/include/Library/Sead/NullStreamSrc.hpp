#pragma once

#include "Types.hpp"

namespace sead { class NullStreamSrc; }

// A source without data: it reads nothing and takes in everything that is written. The name is ours.
// 0x4 bytes, as far as is known
class sead::NullStreamSrc
{
public:
    virtual u32 read(void* data, u32 size); // 002DDADC v00
    virtual u32 write(void* data, u32 size); // 002DDAEC v04
    virtual s32 skip(s32 offset); // 002DDAE4 v08
    virtual void rewind(); // 002DDAF4 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool flush() { return true; } // v14

};
