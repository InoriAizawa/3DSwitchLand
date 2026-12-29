#pragma once

#include "Types.hpp"

struct S_002A28A4_24;
struct S_002A28A4_6C;
struct S_002A28A4_80;
struct S_002A28A4_90;
namespace nw { namespace gfx { class Camera; } }
namespace nw { namespace gfx { class SceneEnvironment; } }
namespace nw { namespace gfx { class SceneEnvironmentDescription; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_002A28A4_24
{
    s32 unk0; // 0
};

// 0xb0 bytes, as far as is known
class nw::gfx::SceneEnvironment
{
public:
    SceneEnvironment(nw::gfx::SceneEnvironmentDescription* description); // 002A2940
    void reset(); // 002A28A4

    s32 unk0; // 0
    s32 unk4; // 4
    nw::os::IAllocator* unk8; // 8
    s32* unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x8];
    s32 unk20; // 20
    S_002A28A4_24* unk24; // 24
    S_002A28A4_24* unk28; // 28
    s32 unk2C; // 2C
    u8 unk30[0x10];
    S_002A28A4_24 unk40; // 40
    u8 unk44[0x1c];
    s32 unk60; // 60
    nw::gfx::Camera* mCamera; // 64
    nw::os::IAllocator* unk68; // 68
    s32 unk6C; // 6C
    s32 unk70; // 70
    s32 unk74; // 74
    s32 unk78; // 78
    nw::os::IAllocator* unk7C; // 7C
    s32 unk80; // 80
    s32 unk84; // 84
    s32 unk88; // 88
    nw::os::IAllocator* unk8C; // 8C
    s32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
    s32 unk9C; // 9C
    s32 unkA0; // A0
    s32 unkA4; // A4
    u8 unkA8; // A8
    u8 unkA9; // A9
    u8 unkAA; // AA
    u8 unkAB; // AB
    u8 unkAC; // AC
    u8 unkAD[0x3];
};

// 0x8 bytes, as far as is known
struct S_002A28A4_6C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002A28A4_80
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002A28A4_90
{
    s32 unk0; // 0
    s32 unk4; // 4
};
