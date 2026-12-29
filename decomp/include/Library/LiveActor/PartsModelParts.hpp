#pragma once

#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001BC818_0;
struct S_001BC818__0;
struct S_001BC898;
struct S_001BC898_0;
namespace al { class LiveActor; }

// 0x14 bytes, as far as is known
struct S_001BC818_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_001BC898_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x3c bytes, as far as is known
struct S_001BC818__0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x84 bytes, as far as is known
struct S_001BC898
{
    S_001BC898_0* unk0; // 0
    u8 unk4[0xc];
    s32 unk10; // 10
    u8 unk14[0x4c];
    s32 unk60; // 60
    sead::Matrix34f* unk64; // 64
    u8 unk68; // 68
    u8 unk69[0x3];
    S_0025BE0C unk6C; // 6C
    S_0025BE0C unk78; // 78
};

namespace al { bool isExistSilhouetteModel(al::LiveActor* actor); } // 001E2870
namespace al { void hideSilhouetteModel(al::LiveActor* actor); } // 00262A68
