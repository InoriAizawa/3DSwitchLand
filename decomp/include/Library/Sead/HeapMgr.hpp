#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

struct S_00104E70_14;
struct S_00104E80_0;
namespace sead { class Arena; }

// 0x48 bytes, as far as is known
struct S_00104E80_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
    u8 unk30[0x8];
    s32 unk38; // 38
    u8 unk3C[0x8];
    s32 unk44; // 44
};

// The memory all heaps are cut from: where it starts and how large it is.
// 0xc bytes, as far as is known
class sead::Arena
{
public:
    Arena(); // 002F041C
    static void initialize(sead::Arena* arena); // 00104E38
    static void initializeImpl_(); // 0028CF6C
    void initializeArena(u32 size); // 00105DF0

    sead::Heap* mStart; // 0
    u32 mSize; // 4
    u8 unk8; // 8
    u8 unk9[0x3];
};

// 0x4 bytes, as far as is known
struct S_00104E70_14
{
    s32* unk0; // 0
};

extern sead::Arena* sArena;
