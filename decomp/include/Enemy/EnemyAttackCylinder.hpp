#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0027A1F4_28;
struct S_0027A1F4_28_0;
struct S_0027A290;
struct S_0027A290_28;
struct S_0027A290_28_0;
namespace al { class HitSensor; }

// 0x38 bytes, as far as is known
struct S_0027A1F4_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x2c bytes, as far as is known
struct S_0027A290
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    f32 unk14; // 14
    u8 unk18[0x10];
    S_0027A290_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_0027A290_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_0027A1F4_28
{
    S_0027A1F4_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0027A290_28
{
    S_0027A290_28_0* unk0; // 0
};

namespace al { bool sendMsgKillerAttack(al::HitSensor* receiver, al::HitSensor* sender); } // 0027A1F4
namespace al { bool isHitCylinderSensor(al::HitSensor* self, const sead::Vector3f& pos, const sead::Vector3f& axis, f32 radius); } // 0027A210
namespace rp { bool sendMsgEnemyAttackCylinder(al::HitSensor* receiver, al::HitSensor* sender, const sead::Vector3f& pos, const sead::Vector3f& axis, f32 radius); } // 0027A290
