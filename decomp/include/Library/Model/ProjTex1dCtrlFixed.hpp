#pragma once

#include "Types.hpp"

struct S_001E49BC;
namespace al { class ProjTex1dCtrlFixed; }

// 0x7c bytes, as far as is known
struct S_001E49BC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    u8 unk44[0x8];
    s32 unk4C; // 4C
    u8 unk50[0x4];
    s32 unk54; // 54
    u8 unk58[0x8];
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
    s32 unk70; // 70
    u8 unk74[0x4];
    s32 unk78; // 78
};

// Lays a 1D texture over an actor's model by height, from a height that stays where it is.
// 0xc bytes
class al::ProjTex1dCtrlFixed
{
public:
    ProjTex1dCtrlFixed(f32 offset, f32 heightScale); // 001E49BC
    virtual void update(); // 002D5EE8 v00
    virtual s32 vf04(); // 003362E0 v04

    f32 mOffset; // 4
    f32 mHeightScale; // 8
};
