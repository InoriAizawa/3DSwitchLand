#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class NoteObjMelody;
struct S_001BEEA0_0;
struct S_001BEEA0_28;
struct S_001BEEA0_C;
struct S_001BEEA0_C_0;
namespace al { class LiveActor; }

// 0x10 bytes, as far as is known
struct S_001BEEA0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001BEEA0_28
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_001BEEA0_C
{
    S_001BEEA0_C_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001BEEA0_C_0
{
    const char* unk0; // 0
    s32 unk4; // 4
};

namespace al { void playNoteObjBgmNote(s32 noteIndex, f32 tempoRate); } // 001D58F0
namespace al { void startNoteObjBgm(const char* name); } // 001D5A24
namespace al { void addVelocityToGravity(al::LiveActor* actor, f32 accel); } // 00279E84

extern NoteObjMelody sNoteObjMelodies[6];
