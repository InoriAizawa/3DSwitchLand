#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerPuppet;
struct S_00225C48_0;
struct S_00225C48_0_A4;

// 0xa8 bytes, as far as is known
struct S_00225C48_0
{
    u8 unk0[0xa4];
    S_00225C48_0_A4* unkA4; // A4
};

// 0x30 bytes, as far as is known
struct S_00225C48_0_A4
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x18];
    s32 unk2C; // 2C
};

namespace rp { s32 getCollectCoinIconChar(bool isCollected); } // 00225BC8
namespace al { sead::Vector3f* isPadTriggerY(s32 a1); } // 00225C34
namespace al { sead::Vector3f* isPadTriggerX(s32 a1); } // 00225C3C
namespace rp { void startPuppetAction(PlayerPuppet* puppet, const char* actionName); } // 00225C44
