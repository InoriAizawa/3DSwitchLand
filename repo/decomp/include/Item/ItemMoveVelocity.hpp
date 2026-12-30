#pragma once

#include "Types.hpp"

class ItemMoveParam;
namespace al { class LiveActor; }

namespace rp { void addVelocityItemMove(al::LiveActor* actor, ItemMoveParam* moveParam); } // 00267E40
namespace rp { void addVelocityFrontAndFall(al::LiveActor* actor, f32 accel, f32 gravityAccel, f32 groundFriction, f32 airFriction); } // 00267E48
