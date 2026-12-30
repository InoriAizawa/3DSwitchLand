#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ButtonGroupNrvPause;
struct S_0021740C;
struct S_0021740C_0;
class WindowConfirm;
namespace al { class LayoutActor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_0021740C
{
    S_0021740C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0021740C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

namespace rp { WindowConfirm* startSystemConfirm(const char* label); } // 0021740C
namespace rp { bool isPlayerNotOnDamageFloor(al::LiveActor* actor); } // 0021751C
namespace rp { bool isPlayerSwim(al::LiveActor* actor); } // 00217560
namespace rp { bool isPlayerOnGround(al::LiveActor* actor); } // 0021757C
namespace al { void setPaneRotate(al::LayoutActor* actor, const sead::SafeString& paneName, const sead::Vector3f& rotate); } // 002175F4

extern ButtonGroupNrvPause sButtonGroupNrvPause;
