#pragma once

#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00258494;
struct S_002586E4;
namespace al { class IUseStageSwitch; }

// 0xc bytes, as far as is known
struct S_00258494
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xac bytes, as far as is known
struct S_002586E4
{
    u8 unk0[0x4];
    nw::snd::SoundArchivePlayer unk4; // 4
};

namespace rp { bool isPlayerFlyPropeller(); } // 00258474
namespace al { void clampVec3f(sead::Vector3f* vec, const sead::Vector3f& min, const sead::Vector3f& max); } // 00258494
namespace al { bool isOnStageSwitchB(al::IUseStageSwitch* user); } // 0025851C
namespace al { bool isOnStageSwitchA(al::IUseStageSwitch* user); } // 0025856C
