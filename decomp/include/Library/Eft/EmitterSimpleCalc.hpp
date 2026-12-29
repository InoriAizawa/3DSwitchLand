#pragma once

#include "Types.hpp"

struct S_002EBC98;
struct S_002EBC98_;
struct S_002EC0B0;
struct S_002EC0B0_;
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class EmitterSimpleCalc; } }

// 0x50 bytes, as far as is known
struct S_002EBC98_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    s32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    u8 unk4C[0x4];
};

// 0x4 bytes, as far as is known
struct S_002EC0B0_
{
    s32 unk0; // 0
};

// 0x3c bytes, as far as is known
struct S_002EBC98
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    u8 unk28[0x4];
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_002EC0B0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    u8 unk28[0x4];
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
};

// Moves an emitter and its particles on by a frame and writes the commands that draw them; for particles without children, fields or stripes.
// 0x4 bytes, as far as is known
class nw::eft::EmitterSimpleCalc
{
public:
    virtual u32* calcAndDraw(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum); // 002EC0B0 v00
    u32* makeRenderStateCommand(u32* command, nw::eft::EmitterInstance* emitter); // 002EBC98

};

extern u8 data_003F02C1[];
extern void* sRotationColorFunctions[15];
extern void* sEmissionFunctions[14];
