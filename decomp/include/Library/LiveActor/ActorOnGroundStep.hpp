#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorStateParabolicMoveNrvMove; }
namespace al { class LiveActor; }

namespace al { bool isOnGround_002684F8(al::LiveActor* actor, u32 step); } // 002684F8
namespace rp { bool isInUpperScreen(const sead::Vector3f& trans); } // 00268598

extern al::ActorStateParabolicMoveNrvMove sActorStateParabolicMoveNrvMove;
