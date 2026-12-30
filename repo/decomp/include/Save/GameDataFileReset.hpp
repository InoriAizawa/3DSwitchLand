#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0026B0BC_0;
struct S_0026B0BC_0_0;
struct S_0026B0BC_0_0_0;
struct S_0026B0BC_0_0_0_0;
struct S_0026B0BC_0_0_0_0_0;
struct S_0026B144;
struct S_0026B6C4_14;
namespace al { class LiveActor; }
namespace cfl { class StoreData; }

// 0x8 bytes, as far as is known
struct S_0026B144
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0026B0BC_0_0
{
    S_0026B0BC_0_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0026B0BC_0_0_0
{
    S_0026B0BC_0_0_0_0* unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0026B0BC_0_0_0_0
{
    S_0026B0BC_0_0_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026B0BC_0_0_0_0_0
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0026B0BC_0
{
    S_0026B0BC_0_0* unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_0026B6C4_14
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

bool isMiiFilled(cfl::StoreData* mii); // 0026B48C
void copyMemory(void* destination, void* source, s32 size); // 0026B4C4
namespace rp { bool isNearPlayer(al::LiveActor* actor, f32 distance); } // 0026B6DC
namespace al { void walkAndTurnToDirection(al::LiveActor* actor, const sead::Vector3f& direction, bool isAlongGround, f32 moveAccel, f32 gravity, f32 moveFriction, f32 turnSpeedDegree); } // 0026B74C
namespace al { void walkAndTurnToDirection(al::LiveActor* actor, sead::Vector3f* front, const sead::Vector3f& direction, bool isAlongGround, f32 moveAccel, f32 gravity, f32 moveFriction, f32 turnSpeedDegree); } // 0026B798
namespace al { bool isCollidedWall(al::LiveActor* actor); } // 0026B91C
