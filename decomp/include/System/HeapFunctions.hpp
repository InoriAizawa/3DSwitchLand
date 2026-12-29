#pragma once

#include "Library/Sead/CriticalSection.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_00108278;
struct S_00108278_44;
struct S_002E39A8;

// 0x4 bytes, as far as is known
struct S_00108278_44
{
    u8 unk0[0x4];
};

// 0x70 bytes, as far as is known
struct S_002E39A8
{
    u8 unk0[0x44];
    s32 unk44; // 44
    s32 unk48; // 48
    u8 unk4C[0x4];
    sead::CriticalSection unk50; // 50
    s32 unk6C; // 6C
};

// 0x70 bytes, as far as is known
struct S_00108278
{
    u8 unk0[0x3c];
    sead::ListNode unk3C; // 3C
    S_00108278_44* unk44; // 44
    s32 unk48; // 48
    u8 unk4C[0x4];
    sead::CriticalSection unk50; // 50
    s32 unk6C; // 6C
};

void appendDisposer(sead::Heap* heap, sead::IDisposer* disposer); // 00108278
void func_002E39A8(S_002E39A8* a0, sead::IDisposer* a1); // 002E39A8
