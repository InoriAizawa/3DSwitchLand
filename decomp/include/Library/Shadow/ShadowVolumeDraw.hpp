#pragma once

#include "Types.hpp"

struct S_002409B4_0;
struct S_002409B4_64;
namespace al { class ActorInitInfo; }
namespace al { class ShadowMask; }
namespace al { class ShadowMaskInfo; }
namespace sead { class Color4f; }

// 0x6 bytes, as far as is known
struct S_002409B4_0
{
    u8 unk0[0x4];
    u16 unk4; // 4
};

// 0x6 bytes, as far as is known
struct S_002409B4_64
{
    u8 unk0[0x4];
    u16 unk4; // 4
};

namespace rp { void fillPlayerShadowVolume(); } // 00240348
namespace rp { void drawShadowVolumeColor(); } // 0024035C
namespace rp { void drawShadowVolumeFill(bool isClearStencil); } // 002405E0
namespace al { al::ShadowMask* createShadowVolume(const al::ShadowMaskInfo& maskInfo, const al::ActorInitInfo& info); } // 002408B0
namespace al { f32 getRandomDegree(); } // 0024096C
namespace al { bool isMsgTrample11(u32 msg); } // 002409A4

extern sead::Color4f sColorWhite;
