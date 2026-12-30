#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace rp { void walkAndTurnToPlayer(al::LiveActor* actor, bool isAlongGround, f32 moveAccel, f32 gravity, f32 moveFriction, f32 turnSpeedDegree); } // 0026CB64
namespace rp { void getPlayerLookAtPos(sead::Vector3f* outPos); } // 0026CC0C
namespace al { void faceToTarget(al::LiveActor* actor, const sead::Vector3f& target); } // 0026CC10
