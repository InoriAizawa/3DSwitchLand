#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_0021E758;
struct S_0021E758_0;
struct S_0021E774_14;
struct S_0021E774_14_0;
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_0021E758
{
    S_0021E758_0* unk0; // 0
};

// 0x44 bytes, as far as is known
struct S_0021E758_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x44 bytes, as far as is known
struct S_0021E774_14_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x4 bytes, as far as is known
struct S_0021E774_14
{
    S_0021E774_14_0* unk0; // 0
};

namespace al { void calcTransOffsetFront(sead::Vector3f* out, al::LiveActor* actor, f32 distance); } // 0021E72C
namespace rp { void validatePuppetItemGet(PlayerBindPuppet* puppet); } // 0021E758
namespace al { bool isMsgPlayerWallTouch(u32 msg); } // 0021E764
namespace rp { bool isPlayerVoiceId(s32 playerId); } // 0021E784
