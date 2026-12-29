#pragma once

#include "Types.hpp"

struct S_001039E8_0;
struct S_001039E8_0_0;
namespace sead { class GfxMemoryMgrCtr; }

// 0x4 bytes, as far as is known
struct S_001039E8_0
{
    S_001039E8_0_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_001039E8_0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

void freeGraphicsMemory(s32 area, s32 aim, s32 id, void* memory); // 00103ABC
void onCmdlistDone(s32 a0); // 00103AF4
void* allocGraphicsMemory(s32 area, s32 aim, s32 id, u32 size); // 00103B10

extern sead::GfxMemoryMgrCtr* sGfxMemoryMgr;
