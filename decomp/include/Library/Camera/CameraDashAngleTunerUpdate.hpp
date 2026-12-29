#pragma once

#include "Types.hpp"

struct S_00193CD8;
struct S_00193CD8_;
namespace al { class CameraDashAngleTunerNrvWait; }

// 0x14 bytes, as far as is known
struct S_00193CD8_
{
    u8 unk0[0x8];
    f32 unk8; // 8
    f32 unkC; // C
    u8 unk10; // 10
    u8 unk11[0x3];
};

// 0x8 bytes, as far as is known
struct S_00193CD8
{
    f32 unk0; // 0
    f32 unk4; // 4
};

namespace rp { void invalidateCameraOperation(); } // 00193C80
namespace rp { void validateCameraOperation(); } // 00193F20

extern al::CameraDashAngleTunerNrvWait sCameraDashAngleTunerNrvWait;
