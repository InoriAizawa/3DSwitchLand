#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace al { void calcRailClippingInfo(sead::Vector3f* center, f32* radius, al::LiveActor* actor, f32 interval, f32 clippingRadius); } // 001DE3C8
