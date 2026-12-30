#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_00269578;
struct S_00269578_0;
struct S_00269598_0;
struct S_002695A4;
struct S_002695A4_0;
struct S_002695B0;
struct S_002695B0_0;
struct S_00269600;
struct S_00269788;
struct S_002697F4;
struct S_002697F4_0;
struct S_002698A4;
struct S_002698A4_0;
namespace al { class HitSensor; }
namespace al { class KeyPoseKeeper; }
namespace al { class LiveActor; }
namespace al { class Se; }

// 0x4 bytes, as far as is known
struct S_00269578
{
    S_00269578_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_00269578_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x90 bytes, as far as is known
struct S_00269598_0
{
    u8 unk0[0x8c];
    s32 unk8C; // 8C
};

// 0x4 bytes, as far as is known
struct S_002695A4
{
    S_002695A4_0* unk0; // 0
};

// 0x64 bytes, as far as is known
struct S_002695A4_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x4 bytes, as far as is known
struct S_002695B0
{
    S_002695B0_0* unk0; // 0
};

// 0x74 bytes, as far as is known
struct S_002695B0_0
{
    u8 unk0[0x70];
    s32 unk70; // 70
};

// 0x4 bytes, as far as is known
struct S_002697F4
{
    S_002697F4_0* unk0; // 0
};

// 0x7c bytes, as far as is known
struct S_002697F4_0
{
    u8 unk0[0x78];
    s32 unk78; // 78
};

// 0x4 bytes, as far as is known
struct S_002698A4
{
    S_002698A4_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_002698A4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00269788
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_00269600
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

namespace al { bool isSensorHostName(al::HitSensor* sensor, const char* name); } // 0026956C
namespace rp { bool isPuppetOnGround(PlayerBindPuppet* puppet); } // 00269578
namespace rp { void enablePuppetWearBox(PlayerBindPuppet* puppet); } // 00269598
namespace rp { al::Se* startPuppetSe(PlayerBindPuppet* puppet, const sead::SafeString& name); } // 002695A4
namespace rp { void showPuppetModel(PlayerBindPuppet* puppet); } // 002695B0
namespace al { void calcSlerpKeyQuat(sead::Quatf* quat, al::KeyPoseKeeper* keyPoseKeeper, f32 rate); } // 002695BC
namespace al { void slerpQuat(sead::Quatf* out, const sead::Quatf& start, const sead::Quatf& end, f32 rate); } // 00269600
namespace al { void calcLerpKeyTrans(sead::Vector3f* trans, al::KeyPoseKeeper* keyPoseKeeper, f32 rate); } // 00269744
namespace al { void lerpVec(sead::Vector3f* out, const sead::Vector3f& start, const sead::Vector3f& end, f32 rate); } // 00269788
namespace al { void calcTransLocalOffsetY(sead::Vector3f* out, al::LiveActor* actor, f32 offsetY); } // 002697C8
namespace rp { void hidePuppetSilhouette(PlayerBindPuppet* puppet); } // 002697F4
namespace rp { void restartCounterTimeLimit(); } // 00269830
namespace rp { void setPuppetTrans(PlayerBindPuppet* puppet, const sead::Vector3f& trans); } // 002698A4
