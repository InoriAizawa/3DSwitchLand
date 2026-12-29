#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace al { void walkAndTurnToDirection(al::LiveActor* actor, sead::Vector3f* front, const sead::Vector3f& direction, f32 moveAccel, f32 gravity, f32 moveFriction, f32 turnSpeedDegree); } // 001E106C
