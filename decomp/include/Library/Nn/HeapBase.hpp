#pragma once

#include "Types.hpp"

struct S_C_003D7F28_10;
namespace nn { namespace fnd { class HeapBase; } }

// 0x8 bytes, as far as is known
struct S_C_003D7F28_10
{
    s32 unk0; // 0
    S_C_003D7F28_10* unk4; // 4
};

// 0x14 bytes, as far as is known
class nn::fnd::HeapBase
{
public:
    ~HeapBase(); // 00289B2C
    virtual s32 vf00() { return 0; } // v00
    virtual s32 vf04() { return 0; } // v04
    virtual s32 vf08() { return 0; } // v08
    virtual s32 vf0C() { return 0; } // v0C
    virtual s32 vf10() { return 0; } // v10
    virtual s32 vf14() { return 0; } // v14
    virtual s32 vf18() { return 0; } // v18

    u8 unk4[0x8];
    nn::fnd::HeapBase* mParent; // C
    void* mChildren; // 10
};
