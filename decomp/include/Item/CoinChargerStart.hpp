#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CoinChargerNrvEnd;
class CoinChargerNrvStart;
class PlayerBindPuppet;
struct S_002702A0;
struct S_002702A0_0;
struct S_00270458_10;
struct S_00270458_8;
struct S_00270458_8_0;
struct S_00270620;
namespace al { class HitSensor; }
namespace al { class IUseStageSwitch; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_002702A0
{
    S_002702A0_0* unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_002702A0_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
    s32 unk24; // 24
};

// 0x2c bytes, as far as is known
struct S_00270458_8_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_00270458_10
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_00270620
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00270458_8
{
    S_00270458_8_0* unk0; // 0
};

namespace al { bool isValidStageSwitchAppear(al::IUseStageSwitch* user); } // 00270250
namespace rp { void calcPuppetQuat(sead::Quatf* quat, PlayerBindPuppet* puppet); } // 002702A0
namespace al { void makeQuatUpFront(sead::Quatf* out, const sead::Vector3f& up, const sead::Vector3f& front); } // 002702E4
namespace rp { void getOneUp(f32 x, f32 y, f32 z); } // 0027032C
namespace al { bool isPadTriggerDown(s32 port); } // 00270360
namespace al { bool isPadTriggerUp(s32 port); } // 00270368
namespace rp { bool isView3DBack(); } // 00270370
namespace rp { bool isView3DEnabled(); } // 00270384
namespace rp { void appearPopCoins(al::LiveActor* actor, const sead::Vector3f& trans, s32 num, sead::Quatf* quat, f32 speedUp); } // 002703C0
namespace al { bool isInAreaObj(const char* areaName, const sead::Vector3f& pos); } // 00270418
namespace al { bool isEqualSubString(const char* str, const char* subStr); } // 00270444
namespace al { bool isSensorMapObj(al::HitSensor* sensor); } // 00270620

extern CoinChargerNrvStart sCoinChargerNrvStart;
extern CoinChargerNrvEnd sCoinChargerNrvEnd;
