#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001BE0FC;
class SpotlightNrvAppear;
class SpotlightNrvHide;
class SpotlightNrvWait;
namespace al { class LayoutActor; }

// 0x8 bytes, as far as is known
struct S_001BE0FC
{
    f32 unk0; // 0
    f32 unk4; // 4
};

namespace al { void setLayoutScale(al::LayoutActor* actor, const sead::Vector2f& scale); } // 001BE0FC
namespace al { void setLayoutScale(al::LayoutActor* actor, f32 scale); } // 00271180
namespace al { void calcLayoutPosFromWorldPos(sead::Vector2f* out, const sead::Vector3f& worldPos); } // 002711A0

extern SpotlightNrvAppear sSpotlightNrvAppear;
extern SpotlightNrvWait sSpotlightNrvWait;
extern SpotlightNrvHide sSpotlightNrvHide;
