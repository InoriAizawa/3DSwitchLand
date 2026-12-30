#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace al { void initRailClippingInfo(sead::Vector3f* clippingTrans, al::LiveActor* actor, f32 margin, f32 interval); } // 0027CF64
namespace al { void calcJumpArcCoef(f32* quadCoef, f32* linearCoef, f32 maxHeight, f32 endHeight); } // 0027CF9C
