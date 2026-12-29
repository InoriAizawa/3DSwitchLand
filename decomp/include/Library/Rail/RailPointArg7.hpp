#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace al { s32 getRailPointArg7(al::LiveActor* actor, s32 pointNo); } // 001D2B04
namespace al { bool isCeilingPolygon(const sead::Vector3f& normal, const sead::Vector3f& gravity); } // 001D2B48
