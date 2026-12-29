#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

struct S_002F0344;
struct S_002F0344_38;
namespace nw { namespace eft { class EditorSettings; } }

// 0x20 bytes, as far as is known
struct S_002F0344_38
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

S_002F0344* func_002F0344(S_002F0344* a0, sead::Heap* heap, nw::eft::EditorSettings* settings); // 002F0344

extern u8 data_003D9CE4[];
extern u8 data_003D9D60[];
