#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerCollision;
class PlayerInput;
class PlayerProperty;
struct S_00172F9C_0;
struct S_00173058_0;
struct S_001733CC_0;

// 0x28 bytes, as far as is known
struct S_00172F9C_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x34 bytes, as far as is known
struct S_00173058_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x20];
    s32 unk30; // 30
};

// 0x10 bytes, as far as is known
struct S_001733CC_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

namespace rp { f32 removeVelocityDir(sead::Vector3f* velocity, const sead::Vector3f& dir); } // 00172EA0
namespace rp { void accelVelocityWithLimit(sead::Vector3f* velocity, const sead::Vector3f& dir, f32 accel, f32 maxSpeed); } // 00172F0C
namespace rp { f32 calcPlayerSwimSpeedV(PlayerInput* input, f32 speed, f32 gravityAccel); } // 00172F9C
namespace rp { void updatePlayerSwimVelocityH(sead::Vector3f* velocity, PlayerInput* input, PlayerProperty* property, PlayerCollision* collision, bool isPaddle); } // 00173058
namespace rp { void updatePlayerVelocityByInput(sead::Vector3f* velocity, PlayerProperty* property, PlayerInput* input, f32 brakeAccel, f32 frontSpeedMin, f32 sideAccel); } // 001733CC
