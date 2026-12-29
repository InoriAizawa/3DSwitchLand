#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0024389C;
struct S_0024389C_0;

// 0x30 bytes, as far as is known
struct S_0024389C_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_0024389C
{
    S_0024389C_0* unk0; // 0
};

namespace al { void requestStopScene(s32 frames); } // 0024389C
namespace al { void startCameraShakeByName(const char* name); } // 002438CC
