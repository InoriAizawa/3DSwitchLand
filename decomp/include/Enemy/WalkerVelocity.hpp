#pragma once

#include "Types.hpp"

class PlayerBindPuppet;
struct S_002587D4;
struct S_002587D4_0;
struct S_002587E0;
struct S_002587E0_0;
class WalkerStateParam;
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_002587D4
{
    S_002587D4_0* unk0; // 0
};

// 0x5c bytes, as far as is known
struct S_002587D4_0
{
    u8 unk0[0x58];
    s32 unk58; // 58
};

// 0x4 bytes, as far as is known
struct S_002587E0
{
    S_002587E0_0* unk0; // 0
};

// 0x60 bytes, as far as is known
struct S_002587E0_0
{
    u8 unk0[0x5c];
    s32 unk5C; // 5C
};

namespace rp { void updateWalkerVelocity(al::LiveActor* actor, WalkerStateParam* param); } // 0025876C
namespace rp { f32 getPuppetAnimFrameMax(PlayerBindPuppet* puppet); } // 002587D4
namespace rp { f32 getPuppetAnimFrame(PlayerBindPuppet* puppet); } // 002587E0
namespace rp { bool isActorUpsideDown(al::LiveActor* actor); } // 002587EC
